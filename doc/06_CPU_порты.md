# 06. CPU: регистры, порты, карта

Документ дополняет `06_CPU_команды.md` и `08_API_ПЗУ.md`. Описывает архитектуру CPU, регистры, флаги, I/O-порты, прерывания, сброс и тайминг.

## 1. Общие параметры

| Параметр | Значение |
|---|---|
| Тип | 8-битный Z80-подобный |
| Шина адреса | 16 бит, 64 КБ |
| Шина данных | 8 бит |
| I/O-пространство | отдельное, 16-бит адрес, 8-бит данные |
| Тактовая частота | 8 МГц (минимум 4 МГц) |
| 1 T | 125 нс |
| Кадр 60 Гц | 133 333 T |
| Прерывания | не требуются; polling |
| Сброс | вектор `0x0000`, старт из ПЗУ №1 |
| Порядок байт | little-endian для 16/32-бит значений |

## 2. Регистры CPU

### 2.1. Основные 8-битные

| Регистр | Назначение |
|---|---|
| `A` | аккумулятор |
| `F` | флаги (Z, C, N, H, P/V, S) |
| `B`, `C` | 8-бит / пара `BC` |
| `D`, `E` | 8-бит / пара `DE` |
| `H`, `L` | 8-бит / пара `HL` |

### 2.2. 16-битные

| Регистр | Назначение |
|---|---|
| `PC` | счётчик команд |
| `SP` | указатель стека |
| `BC`, `DE`, `HL` | пары общего назначения |
| `IX`, `IY` | индексные (рекомендуется) |
| `AF'` | альтернативный аккумулятор с флагами (рекомендуется) |

### 2.3. Служебные

| Регистр | Назначение |
|---|---|
| `I` | регистр вектора прерываний | поле `uint8_t i`, `LD I,A` / `LD A,I` |
| `R` | регистр обновления памяти | поле `uint8_t r`; инкремент младших 7 бит только на M1-fetch, бит 7 сохраняется; `LD A,R` ставит `PV=IFF2` (ADR-023) |
| `IFF1, IFF2` | разрешение прерываний | поля; `DI` → 0/0, `EI` → 1/1, `RETN` → `IFF1=IFF2`, `RETI` не меняет IFF (ADR-023) |
| `IM` | режим прерываний | поле `im`; `IM 0/1/2` → 0/1/2 (ADR-023) |

### 2.4. Флаги (`F`)

| Бит | Флаг | Назначение |
|---:|---|---|
| 7 | `S` | знак |
| 6 | `Z` | ноль |
| 5 | `—` | резерв |
| 4 | `H` | полуперенос (для DAA) |
| 3 | `—` | резерв |
| 2 | `P/V` | чётность/переполнение |
| 1 | `N` | вычитание |
| 0 | `C` | перенос/заём |

Обязательны к корректной реализации: `Z`, `C`, `N`. Опционально: `S`, `P/V`, `H`.

## 3. Карта адресного пространства

| Диапазон | Назначение | Доступ |
|---|---|---|
| `0x0000–0x3FFF` | ПЗУ №1: BASIC runtime, 16 КБ | R |
| `0x4000–0x7FFF` | ПЗУ №2: API + монитор, 16 КБ | R |
| `0x8000–0x9FFF` | Окно ROM картриджа, 8 КБ, банки 0–15 | R |
| `0xA000–0xBFFF` | Окно RAM консоли, 8 КБ, банки 0–15 | R/W |
| `0xC000–0xCFFF` | Окно SRAM картриджа, 4 КБ, банки 0–31 | R/W |
| `0xD000–0xDEFF` | Системная RAM (стек, BASIC, таблицы; `0xDE80–0xDEFF` — буфер USR, `0xD800–0xD97F` — спрайтовые слоты) | R/W |
| `0xDF00–0xDFFF` | Preserved RAM 256 Б (зарезервировано, см. ADR-025) | R/W |
| `0xE000–0xFFFF` | Второе окно RAM/ROM, 8 КБ, по выбору | R/W |

VRAM 64 КБ — отдельная шина, в адресное пространство не отображается.

## 4. I/O-пространство

16-битный адрес порта, 8-битные данные. Команды `IN`/`OUT`:

- `IN A, (n)` / `OUT (n), A` — 8-бит адрес, 11 T;
- `IN r, (C)` / `OUT (C), r` — 16-бит адрес через `BC`, 12 T;
- `INIR`/`OTIR` — блочные, 21/16 T.

