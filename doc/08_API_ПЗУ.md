# 08. API ПЗУ №2 — таблица векторов

Все подпрограммы вызываются через `CALL`. Параметры — через блок в RAM, указатель в `HL`. Возврат — код ошибки в `A`. Регистры `BC/DE/HL` портятся.

## 8.1. Графика

| Вектор | Назначение |
|---|---|
| API_DRAWPLOT | пиксель |
| API_DRAWLINE | линия Брезенхема |
| API_DRAWTEXT | строка |
| API_DRAWSPRITE | спрайт, аллокация слота; слот в `A`; при ошибке `A` = код ошибки, `B` = 0xFF |
Слот возвращается в `A` (0..15) при `A != error`. При `SLOT_FULL` — `A = 8`, `B = 0xFF`. Параметры — через блок в RAM (`HL`), как у остальных `API_DRAW*`.
| API_MOVESPRITE | перемещение слота |
| API_MOVESPRITEREL | перемещение на дельту |
| API_CLEARSPRITE | стереть слот |
| API_CLEARALLSPRITES | стереть все |
| API_CIRCLE | окружность (BASIC `CIRCLE`) |
| API_CLS | очистка экрана (BASIC `CLS`) |
| API_FILL | заливка / прямоугольник (BASIC `BORDER`, `RECT`) |
| API_BLIT_WAIT | ожидание завершения блиттера (`BLIT_STATUS`, см. `12_Главный_цикл.md`) |

## 8.2. Спрайты и коллизии

| Вектор | Назначение |
|---|---|
| API_COL_CHECK | проверить пару |
| API_COL_SCAN | все пары по маске групп; `out_ptr` — буфер 240 Б (120 пар) в системной RAM, выделяет вызывающий; буфер не должен пересекаться с preserved RAM (`0xDF00–0xDFFF`), USR-буфером (`0xDE80–0xDEFF`), спрайтами (`0xD800–0xD97F`) |
| API_COL_FIRST | первая коллизия; при отсутствии `A=OK`, `B=C=0xFF` |

## 8.3. Шрифт

| Вектор | Назначение |
|---|---|
| API_FONT_SELECT | 0=встроенный, 1=картриджевый |
| API_FONT_GET_ACTIVE | текущий источник |
| API_FONT_CHAR_WH | 8×8 |
| API_FONT_GET_GLYPH | 8 байт глифа |
| API_TEXT_PUT | один символ |
| API_TEXT_OUT | строка |
| API_TEXT_SIZE | размер строки |

## 8.4. Палитра

| Вектор | Назначение |
|---|---|
| API_PAL_SELECT | активная палитра |
| API_PAL_GET_ACTIVE | текущая |
| API_PAL_SET_ENTRY | запись цвета |
| API_PAL_GET_ENTRY | чтение цвета |
| API_PAL_LOAD | загрузка записей |
| API_PAL | установка цвета для BASIC-обёрток (`INK`, `PAPER`, `BORDER`) |
| API_PAL_COUNT | 16 low / 4 high |
| API_PAL_ENTRY_COUNT | 4 low / 16 high |
| API_CART_PAL_COUNT | 0..8 |
| API_CART_PAL_GET | чтение цвета из картриджа; `pal 0..count-1`, `entry 0..15` (low: 0..3) |
| API_CART_PAL_LOAD | загрузка окна в RAM (`src`, `dst`; low: `src < 8`) |

## 8.5. Аудио

| Вектор | Назначение |
|---|---|
| API_AUDIO_MODE | 0 off / 1 speaker / 2 covox |
| API_AUDIO_GET_MODE | текущий режим |
| API_AUDIO_FRAME_SAMPLES | 735 |
| API_AUDIO_GET_COUNTER | счётчик семплов |
| API_AUDIO_SPEAKER | период PC speaker (канон; `API_AUDIO_SPEAKER_SET` — устаревший псевдоним, ADR-029) |
| API_AUDIO_COVOX_WRITE | блок ≤735 |
| API_AUDIO_WAIT_VBLANK | ждать кадр |

## 8.6. Ввод

| Вектор | Назначение |
|---|---|
| API_INPUT_STATE | STATE 16 бит |
| API_INPUT_PRESSED | PRESS_MASK |
| API_INPUT_RELEASED | UP_MASK |
| API_INPUT_EVENT | из FIFO |
| API_INPUT_CLEAR | сброс FIFO |
| API_INPUT_OVERFLOW | флаг |
| API_INPUT_FRAME | номер опроса |

## 8.7. Время

| Вектор | Назначение |
|---|---|
| API_TIMER_GET_MS | 32-бит HT |
| API_RTC_PRESENT | 1/0 |
| API_RTC_GET_DATETIME | 19 ASCII |
| API_RTC_SET_DATETIME | dev |