### 4.1. Классы портов

| Класс | Поведение записи | Поведение чтения |
|---|---|---|
| Immediate | применяется сразу или на vblank | последнее записанное |
| Strobed | запускает действие (FIFO) | — |
| Status | — | статус/значение |
| Latched | — | с защёлкой 16/32-бит |
| Command | запись 1 запускает | — |

> Карта памяти и preserved RAM — по ADR-025; ввод и `KEMPSTON` — по ADR-024; служебные регистры — по ADR-023; переменные размеры картриджа — по ADR-033.

## 4.2. Перечень портов

#### Видео

| Порт | Адрес | Класс | Назначение |
|---|---:|---|---|
| `VIDEO_DATA` | `0x00` | Strobed | запись байта в VRAM (адрес автоинкремент) |
| `VIDEO_ADDR_LO` | `0x01` | Immediate | младший байт адреса VRAM |
| `VIDEO_ADDR_HI` | `0x02` | Immediate | старший байт адреса VRAM |
| `VIDEO_CTRL` | `0x03` | Immediate | управление: auto-inc, reset addr, mode |
| `VIDEO_STATUS` | `0x04` | Status | флаг vblank, busy, overflow |
| `PAGE` | `0x05` | Immediate | активная страница (0/1), применяется на vblank |
| `PAL_SELECT` | `0x06` | Immediate | активная палитра (low 0–15, high 0–3), на vblank |
| `PAL_DATA` | `0x07` | Strobed | запись/чтение записи палитровой RAM (индекс в `PAL_INDEX`) |
| `PAL_INDEX` | `0x08` | Immediate | индекс записи палитровой RAM (0–63) |
| `MASTER_PAL_DATA` | `0x09` | R | чтение мастер-палитры (64 × 6 бит) |
| `MASTER_PAL_INDEX` | `0x0A` | Immediate | индекс мастер-палитры |
| `VBLANK_STATUS` | `0x0B` | Status | флаг vblank (read-to-clear, сброс через 32 T) |
| `FRAME_COUNTER_LO` | `0x0C` | Status | счётчик кадров, младший байт |
| `FRAME_COUNTER_HI` | `0x0D` | Status | счётчик кадров, старший байт |

#### Блиттер

| Порт | Адрес | Класс | Назначение |
|---|---:|---|---|
| `BLIT_DATA` | `0x10` | Strobed | данные команды (FIFO) |
| `BLIT_CMD` | `0x11` | Strobed | код команды: FILL/COPY/SPRITE/LINE/TEXT |
| `BLIT_CTRL` | `0x12` | Command | bit0 start, bit1 abort |
| `BLIT_STATUS` | `0x13` | Status | bit0 busy, bit1 done, bit2 aborted, bit3 overflow |
| `BLIT_X_LO` | `0x14` | Immediate | координата X, младший байт |
| `BLIT_X_HI` | `0x15` | Immediate | координата X, старший байт |
| `BLIT_Y_LO` | `0x16` | Immediate | координата Y, младший байт |
| `BLIT_Y_HI` | `0x17` | Immediate | координата Y, старший байт |
| `BLIT_W` | `0x18` | Immediate | ширина |
| `BLIT_H` | `0x19` | Immediate | высота |
| `BLIT_COLOR` | `0x1A` | Immediate | цвет (fg/bg) |
| `BLIT_FLAGS` | `0x1B` | Immediate | флаги команды |

#### Аудио

| Порт | Адрес | Класс | Назначение |
|---|---:|---|---|
| `AUDIO_MODE` | `0x20` | Immediate | 0 off / 1 speaker / 2 covox, на vblank |
| `AUDIO_STATUS` | `0x21` | Status | bit0 active, bit1 underrun, bit2 overrun |
| `AUDIO_SPEAKER_PERIOD` | `0x22` | Immediate | период квадрата в семплах |
| `AUDIO_COVOX_DATA` | `0x23` | Strobed | байт в кольцевой буфер Covox |
| `AUDIO_COUNTER_LO` | `0x24` | Status | счётчик семплов, младший байт |
| `AUDIO_COUNTER_HI` | `0x25` | Status | счётчик семплов, старший байт |
| `AUDIO_CTRL` | `0x26` | Command | bit0 reset buffer, bit1 reset counter |

#### Ввод