## 8.8. LED и вибро

| Вектор | Назначение |
|---|---|
| API_LED_SET | цвет, яркость, длительность |
| API_LED_OFF | выкл |
| API_LED_GET_COLOR | текущий цвет |
| API_LED_GET_BRIGHT | яркость |
| API_LED_GET_REMAIN | остаток |
| API_LED_IS_ON | 1/0 |
| API_LED_EXPIRED | флаг |
| API_VIB_SET | мощность, длительность |
| API_VIB_OFF | выкл |
| API_VIB_IS_ON | 1/0 |
| API_VIB_EXPIRED | флаг |
| API_VIB_GET_REMAIN | остаток |
| API_VIB_GET_INTENSITY | мощность |

`API_LED_SET` — обёртка над портами `LED_COLOR`, `LED_BRIGHT`, `LED_DUR_LO/HI`, `LED_CTRL`. Параметр — блок 6 Б: `color` u8, `bright` u8, `duration` u32 LE (мс). Альтернативный путь: прямая запись в порты (для отладки/монитора). Оба пути эквивалентны; при одновременном использовании приоритет у последней записи.

## 8.9. Маппер

| Вектор | Назначение |
|---|---|
| API_BANK_ROM | 0..15 |
| API_BANK_RAM | 0..15 |
| API_BANK_SRAM | 0..3 |

## 8.10. Save

| Вектор | Назначение |
|---|---|
| API_SAVE_PRESENT | SRAM есть? |
| API_SAVE_COUNT | 4 |
| API_SAVE_RECORD_SIZE | 3584 |
| API_SAVE_READ | idx 0..3, offset, len, dst |
| API_SAVE_WRITE | idx 0..3, name, size, src |
| API_SAVE_DELETE | idx 0..3 |
| API_SAVE_FORMAT | создать `SVH2` |
| API_SAVE_GET_INFO | имя, размер, дата, флаги |

## 8.11. Картридж: MEMR

| Вектор | Назначение |
|---|---|
| API_MEMR_COUNT | 0..64 |
| API_MEMR_INFO | имя, размер, CRC, bank/offset |
| API_MEMR_FIND | по имени |
| API_MEMR_READ | idx, offset, len, dst |
| API_MEMR_CRC | пересчитать CRC |
| API_MEMR_VALID | 1/0 |

## 8.12. PRNG

| Вектор | Назначение |
|---|---|
| API_RNG_NEXT | 32-бит значение |
| API_RNG_RANGE | 0..max-1 |
| API_RNG_SEED | установить seed |
| API_RNG_RESEED | пересчитать из энтропии |
| API_RNG_STATE | прочитать состояние |

## 8.13. Меню и состояние

| Вектор | Назначение |
|---|---|
| API_MENU_SAVE | открыть меню сохранения (только монитор/отладка; BASIC-программы используют Service SAVE) |
| API_MENU_LOAD | открыть меню загрузки (только монитор/отладка; BASIC-программы используют Service LOAD) |
| API_MENU_BUSY | 1, если меню открыто |
| API_BOOT_CAUSE | 0=COLD, 1=WARM, 2=SOFT |
| API_RESET | soft reset |
| API_SLEEP | standby (сохраняет preserved RAM) |
| API_USR_DISPATCH | диспетчер `RANDOMIZE USR 0x4F00`, буфер `0xDE80–0xDEFF` (см. 8.16) |

| API_SERIALIZE | сериализация `SS01` в буфер (ПЗУ №1, обёртка); параметры: dst_ptr u16, size_out u16 |
| API_DESERIALIZE | десериализация `SS01` из буфера (ПЗУ №1, обёртка); параметры: src_ptr u16, size u16 |

`API_SERIALIZE`/`API_DESERIALIZE` — обёртки ПЗУ №2 над внутренними функциями ПЗУ №1 (`VEC_SERIALIZE`/`VEC_DESERIALIZE`). Меню (ПЗУ №2) вызывает их для save/load. BASIC-программы могут использовать для собственных нужд (например, сохранить состояние в `MEMR`-подобный буфер).
Сериализация и десериализация состояния (`SS01`) — внутренние функции ПЗУ №1, не входят в API ПЗУ №2. См. `13_Меню_SAVE_LOAD.md`.

## 8.14. Ошибки

| Код | Значение |
|---:|---|
| 0 | OK |
| 1 | BAD_PARAM |
| 2 | BAD_RANGE |
| 3 | NO_FONT |
| 4 | BAD_SPRITE |
| 5 | NO_SPRITE_DATA |
| 6 | CLIPPED |
| 7 | BAD_SLOT |
| 8 | SLOT_FULL |
| 9 | SAVE_RANGE |
| 10 | NO_CART |
| 11 | NO_SRAM |
| 12 | NO_MEMD |
| 13 | BAD_INDEX |
| 14 | BAD_NAME |
| 15 | BAD_CRC |
| 16 | NO_RTC |
| 17 | BAD_BATTERY |
| 18 | BAD_MODE |
| 19 | BUFFER_FULL |
| 20 | WRITE_PROTECT |
| 21 | STATE_TOO_LARGE |
| 22 | WRONG_PROGRAM |
| 23 | SLOT_EMPTY |
| 24 | MENU_BUSY |
| 25 | CANCELLED |
| 26 | BAD_HEADER |

## 8.15. Монитор

| Команда | Назначение |
|---|---|
| HELP | справка |
| DUMP addr len | hex-дамп |
| BANK n | переключить банк |
| VIDEO low/high | режим |
| SOUND n | тест звука |
| VIB n,t | вибро |
| LED c,b,t | LED |
| SAVE | открыть меню сохранения |
| LOAD | открыть меню загрузки |
| RESET | сброс |

## 8.16. BASIC: токены и обёртки

Токенизированный BASIC совместим с ZX Spectrum (Sinclair BASIC); решения — ADR-014, ADR-029, формат картриджа — `21_Формат_картриджа.md` (21.12).

### Токены `0xA5–0xFF` (91 токен, 1 байт)

| Код | Токен | Код | Токен | Код | Токен |
|---:|---|---:|---|---:|---|
| `0xA5` | `RND` | `0xA6` | `INKEY$` | `0xA7` | `PI` |
| `0xA8` | `FN` | `0xA9` | `POINT` | `0xAA` | `SCREEN$` |
| `0xAB` | `ATTR` | `0xAC` | `AT` | `0xAD` | `TAB` |
| `0xAE` | `VAL$` | `0xAF` | `CODE` | `0xB0` | `VAL` |
| `0xB1` | `LEN` | `0xB2` | `SIN` | `0xB3` | `COS` |
| `0xB4` | `TAN` | `0xB5` | `ASN` | `0xB6` | `ACS` |
| `0xB7` | `ATN` | `0xB8` | `LN` | `0xB9` | `EXP` |
| `0xBA` | `INT` | `0xBB` | `SQR` | `0xBC` | `SGN` |
| `0xBD` | `ABS` | `0xBE` | `PEEK` | `0xBF` | `IN` |
| `0xC0` | `USR` | `0xC1` | `STR$` | `0xC2` | `CHR$` |
| `0xC3` | `NOT` | `0xC4` | `BIN` | `0xC5` | `OR` |
| `0xC6` | `AND` | `0xC7` | `<=` | `0xC8` | `>=` |
| `0xC9` | `<>` | `0xCA` | `LINE` | `0xCB` | `THEN` |
| `0xCC` | `TO` | `0xCD` | `STEP` | `0xCE` | `DEF FN` |
| `0xCF` | `CAT` | `0xD0` | `FORMAT` | `0xD1` | `MOVE` |
| `0xD2` | `ERASE` | `0xD3` | `OPEN #` | `0xD4` | `CLOSE #` |
| `0xD5` | `MERGE` | `0xD6` | `VERIFY` | `0xD7` | `BEEP` |
| `0xD8` | `CIRCLE` | `0xD9` | `INK` | `0xDA` | `PAPER` |
| `0xDB` | `FLASH` | `0xDC` | `BRIGHT` | `0xDD` | `INVERSE` |
| `0xDE` | `OVER` | `0xDF` | `OUT` | `0xE0` | `LPRINT` |
| `0xE1` | `LLIST` | `0xE2` | `STOP` | `0xE3` | `READ` |
| `0xE4` | `DATA` | `0xE5` | `RESTORE` | `0xE6` | `NEW` |
| `0xE7` | `BORDER` | `0xE8` | `CONTINUE` | `0xE9` | `DIM` |
| `0xEA` | `REM` | `0xEB` | `FOR` | `0xEC` | `GO TO` |
| `0xED` | `GO SUB` | `0xEE` | `INPUT` | `0xEF` | `LOAD` |
| `0xF0` | `LIST` | `0xF1` | `LET` | `0xF2` | `PAUSE` |
| `0xF3` | `NEXT` | `0xF4` | `POKE` | `0xF5` | `PRINT` |
| `0xF6` | `PLOT` | `0xF7` | `RUN` | `0xF8` | `SAVE` |
| `0xF9` | `RANDOMIZE` | `0xFA` | `IF` | `0xFB` | `CLS` |
| `0xFC` | `DRAW` | `0xFD` | `CLEAR` | `0xFE` | `RETURN` |
| `0xFF` | `COPY` |  |  |  |  |