| Порт | Адрес | Класс | Назначение |
|---|---:|---|---|
| `KEMPSTON` | `0x1F` | Status | `STATE_LO & 0x1F` (Kempston: Right/Left/Down/Up/Fire=A, биты 5–7=0) — ADR-024 |
| `INPUT_STATE_LO` | `0x30` | Status | STATE, младший байт (биты 0–3 Left независимы; 4–7 Right last-pressed-wins; раскладка ADR-024) |
| `INPUT_STATE_HI` | `0x31` | Status | STATE, старший байт: bit0 START, bit1 SELECT, bit2 SAVE, bit3 LOAD, bits 4–7 = 0 (ADR-024) |
| `INPUT_PRESS_LO` | `0x32` | Status | PRESS_MASK, младший байт |
| `INPUT_PRESS_HI` | `0x33` | Status | PRESS_MASK, старший байт |
| `INPUT_UP_LO` | `0x34` | Status | UP_MASK, младший байт |
| `INPUT_UP_HI` | `0x35` | Status | UP_MASK, старший байт |
| `INPUT_EVENT` | `0x36` | Status | вытолкнуть младший байт события из FIFO (`0xFF` — пусто; валидные события: тип 0–3, номер 0–10 → младший байт 0x00–0x3A, `0xFF` не пересекается; полное 16-бит событие — `API_INPUT_EVENT`, ADR-024) |
| `INPUT_CTRL` | `0x37` | Command | bit0 clear FIFO, bit1 clear overflow |
| `INPUT_STATUS` | `0x38` | Status | bit0 overflow, bit1 fifo not empty |
| `INPUT_FRAME_LO` | `0x39` | Status | номер опроса, младший байт |
| `INPUT_FRAME_HI` | `0x3A` | Status | номер опроса, старший байт |

#### RTC и HT

| Порт | Адрес | Класс | Назначение |
|---|---:|---|---|
| `RTC_ADDR` | `0x40` | Immediate | индекс регистра RTC |
| `RTC_DATA` | `0x41` | Strobed | чтение/запись регистра RTC (BCD) |
| `RTC_CTRL` | `0x42` | Command | bit0 lock, bit1 reset timer |
| `RTC_STATUS` | `0x43` | Status | bit0 present, bit1 battery low |
| `HT_LO` | `0x44` | Latched | HT, младший байт (защёлка) |
| `HT_HI` | `0x45` | Latched | HT, старший байт (защёлка) |
| `HT_MID0` | `0x46` | Latched | HT, байт 1 (защёлка) |
| `HT_MID1` | `0x47` | Latched | HT, байт 2 (защёлка) |

#### LED и вибро

| Порт | Адрес | Класс | Назначение |
|---|---:|---|---|
| `LED_COLOR` | `0x50` | Immediate | цвет 6 бит (RGB 2:2:2) |
| `LED_BRIGHT` | `0x51` | Immediate | яркость 4 бит |
| `LED_DUR_LO` | `0x52` | Immediate | длительность, младший байт |
| `LED_DUR_HI` | `0x53` | Immediate | длительность, старший байт |
| `LED_CTRL` | `0x54` | Command | bit0 start, bit1 off |
| `LED_STATUS` | `0x55` | Status | bit0 on, bit1 expired, bit2 counting |
| `LED_REMAIN_LO` | `0x56` | Latched | остаток, младший байт |
| `LED_REMAIN_HI` | `0x57` | Latched | остаток, старший байт |
| `VIB_INTENSITY` | `0x58` | Immediate | мощность 4 бит |
| `VIB_DUR_LO` | `0x59` | Immediate | длительность, младший байт |
| `VIB_DUR_HI` | `0x5A` | Immediate | длительность, старший байт |
| `VIB_CTRL` | `0x5B` | Command | bit0 start, bit1 off |
| `VIB_STATUS` | `0x5C` | Status | bit0 on, bit1 expired, bit2 counting |
| `VIB_REMAIN_LO` | `0x5D` | Latched | остаток, младший байт |
| `VIB_REMAIN_HI` | `0x5E` | Latched | остаток, старший байт |

#### Мапперы

| Порт | Адрес | Класс | Назначение |
|---|---:|---|---|
| `MAPPER_ROM` | `0x60` | Immediate | банк ROM картриджа (0–15) |
| `MAPPER_RAM` | `0x61` | Immediate | банк RAM консоли (0–15) |
| `MAPPER_SRAM` | `0x62` | Immediate | банк SRAM картриджа (0–31; 8-бит, ADR-033) |
| `MAPPER_WIN2` | `0x63` | Immediate | выбор окна `0xE000–0xFFFF` (0=RAM, 1=ROM) |

#### Система

| Порт | Адрес | Класс | Назначение |
|---|---:|---|---|
| `SYS_CTRL` | `0x70` | Command | bit0 soft reset (`BOOT_CAUSE=SOFT`, LED/вибро/`AUDIO_MODE` off), bit1 standby (сохранить preserved RAM), bit2 wake (`BOOT_CAUSE=WARM`) — ADR-025; приоритет при одновременной записи: bit0 > bit2 > bit1 |
| `SYS_STATUS` | `0x71` | Status | bit0 cartridge present, bit1 sram present, bit2 rtc present |
| `BOOT_CAUSE` | `0x72` | Status | 0=COLD, 1=WARM, 2=SOFT (ADR-025) |
| `MEM_CTRL` | `0x73` | Command | bit0 clear RAM+VRAM+системной RAM (включая preserved RAM); доступен только в мониторе/отладке (`BOOT_CAUSE` != RUN) |
| `MEM_STATUS` | `0x74` | Status | bit0 clear busy, bit1 clear done |
| `PRNG_LO` | `0x75` | Status | PRNG, младший байт |
| `PRNG_HI` | `0x76` | Status | PRNG, старший байт |
| `PRNG_SEED_LO` | `0x77` | Immediate | seed, младший байт |
| `PRNG_SEED_HI` | `0x78` | Immediate | seed, старший байт |
| `PRNG_CTRL` | `0x79` | Command | bit0 reseed из энтропии |
| `PRESERVED_MAGIC` | `0x7A` | Status | младший полубайт = `0xA`, если preserved RAM `0xDF00–0xDFFF` валидна (magic `PRV1` + CRC32), иначе не `0xA` (ADR-025) |
| `DEBUG_PORT` | `0x7F` | Strobed | отладочный вывод (эмулятор) |

### 4.3. Несуществующие порты

- Чтение → `0xFF`.
- Запись → no-op.
- Флаг ошибки не выставляется.
- Поведение как на реальном Z80.

### 4.4. Порядок обработки I/O

1. CPU вычисляет адрес порта.
2. Диспетчер определяет подсистему по адресу.
3. Вызывается обработчик.
4. T инструкции `IN`/`OUT` — 11–12 T, без wait states.

Запрещено: обработчик порта не вызывает другие подсистемы напрямую.

## 5. Прерывания

Не требуются. Вся синхронизация — polling:

- vblank: `VBLANK_STATUS` / `FRAME_COUNTER`;
- ввод: `INPUT_STATE`, `INPUT_PRESS`, `INPUT_UP`, `INPUT_EVENT`;
- аудио: `AUDIO_STATUS`, `AUDIO_COUNTER`;
- блиттер: `BLIT_STATUS`;
- HT: `HT_LO..HI`;
- LED/вибро: `LED_STATUS`, `VIB_STATUS`.

Опционально (на будущее):

- `NMI` — аварийный дамп монитора;
- `IRQ` от vblank — если понадобится.

## 6. Сброс

### 6.1. Power-on reset (cold boot, ADR-025)

- `PC = 0x0000`, старт из ПЗУ №1.
- Регистры = 0, флаги = 0.
- `BOOT_CAUSE = COLD`.
- Очистка RAM 128 КБ, VRAM 64 КБ, системной RAM 4 КБ (включая preserved RAM `0xDF00–0xDFFF`).
- HT = 0, `ht_accum = 0`, LED/вибро off, `AUDIO_MODE = off`, счётчик семплов = 0.
- Проверка RTC, картриджа; экранный тест 40 кадров + splash 96 кадров (ADR-026).

### 6.2. Hardware reset

- `PC = 0x0000`, регистры сброшены.
- `BOOT_CAUSE = COLD` (или `SOFT` — по источнику).
- Память не очищается, если `MEM_CLEAR` не запрошен.
- Экранный тест/splash и LED-коды — по ADR-025/026.

### 6.3. Soft reset (`SYS_CTRL` bit0, ADR-025)

- `PC = 0x0000`, регистры = 0.
- `BOOT_CAUSE = SOFT`.
- Память не очищается (включая preserved RAM `0xDF00–0xDFFF`).
- HT не сбрасывается; `frame_counter`/`ht_accum` продолжают идти.
- Видеорежим, палитра, шрифт сохраняются.
- LED/вибро немедленно off, down-counter'ы сброшены; `AUDIO_MODE = off`, счётчик семплов сохраняется.
- Экранный тест и splash не выполняются; меню закрывается; 1 зелёная вспышка LED 100 мс.
- Warm boot (из standby) восстанавливает preserved RAM и down-counter'ы; см. `11_Загрузка_и_инициализация.md`.