- Токенизатор и интерпретатор используют одну таблицу ZX Spectrum; новые токены не вводятся.
- Числа в строке: ASCII-текст числа, маркер `0x0E`, 5 байт ZX Spectrum (экспонента + 4 байта мантиссы).
- Токенизация отключается в `REM` (до конца строки), в кавычках `"..."`, в `DATA` (до конца строки), в `DEF FN` — по правилам ZX Spectrum.
- `LOAD`, `SAVE`, `LIST`, `LLIST`, `VERIFY`, `MERGE`, `NEW`, `RUN` с ленты и `LPRINT`/`OUT`/`COPY` для ZX-периферии — заглушки (no-op с кодом ошибки `BAD_PARAM`) или не реализуются. `SAVE`/`LOAD` консоли выполняются через меню (`13_Меню_SAVE_LOAD.md`) и `SVH2`; токены `SAVE`/`LOAD` в BASIC-программе не открывают меню автоматически — для этого используется Service-кнопка SAVE/LOAD или `RANDOMIZE USR 0x4F00` с кодами 22–25 (`SAVE_WRITE`, `SAVE_READ`, `SAVE_DELETE`, `SAVE_GET_INFO`).

### Соответствие токенов и API

| Токен BASIC | API / механизм | Примечание |
|---|---|---|
| `PLOT` | `API_DRAWPLOT` | пиксель |
| `DRAW` | `API_DRAWLINE` | относительная линия |
| `CIRCLE` | `API_CIRCLE` | окружность |
| `BEEP` | `API_AUDIO_SPEAKER` | PC speaker |
| `CLS` | `API_CLS` | очистка экрана |
| `BORDER` | `API_PAL` + `API_FILL` | цвет фона |
| `PAPER` | `API_PAL` | цвет фона текста |
| `INK` | `API_PAL` | цвет текста |
| `FLASH` | `API_DRAWTEXT` attrib bit0 | мигание |
| `BRIGHT` | `API_DRAWTEXT` attrib bit1 | яркость |
| `OVER` | `API_DRAWTEXT` attrib bit2 | наложение |
| `INVERSE` | `API_DRAWTEXT` attrib bit3 | инверсия |
| `PRINT` | `API_TEXT_OUT` / `API_DRAWTEXT` | вывод строки |

### Обёртки консоли и `RANDOMIZE USR`

`PEEK` (`0xBE`) и `POKE` (`0xF4`) — штатные ZX Spectrum токены; работают с памятью, не с портами. Расширения консоли (не токены ZX Spectrum): `GRAPH`, `PSET`, `LINE`, `SPRITE`, `SOUND`, `COVOX`, `KEY`, `PAD`, `CALL` — вызываются через `RANDOMIZE USR 0x4F00` (коды функций 1–25, ADR-015).
Расширения консоли — не токены ZX Spectrum; вызываются через `RANDOMIZE USR 0x4F00` (коды функций 1–25, ADR-015):
- `PSET` → `API_DRAWPLOT`
- `LINE` → `API_DRAWLINE`
- `SPRITE` → `API_DRAWSPRITE` (код 1 диспетчера)
- `SOUND` → `API_AUDIO_SPEAKER`
- `COVOX` → `API_AUDIO_COVOX_WRITE` (код 6)
- `KEY`/`PAD` → `API_INPUT_*` (коды 7, 8)
- `CALL` → код 13 диспетчера USR
- `GRAPH`, `RECT`, `PAGE`, `PAL_SELECT`, `PAL_SET`, `LED`, `VIB`, `RTC_GET`, `RNG_*`, `SAVE_*`, `COL_*` → коды 9–25

ZX Spectrum токены `PLOT`, `DRAW`, `CIRCLE`, `BEEP`, `CLS`, `BORDER`, `PAPER`, `INK`, `FLASH`, `BRIGHT`, `OVER`, `INVERSE` — нативные, вызывают API ПЗУ №2 напрямую.

Буфер параметров — `0xDE80–0xDEFF` (128 Б, системная RAM, ниже preserved RAM `0xDF00–0xDFFF`; ADR-029):

| Смещение | Размер | Поле |
|---|---:|---|
| `0xDE80` | 1 | код функции |
| `0xDE81–0xDE8E` | 14 | параметры little-endian |
| `0xDE8F` | 1 | код ошибки (пишет ПЗУ №2) |
| `0xDE90–0xDE9F` | 16 | результат |
| `0xDEA0–0xDEFF` | 96 | резерв |

Точка входа `0x4F00` в ПЗУ №2 — `JP API_USR_DISPATCH`. Диспетчер читает код из `0xDE80`, вызывает обработчик, пишет результат в `0xDE90–0xDE9F` и ошибку в `0xDE8F`; коды функций 1–25 и параметры — ADR-015.