## 7. Тайминг

| Команда | T | Время @ 8 МГц |
|---|---:|---:|
| `NOP` | 4 | 500 нс |
| `LD r, r'` | 4 | 500 нс |
| `LD r, n` | 7 | 875 нс |
| `ADD A, r` | 4 | 500 нс |
| `CALL nn` | 17 | 2,125 мкс |
| `RET` | 10 | 1,25 мкс |
| `JP nn` | 10 | 1,25 мкс |
| `JR e` | 12 | 1,5 мкс |
| `LDIR` (BC>0) | 21 | 2,625 мкс |
| `LDIR` (BC=0) | 16 | 2 мкс |
| `OTIR` (B>0) | 21 | 2,625 мкс |
| `IN A, (n)` | 11 | 1,375 мкс |
| `OUT (n), A` | 11 | 1,375 мкс |
| `IN r, (C)` | 12 | 1,5 мкс |
| `OUT (C), r` | 12 | 1,5 мкс |
| `HALT` | 4 | 500 нс |

Полная таблица — в `07_Тайминги.md`.

## 8. Детерминизм

- Каждая инструкция — фиксированное T.
- Счётчик cycles инкрементируется на T.
- Кадр = 133 333 T.
- В детерминированном режиме хостовое время не используется.
- I/O-порты не имеют wait states.
- Порядок обработки событий фиксирован (см. `12_Главный_цикл.md`).

## 9. Сводка

| Компонент | Значение |
|---|---|
| Регистры 8-бит | A, F, B, C, D, E, H, L |
| Регистры 16-бит | PC, SP, BC, DE, HL, IX, IY, AF' |
| Флаги | Z, C, N, H, P/V, S |
| Карта памяти | 64 КБ, банки 8 КБ |
| I/O | 16-бит адрес, 8-бит данные |
| Портов | ~84 (видео, блиттер, аудио, ввод + `KEMPSTON 0x1F`, RTC, LED/вибро, мапперы, система) |
| Прерывания | не требуются |
| Сброс | COLD / WARM / SOFT |
| Тайминг | Z80-совместимый, фиксированный |
| Детерминизм | обязателен |

> Обновлено в соответствии с ADR-023 (регистры), ADR-024 (ввод), ADR-025 (boot/reset/preserved RAM), ADR-033 (переменные размеры картриджа).

## 10. Дополнения к другим документам

**`06_CPU_команды.md`** — ссылка на этот документ в разделе «Регистры».

**`08_API_ПЗУ.md`** — добавить ссылку на перечень портов.

**`12_Главный_цикл.md`** — раздел «Взаимодействие CPU с периферией» дополнить ссылкой на этот документ.

**`09_План_реализации.md`**, этап 1 — добавить задачи:

- регистры CPU (A, F, BC, DE, HL, SP, PC, IX, IY, AF');
- диспетчер I/O-портов (5 классов);
- перечень портов (видео, блиттер, аудио, ввод, RTC, LED/вибро, мапперы, система).

**`10_Git_ветки_и_задачи.md`** — новые задачи:

| ID | P | Ветка | Задача |
|---|---|---|---|
| #137 | P0 | `feature/e1-cpu-registers` | Регистры A/F/BC/DE/HL/SP/PC/IX/IY/AF' |
| #138 | P0 | `feature/e1-io-ports` | Диспетчер I/O-портов, 5 классов |
| #139 | P0 | `feature/e1-port-map` | Перечень портов, документирование |
| #395 | P1 | `test/e1-io-ports` | Unit: все порты, неизвестный порт |
| #396 | P1 | `test/e1-registers` | Unit: регистры, флаги |
| #397 | P2 | `feature/e1-cpu-sysregs` | Поля I, R, IFF1, IFF2, IM в Registers |
| #398 | P2 | `feature/e1-cpu-di-ei` | DI, EI, IM 0/1/2 (ADR-023) |
| #399 | P2 | `feature/e1-cpu-ld-ir` | LD I,A, LD A,I, LD R,A, LD A,R (ADR-023) |
| #400 | P2 | `feature/e1-cpu-retn-reti` | RETN, RETI (ADR-023) |
| #401 | P3 | `test/e1-cpu-sysregs` | Unit: поля, флаги LD A,I/R, PV=IFF2, R на M1 |
