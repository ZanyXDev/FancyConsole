# 10. Git-ветки, issue-задачи и релизный цикл

## 10.1. Модель ветвления

Trunk-based с короткоживущими feature-ветками и релизными тегами.
Ветка `specs` — линия спецификации и ADR; реализация ведётся в `feature/eN-*` (фактические ветки: `e0-repo-structure`, `e1-cpu-core`).

```
main ───●───●───●───●───●───●───●───●───►
\ \ \ \
f0 f1 f2 f3 f4
```

### Постоянные ветки

| Ветка | Назначение | Защита |
|---|---|---|
| `main` | всегда зелёная | protected, PR + CI + 1 review |
| `release/x.y` | стабилизация | protected, только bugfix |

### Временные ветки

| Тип | Шаблон | Откуда | Куда | Жизнь |
|---|---|---|---|---|
| Feature | `feature/eN-kratkoe-imya` | `main` | `main` (squash) | 1–5 дней |
| Fix | `fix/eN-kratkoe` | `main` или `release/x.y` | туда же | < 1 дня |
| Hotfix | `hotfix/x.y.Z-kratkoe` | `release/x.y` | `release/x.y` + `main` | < 1 дня |
| Docs | `docs/kratkoe` | `main` | `main` | < 1 дня |
| Spike | `spike/kratkoe` | `main` | не мержится | 1–3 дня |
| Release | `release/x.y` | `main` | `main` + тег | до релиза |

### Именование
```
feature/e1-cpu-core
feature/e2-video-low-high
feature/e3-blitter-text
feature/e4-sprite-slots
feature/e5-input-vblank
feature/e6-audio-speaker-covox
feature/e7-cartridge-save-memr
feature/e8-rtc-ht-led-vibro
feature/e9-basic-runtime
feature/e10-android-lifecycle
fix/e7-svh2-crc-header
hotfix/1.0.1-save-date-null
docs/api-vectors-table
spike/aaudio-latency
release/1.0
```

Правила: lowercase, дефисы, без пробелов; префикс этапа `eN`; длина ≤ 50; одна ветка = один эпик или задача; жизнь ≤ 5 дней.

### Коммиты

Conventional Commits:

```
<type>(<scope>): <subject>

[body]

[footer]
```

Type: `feat`, `fix`, `test`, `docs`, `refactor`, `perf`, `build`, `chore`, `spike`.

Scope: `cpu`, `memory`, `video`, `blitter`, `sprite`, `collision`, `input`, `audio`, `rtc`, `ht`, `led`, `vibro`, `cartridge`, `save`, `memr`, `basic`, `monitor`, `menu`, `android`, `qml`, `ci`.

### Merge-стратегия

| Ветка | Стратегия |
|---|---|
| `feature/*` → `main` | Squash and merge |
| `fix/*` → `main` | Squash |
| `release/x.y` → `main` | Merge commit |
| `hotfix/*` → `release/x.y` | Merge commit |
| `hotfix/*` → `main` | Cherry-pick |

### Теги

```
v1.0.0 — релиз
v1.0.0-rc.1 — release candidate
v1.0.0-alpha.1 — alpha
v0.9.0 — milestone
```

SemVer: MAJOR — несовместимое изменение формата; MINOR — новая функциональность; PATCH — исправления.

## 10.2. Шаблоны issue

### Эпик

```markdown
---
title: "[E1] CPU и память"
labels: epic, stage:1
milestone: v0.2.0
---

## Цель
Реализовать CPU Z80-подобный, карту памяти, банковые мапперы, runFrame().

## Задачи
- [ ] #101 RAM 128 КБ, банки
- [ ] #102 Мапперы ROM/RAM/SRAM

## DoD
См. 09_План_реализации.md, этап 1.

## Ветка
`feature/e1-cpu-core`
```

## Задача

```markdown
---
title: "CPU: реализовать LDIR/LDDR/OTIR/INIR"
labels: task, cpu, P0
milestone: v0.2.0
---

## Описание
Реализовать блочные инструкции с Z80-совместимыми таймингами.

## Требования
- LDIR: 21 T на итерацию, 16 T на последней
- Флаги: Z, C, N, P/V

## Тесты
- [ ] cpu_block_test: BC=0, BC=1, BC=65535
- [ ] cpu_timing_test: точные T

## DoD
- Код в `plugins/core/cpu.cpp` (чистая логика — без QML/Android API, ADR-028)
- Тесты проходят
- ASan/UBSan чисто
- Покрытие ≥ 70%

## Ветка
`feature/e1-cpu-block-ops`
```

### Баг

```markdown
---
title: "SVH2 CRC считается с необнулённым полем"
labels: bug, save, P0
---

## Воспроизведение
1. SAVE_WRITE idx=0
2. Прочитать SVH2 заголовок
3. Пересчитать CRC32
4. CRC не совпадает

## Ожидание
CRC32 заголовка считается с обнулённым полем 0x008–0x00B.

## Исправление
Обнулить поле, посчитать CRC, записать обратно.

## Ветка
`fix/e7-svh2-crc-header`

```

## Тест

```markdown
---
title: "Golden: video high letterbox"
labels: test, golden, video, P0
---

## Что тестируем
High-режим 320×200, 16 цветов, 2 страницы, letterbox 20+20.

## Критерии
- 0 байт различий
- Строки 0–19 и 220–239 — чёрные
- Строки 20–219 — паттерн

## Ветка
`test/e2-video-high-golden`
```

### Метки

| Группа | Метки |
|---|---|
| Тип | `epic`, `task`, `bug`, `test`, `docs`, `spike`, `adr`, `chore` |
| Этап | `stage:0` … `stage:10` |
| Приоритет | `P0`, `P1`, `P2`, `P3` |
| Модуль | `cpu`, `memory`, `video`, `blitter`, `sprite`, `collision`, `input`, `audio`, `rtc`, `ht`, `led`, `vibro`, `cartridge`, `save`, `memr`, `basic`, `monitor`, `menu`, `android`, `qml`, `ci` |
| Риск | `risk` |
| Блокер | `blocker` |

###  Уточнение значений специфических меток
	- `spike` — термин из Agile/Scrum: короткая исследовательская задача с жёстким лимитом времени (time-boxed), цель которой — не готовый продакшн-код, а ответ на технический вопрос, проверка работоспособности подхода или прототип (PoC).
	- `adr` — Architecture Decision Record: документ (обычно в папке docs/adr/), в котором фиксируется важное архитектурное решение, его контекст, рассмотренные альтернативы и последствия.
	- `ht` — в контексте аппаратных модулей (rtc, led, vibro)  означает Hardware Timer (аппаратный таймер/делитель частоты). Если у вас в проекте это сокращение означает что-то другое (например, HyperThreading или Host Transport), просто поправьте строку description в YAML-файле.
	- `memr` — в связке с monitor, basic и memory обозначает Memory Reader (просмотрщик/дампер памяти в отладчике) или Memory Register (регистры управления памятью).

### Milestones

| Milestone | Этапы | Тег |
|---|---|---|
| `v0.1.0` | E0 | `v0.1.0` |
| `v0.2.0` | E1 | `v0.2.0` |
| `v0.3.0` | E2 | `v0.3.0` |
| `v0.4.0` | E3 | `v0.4.0` |
| `v0.5.0` | E4 | `v0.5.0` |
| `v0.6.0` | E5 | `v0.6.0` |
| `v0.7.0` | E6 | `v0.7.0` |
| `v0.8.0` | E7 | `v0.8.0` |
| `v0.9.0` | E8 | `v0.9.0` |
| `v0.10.0` | E9 | `v0.10.0` |
| `v1.0.0` | E10 | `v1.0.0` |


## 10.3. Задачи по этапам

Формат: `#ID [P] [ветка] Заголовок — краткое описание`.

### E0. Каркас — `feature/e0-project-skeleton`

| ID | P | Ветка | Задача |
|---|---|---|---|
| #100 | P0 | `feature/e0-repo-structure` | Структура `app/`, `plugins/`, `assets/`, `tools/`, `doc/`, `tests/` (ADR-028) |
| #101 | P0 | `feature/e0-cmake` | CMake, три QML-модуля, `BUILD_TEST` (`tests/` в E0) |
| #102 | P0 | `feature/e0-qml-window` | QML: пустое окно |
| #103 | P0 | `feature/e0-ci-linux` | CI Linux: Qt 6.12, ASan/UBSan; `ctest` только при наличии `tests/` (ADR-027) |
| #104 | P0 | `feature/e0-ci-android` | CI Android: SDK 34/NDK r26b, arm64-v8a, minSdk 28/target 34 (ADR-027) |
| #105 | P0 | `docs/e0-readme` | README, .gitignore, лицензия |
| #106 | P1 | `feature/e0-build-script` | tools/build_android.sh |
| #107 | P1 | `test/e0-smoke` | Smoke-тест Qt Test (после создания `tests/`) |
| #108 | P1 | `feature/e0-headless` | Headless-запуск |

### E1. CPU и память — `feature/e1-cpu-core`

| ID | P | Ветка | Задача |
|---|---|---|---|
| #110 | P0 | `feature/e1-ram-banks` | RAM 128 КБ, банки |
| #111 | P0 | `feature/e1-rom-stubs` | ПЗУ №1/№2 заглушки |
| #112 | P0 | `feature/e1-mapper` | MAPPER_ROM/RAM/SRAM |
| #113 | P0 | `feature/e1-cpu-regs` | Регистры, флаги |
| #114 | P0 | `feature/e1-cpu-ld` | LD r,r' / r,n / (HL) / (nn) |
| #115 | P0 | `feature/e1-cpu-alu` | ADD/ADC/SUB/SBC/AND/OR/XOR/CP |
| #116 | P0 | `feature/e1-cpu-branch` | JP/JR/CALL/RET |
| #117 | P0 | `feature/e1-cpu-stack` | PUSH/POP |
| #118 | P0 | `feature/e1-cpu-io` | IN/OUT, диспетчер портов |
| #119 | P0 | `feature/e1-cpu-block` | LDIR/LDDR/OTIR/OTDR/INIR/INDR |
| #120 | P0 | `feature/e1-cpu-bit` | BIT/SET/RES |
| #121 | P0 | `feature/e1-cpu-shift` | RLC/RRC/RL/RR/SLA/SRA/SRL |
| #122 | P0 | `feature/e1-cpu-timing` | Таблица опкод → T |
| #123 | P0 | `feature/e1-runframe` | runFrame(), 133 333 T |
| #124 | P0 | `feature/e1-deterministic` | Детерминированный режим |
| #125 | P0 | `feature/e1-scheduler` | Дискретно-событийная модель, приоритеты |
| #126 | P0 | `feature/e1-ht-accumulator` | Аккумулятор HT, без дрейфа |
| #127 | P0 | `feature/e1-boot-cause` | BOOT_CAUSE, preserved RAM |
| #128 | P0 | `feature/e1-mem-clear` | MEM_CLEAR |
| #129 | P0 | `feature/e1-vblank-order` | Фиксированный порядок vblank |
| #130 | P1 | `feature/e1-headless-run` | Headless-исполнение |
| #131 | P1 | `test/e1-cpu-unit` | Unit-тесты CPU |
| #132 | P1 | `test/e1-memory-unit` | Unit-тесты памяти |
| #133 | P1 | `test/e1-scheduler` | Unit: приоритеты, HT, vblank-флаг |
| #134 | P1 | `test/e1-frame-60` | Integration: 60 кадров = 7 999 980 T |
| #135 | P1 | `test/e1-golden-state` | Golden: дамп после 1000 инструкций |
| #136 | P2 | `test/e1-fuzz-opcodes` | Fuzz: случайные опкоды |
| #137 | P0 | `feature/e1-cpu-registers` | Регистры A/F/BC/DE/HL/SP/PC/IX/IY/AF' |
| #138 | P0 | `feature/e1-io-ports` | Диспетчер I/O-портов, 5 классов |
| #139 | P0 | `feature/e1-port-map` | Перечень портов, документирование |
| #395 | P1 | `test/e1-io-ports` | Unit: все порты, неизвестный порт (ID перенумерован из #140, ADR-029) |
| #396 | P1 | `test/e1-registers` | Unit: регистры, флаги (ID перенумерован из #141, ADR-029) |
| #397 | P2 | `feature/e1-cpu-sysregs` | Поля I, R, IFF1, IFF2, IM в Registers (ID перенумерован из #142, ADR-029) |
| #398 | P2 | `feature/e1-cpu-di-ei` | DI, EI, IM 0/1/2 (ADR-023) (ID перенумерован из #143, ADR-029) |
| #399 | P2 | `feature/e1-cpu-ld-ir` | LD I,A, LD A,I, LD R,A, LD A,R (ADR-023) (ID перенумерован из #144, ADR-029) |
| #400 | P2 | `feature/e1-cpu-retn-reti` | RETN, RETI (ADR-023) (ID перенумерован из #145, ADR-029) |
| #401 | P3 | `test/e1-cpu-sysregs` | Unit: поля, флаги LD A,I/R, PV=IFF2, R на M1 (ID перенумерован из #146, ADR-029) |

### E2. Видео — `feature/e2-video-low-high`

| ID | P | Ветка | Задача |
|---|---|---|---|
| #140 | P0 | `feature/e2-vram-bus` | VRAM 64 КБ, отдельная шина |
| #141 | P0 | `feature/e2-vdc-low` | Low 320×240×4×2 |
| #142 | P0 | `feature/e2-vdc-high` | High 320×200×16×2 + letterbox |
| #143 | P0 | `feature/e2-master-palette` | Мастер-палитра 64×6 |
| #144 | P0 | `feature/e2-palette-ram` | Палитровая RAM |
| #145 | P0 | `feature/e2-pal-select` | PAL_SELECT, PAGE |
| #146 | P0 | `feature/e2-vblank` | VBLANK_STATUS, FRAME_COUNTER |
| #147 | P0 | `feature/e2-framebuffer` | framebuffer() RGBA8888 |
| #148 | P0 | `feature/e2-video-item` | VideoItem + QSGTexture |
| #149 | P0 | `feature/e2-double-buffer` | Двойная буферизация |
| #150 | P0 | `feature/e2-boot-anim` | Экранный тест: 40 кадров, шаг 4 px, клип `(0,0)-(319,199)` (ADR-026) |
| #151 | P0 | `feature/e2-boot-splash` | Splash «PipBoy1975», 96 кадров (`40..135`) (ADR-026) |
| #152 | P1 | `test/e2-video-unit` | Unit: адресация, letterbox |
| #153 | P1 | `test/e2-golden-low` | Golden: low |
| #154 | P1 | `test/e2-golden-high` | Golden: high |
| #155 | P1 | `test/e2-boot-golden` | Golden: кадры 0/39/40/135/136 (ADR-026) |
| #156 | P2 | `test/e2-perf-fps` | FPS ≥ 60 Linux, ≥ 55 Android |

### E3. Шрифт и блиттер — `feature/e3-blitter`

| ID | P | Ветка | Задача |
|---|---|---|---|
| #160 | P0 | `feature/e3-font-builtin` | Встроенный FNT1 |
| #161 | P0 | `feature/e3-font-select` | FONT_SELECT |
| #162 | P0 | `feature/e3-font-normalize` | Нормализация a–z → A–Z |
| #163 | P0 | `feature/e3-blit-fifo` | BLIT_DATA FIFO |
| #164 | P0 | `feature/e3-blit-fill` | FILL |
| #165 | P0 | `feature/e3-blit-copy` | COPY |
| #166 | P0 | `feature/e3-drawplot` | DrawPlot |
| #167 | P0 | `feature/e3-drawline` | DrawLine |
| #168 | P0 | `feature/e3-drawtext` | DrawText + атрибуты |
| #169 | P0 | `feature/e3-clip-letterbox` | Клиппинг |
| #170 | P1 | `test/e3-font-unit` | Unit: 256 глифов |
| #171 | P1 | `test/e3-blit-unit` | Unit: plot, line, text |
| #172 | P1 | `test/e3-golden-text` | Golden: «ПРИВЕТ 123» |
| #173 | P1 | `test/e3-golden-line` | Golden: 8 направлений |
| #174 | P1 | `test/e3-golden-pseudo` | Golden: псевдографика |
| #175 | P2 | `test/e3-perf-text` | Perf: 40 символов ≤ 12 000 T |

### E4. Спрайты и коллизии — `feature/e4-sprites`

| ID | P | Ветка | Задача |
|---|---|---|---|
| #180 | P0 | `feature/e4-slot-table` | Таблица 16×24 Б |
| #181 | P0 | `feature/e4-spr1-parser` | SPR1 заголовок |
| #182 | P0 | `feature/e4-drawsprite` | DrawSprite |
| #183 | P0 | `feature/e4-movesprite` | MoveSprite, MoveSpriteRel |
| #184 | P0 | `feature/e4-clearsprite` | ClearSprite |
| #185 | P0 | `feature/e4-save-under` | Save-under и bg-fill |
| #186 | P0 | `feature/e4-transparent` | Прозрачность |
| #187 | P0 | `feature/e4-scale` | Масштабирование |
| #188 | P0 | `feature/e4-hitbox` | Hitbox, col_group |
| #189 | P0 | `feature/e4-col-bbox` | COL_CHECK bbox |
| #190 | P0 | `feature/e4-col-pixel` | Pixel-perfect |
| #191 | P0 | `feature/e4-col-scan` | COL_SCAN |
| #192 | P0 | `feature/e4-col-first` | COL_FIRST |
| #193 | P1 | `test/e4-slot-unit` | Unit: 16 слотов |
| #194 | P1 | `test/e4-sprite-unit` | Unit: прозрачность, масштаб |
| #195 | P1 | `test/e4-col-unit` | Unit: коллизии |
| #196 | P1 | `test/e4-golden-sprites` | Golden: спрайты |
| #197 | P2 | `test/e4-perf-move` | Perf: MoveSprite ≤ 8 000 T |

### E5. Ввод — `feature/e5-input`

| ID | P | Ветка | Задача |
|---|---|---|---|
| #200 | P0 | `feature/e5-matrix` | Матрица 4×4, 11 кнопок |
| #201 | P0 | `feature/e5-arbitration` | Left — 4 независимых бита (Kempston), Right — last-pressed-wins (ADR-024) |
| #202 | P0 | `feature/e5-service` | Service-кнопки независимы |
| #203 | P0 | `feature/e5-vblank-poll` | Опрос на vblank |
| #204 | P0 | `feature/e5-masks` | STATE/PRESS/UP, `KEMPSTON` `0x1F` = `STATE_LO & 0x1F` |
| #205 | P0 | `feature/e5-fifo` | FIFO 64×2 |
| #206 | P0 | `feature/e5-api` | INPUT_* |
| #207 | P0 | `feature/e5-qml-gamepad` | QML-геймпад |
| #208 | P0 | `feature/e5-host-map` | Маппинг клавиатуры |
| #209 | P1 | `test/e5-mask-unit` | Unit: фронты |
| #210 | P1 | `test/e5-arb-unit` | Unit: Left-диагонали, Right last-pressed-wins, Service независимы |
| #211 | P1 | `test/e5-fifo-unit` | Unit: overflow |
| #212 | P1 | `test/e5-replay` | Детерминированный ввод |

### E6. Звук — `feature/e6-audio`

| ID | P | Ветка | Задача |
|---|---|---|---|
| #220 | P0 | `feature/e6-audio-mode` | AUDIO_MODE |
| #221 | P0 | `feature/e6-speaker` | PC speaker |
| #222 | P0 | `feature/e6-covox` | Covox 735 Б/кадр |
| #223 | P0 | `feature/e6-counter` | Счётчик +735 |
| #224 | P0 | `feature/e6-selector` | Эксклюзивный селектор |
| #225 | P0 | `feature/e6-qt-audio-linux` | QAudioSink Linux |
| #226 | P0 | `feature/e6-aaudio-android` | AAudio Android |
| #227 | P0 | `feature/e6-api` | AUDIO_* |
| #228 | P1 | `feature/e6-memr-stream` | Стриминг Covox из MEMR |
| #229 | P1 | `test/e6-speaker-unit` | Unit: speaker |
| #230 | P1 | `test/e6-covox-unit` | Unit: covox |
| #231 | P1 | `test/e6-golden-wav` | Golden WAV |

### E7. Картридж, save, MEMR — `feature/e7-cartridge`

| ID | P | Ветка | Задача |
|---|---|---|---|
| #240 | P0 | `feature/e7-cart-header` | Парсер CART |
| #241 | P0 | `feature/e7-cart-banks` | Банки ROM |
| #242 | P0 | `feature/e7-fnt1` | FNT1 |
| #243 | P0 | `feature/e7-pal8` | PAL8 |
| #244 | P0 | `feature/e7-spr1` | SPR1 |
| #245 | P0 | `feature/e7-memd` | MEMD |
| #246 | P0 | `feature/e7-memr-read` | MEMR_READ |
| #247 | P0 | `feature/e7-memr-api` | MEMR_* |
| #248 | P0 | `feature/e7-sram-window` | SRAM 16 КБ |
| #249 | P0 | `feature/e7-svh2` | Формат SVH2 |
| #250 | P0 | `feature/e7-save-4slots` | 4 слота × 3584 Б |
| #251 | P0 | `feature/e7-save-offsets` | Смещения `2048 + n × 3584` |
| #252 | P0 | `feature/e7-save-api` | SAVE_* |
| #253 | P0 | `feature/e7-save-date` | Дата из RTC |
| #254 | P0 | `feature/e7-save-file` | .sav 16 КБ |
| #255 | P0 | `feature/e7-save-reject-v1` | Отказ от SVH1 |
| #256 | P0 | `feature/e7-post` | POST, NO CART / BAD CART |
| #257 | P0 | `feature/e7-pack-tool` | tools/pack_cartridge |
| #258 | P1 | `test/e7-header-unit` | Unit: magic, checksum |
| #259 | P1 | `test/e7-memr-unit` | Unit: MEMR |
| #260 | P1 | `test/e7-svh2` | Unit: SVH2 |
| #261 | P1 | `test/e7-save-4slots` | Unit: 4 слота |
| #262 | P1 | `test/e7-save-offsets` | Unit: смещения |
| #263 | P1 | `test/e7-save-v1-reject` | Unit: SVH1 → BAD_HEADER |
| #264 | P1 | `test/e7-save-roundtrip` | Unit: roundtrip 3584 Б |
| #265 | P1 | `test/e7-save-golden-v2` | Golden: `.sav` SVH2 |
| #266 | P2 | `test/e7-fuzz-cart` | Fuzz: CART, SVH2, MEMD |
| #379 | P0 | `feature/e7-svh2` | Формат `SVH2` (ADR-020/029) |
| #380 | P0 | `feature/e7-save-4slots` | 4 слота × 3584 Б |
| #381 | P0 | `feature/e7-save-api-v2` | `SAVE_COUNT`=4, `SAVE_RECORD_SIZE`=3584 |
| #382 | P0 | `feature/e7-save-format-v2` | `SAVE_FORMAT` создаёт `SVH2` |
| #383 | P0 | `feature/e7-save-reject-v1` | Отказ от `SVH1` |
| #384 | P1 | `test/e7-svh2` | Unit: SVH2 |
| #385 | P1 | `test/e7-save-4slots` | Unit: 4 слота |
| #386 | P1 | `test/e7-save-offsets` | Unit: смещения |
| #387 | P1 | `test/e7-save-roundtrip-3584` | Unit: roundtrip 3584 Б |
| #388 | P1 | `test/e7-save-v1-reject` | Unit: SVH1 → `BAD_HEADER` |
| #389 | P1 | `test/e7-save-golden-v2` | Golden: `.sav` SVH2 |

### E8. RTC, HT, LED, вибро — `feature/e8-time-actuators`

| ID | P | Ветка | Задача |
|---|---|---|---|
| #270 | P0 | `feature/e8-rtc` | RTC-календарь |
| #271 | P0 | `feature/e8-rtc-format` | Формат 19 ASCII |
| #272 | P0 | `feature/e8-ht` | HT 32-бит 1 кГц |
| #273 | P0 | `feature/e8-ht-latch` | Защёлка чтения |
| #274 | P0 | `feature/e8-led` | LED |
| #275 | P0 | `feature/e8-vibro` | Вибро |
| #276 | P0 | `feature/e8-downcounters` | Down-counter'ы |
| #277 | P0 | `feature/e8-api` | RTC_*/TIMER_*/LED_*/VIB_* |
| #278 | P0 | `feature/e8-led-boot-codes` | LED-коды загрузки |
| #279 | P0 | `feature/e8-console-rtc` | console.rtc |
| #280 | P0 | `feature/e8-jni-vibrator` | JNI Vibrator |
| #281 | P0 | `feature/e8-jni-time` | JNI системное время |
| #282 | P0 | `feature/e8-qml-led` | LED-индикатор в QML |
| #283 | P1 | `test/e8-rtc-unit` | Unit: RTC |
| #284 | P1 | `test/e8-ht-unit` | Unit: HT wrap, reset |
| #285 | P1 | `test/e8-led-unit` | Unit: LED |
| #286 | P1 | `test/e8-vibro-unit` | Unit: вибро |
| #287 | P1 | `test/e8-led-codes` | Unit: все коды 1–9 |
| #288 | P1 | `test/e8-cpu-indep` | Integration: CPU завис, актуаторы гаснут |
| #289 | P1 | `test/e8-golden-ht` | Golden/Integration: 60 кадров = 999 тиков HT + 7980 T; 1000-й тик на 8 000 000 T (ADR-019) |

### E9. BASIC runtime, монитор, меню — `feature/e9-basic`

| ID | P | Ветка | Задача |
|---|---|---|---|
| #300 | P0 | `feature/e9-vectors` | Таблица векторов ПЗУ №2 |
| #301 | P0 | `feature/e9-monitor` | Монитор |
| #302 | P0 | `feature/e9-token-format` | Токенизированный формат |
| #303 | P0 | `feature/e9-loader` | Загрузчик картриджа |
| #304 | P0 | `feature/e9-interp-arith` | Выражения |
| #305 | P0 | `feature/e9-interp-strings` | Строки, массивы |
| #306 | P0 | `feature/e9-interp-control` | FOR/IF/GOTO/GOSUB |
| #307 | P0 | `feature/e9-interp-api` | Обёртки API |
| #308 | P0 | `feature/e9-errors` | Обработчик ошибок |
| #309 | P0 | `feature/e9-tokenizer` | tools/tokenizer |
| #310 | P0 | `feature/e9-editor` | tools/basic_editor |
| #311 | P0 | `feature/e9-rng` | PRNG xorshift32, API_RNG_* |
| #312 | P0 | `feature/e9-serialize-state` | `SS01` |
| #313 | P0 | `feature/e9-safe-points` | Безопасные точки перехвата |
| #314 | P0 | `feature/e9-save-event` | `SAVE_EVENT` |
| #315 | P0 | `feature/e9-menu-save` | Меню SAVE |
| #316 | P0 | `feature/e9-menu-load` | Меню LOAD |
| #317 | P0 | `feature/e9-menu-confirm` | Экран подтверждения |
| #318 | P0 | `feature/e9-menu-errors` | Сообщения об ошибках |
| #319 | P0 | `feature/e9-menu-render` | Отрисовка оверлея |
| #320 | P0 | `feature/e9-menu-4slots` | Меню на 4 слота |
| #321 | P0 | `feature/e9-menu-nav` | Навигация D-pad |
| #322 | P1 | `test/e9-tokenizer` | Unit: токенизатор |
| #323 | P1 | `test/e9-parser` | Unit: парсер |
| #324 | P1 | `test/e9-control` | Unit: FOR/IF/GOTO/GOSUB |
| #325 | P1 | `test/e9-api-wrappers` | Unit: обёртки API |
| #326 | P1 | `test/e9-errors` | Unit: ошибки |
| #327 | P1 | `test/e9-monitor` | Unit: монитор |
| #328 | P1 | `test/e9-hello-golden` | Golden: PRINT |
| #329 | P1 | `test/e9-sprite-demo` | Integration: спрайт по KEY |
| #330 | P1 | `test/e9-sound-demo` | Integration: SOUND → WAV |
| #331 | P1 | `test/e9-save-demo` | Integration: SAVE_WRITE из BASIC |
| #332 | P1 | `test/e9-rng-unit` | Unit: xorshift, RNG_RANGE |
| #333 | P1 | `test/e9-rng-deterministic` | Golden: фиксированный seed |
| #334 | P1 | `test/e9-menu-sm` | Unit: все переходы |
| #335 | P1 | `test/e9-menu-nav` | Unit: навигация по 4 слотам |
| #336 | P1 | `test/e9-serialize` | Unit: roundtrip переменных |
| #337 | P1 | `test/e9-save-event` | Unit: SAVE_EVENT |
| #338 | P1 | `test/e9-save-load-cycle` | Integration: полный цикл |
| #339 | P1 | `test/e9-state-size-3584` | Unit: лимит 3584 Б |
| #340 | P1 | `test/e9-menu-golden` | Golden: 5 кадров меню |
| #341 | P2 | `test/e9-perf-print` | Perf: строка 40 символов |
| #342 | P2 | `test/e9-fuzz-tokenizer` | Fuzz: случайные строки |
| #343 | P0 | `feature/e9-token-table` | Таблица токенов ZX Spectrum `0xA5–0xFF` (ADR-014/029) |
| #344 | P0 | `feature/e9-number-format` | Формат чисел: ASCII + `0x0E` + 5 байт |
| #345 | P0 | `feature/e9-tokenizer-zx` | Токенизатор ZX Spectrum на dev-машине |
| #346 | P0 | `feature/e9-no-tokenize` | Отключение токенизации в `REM`, кавычках, `DATA`, `DEF FN` |
| #347 | P0 | `feature/e9-interp-zx` | Интерпретатор ZX Spectrum-токенов в ПЗУ №1 |
| #348 | P1 | `test/e9-token-table` | Unit: таблица токенов |
| #349 | P1 | `test/e9-number-format` | Unit: числа 5 байт |
| #350 | P1 | `test/e9-no-tokenize` | Unit: `REM`, кавычки, `DATA`, `DEF FN` |
| #351 | P1 | `test/e9-interp-zx` | Integration: ZX Spectrum-программа |
| #390 | P1 | `feature/e9-menu-4slots` | Меню: 4 слота (15.8) |
| #391 | P1 | `test/e9-menu-4slots` | Unit: навигация по 4 слотам |
| #392 | P1 | `test/e9-state-size-3584` | Unit: лимит 3584 Б |
| #393 | P2 | `feature/e9-menu-layout-4` | Окно меню 300×140 |
| #394 | P2 | `docs/e7-svh2-format` | Документировать `SVH2` |

### E10. Android и релиз — `feature/e10-android-release`

| ID | P | Ветка | Задача |
|---|---|---|---|
| #402 | P0 | `feature/e10-lifecycle` | onPause/onResume |
| #403 | P0 | `feature/e10-standby` | Standby/wake, preserved RAM, `.state` |
| #404 | P0 | `feature/e10-warm-boot` | Warm boot ≤ 100 мс |
| #405 | P0 | `feature/e10-saf` | SAF-импорт `.cart` |
| #406 | P0 | `feature/e10-storage` | filesDir |
| #407 | P0 | `feature/e10-audio-focus` | AudioManager |
| #408 | P0 | `feature/e10-keep-screen` | FLAG_KEEP_SCREEN_ON |
| #409 | P0 | `feature/e10-vibrate-perm` | Разрешение VIBRATE |
| #410 | P0 | `feature/e10-deterministic` | Детерминированный режим |
| #411 | P0 | `feature/e10-replay` | Формат реплея |
| #412 | P0 | `feature/e10-debugger-qml` | Отладчик |
| #413 | P0 | `feature/e10-settings-qml` | Настройки |
| #414 | P0 | `feature/e10-signing` | Подпись APK |
| #415 | P1 | `test/e10-lifecycle` | Integration: pause/resume |
| #416 | P1 | `test/e10-warm-golden` | Golden: warm boot хеш |
| #417 | P1 | `test/e10-replay-golden` | Golden: реплей 600 кадров |
| #418 | P1 | `test/e10-fps` | Perf: ≥ 55 FPS |
| #419 | P1 | `test/e10-latency` | Perf: звук ≤ 100 мс |
| #420 | P1 | `docs/e10-user-guide` | Пользовательская документация |
| #421 | P2 | `test/e10-cold-timing` | Perf: cold boot ≤ 3 с |
| #422 | P2 | `test/e10-manual-30min` | Manual: 30 минут игры |

## 10.4. Workflow разработчика

### Начало задачи

```bash
git checkout main
git pull --ff-only
git checkout -b feature/e1-cpu-block-ops
```

### Работа

```bash
git add plugins/core/cpu.cpp tests/cpu_block_test.cpp
git commit -m "feat(cpu): add LDIR/LDDR block instructions"
git commit -m "test(cpu): cover BC=0/1/65535 for LDIR"
```

### Синхронизация

```bash
git fetch origin
git rebase origin/main
```

### Push и PR

```bash
git push -u origin feature/e1-cpu-block-ops
```

### PR-шаблон:

```mardown
## Что
Реализованы LDIR/LDDR/OTIR/OTDR/INIR/INDR.

## Зачем
Closes #119.

## Как
- Таблица опкодов дополнена
- Тайминги 21/16 T
- Флаги Z/C/N/P/V

## Тесты
- [x] cpu_block_test
- [x] cpu_timing_test
- [x] ASan/UBSan
- [x] Golden не затронуты

## Чек-лист
- [x] DoD этапа
- [x] Документация обновлена
- [x] CI зелёный
```

### Merge

Squash and merge. Заголовок squash-коммита = заголовок PR. Ветка удаляется.

### Релиз

Релиз и теги — только через `tools/ci/set_tag.sh <версия>` (ADR-027): скрипт пишет `version.txt`, коммитит, создаёт **подписанный** аннотированный тег (`git tag -s -a`) и пушит теги (`git push --tags`); сам коммит в ветку не пушится. Ручное создание unsigned-тегов не допускается.

```bash
git checkout main
git pull --ff-only
tools/ci/set_tag.sh 1.0.0
```

### Hotfix

```bash
git checkout release/1.0
git checkout -b hotfix/1.0.1-save-date-null
git commit -m "fix(save): handle null RTC date"
git checkout main
git pull --ff-only
tools/ci/set_tag.sh 1.0.1
```


## 10.5. CI-пайплайн

### На каждый PR

Фактические workflows (`.github/workflows/`): `ci-linux.yml` (`build-debug`, `build-release`, `asan-ubsan`), `ci-android.yml` (`build-android`), `release.yml` (на тег `v*`). Метки — `.github/labels.yml`, `stage:0`…`stage:10` соответствуют этапам `09_План_реализации.md`.

| Job | Что | Блокирует merge |
|---|---|---|
| `build-debug` | CMake Debug, Qt 6.12 | да |
| `build-release` | CMake Release, Qt 6.12 | да |
| `asan-ubsan` | ASan + UBSan (Debug) | да |
| `build-android` | SDK 34/NDK r26b, arm64-v8a, minSdk 28/target 34, APK | да |
| `test-unit` / `test-golden` / `test-deterministic` | `ctest` только при наличии `tests/` и `BUILD_TEST=ON`; до E0 шаг не запускается | да (после E0) |
| `coverage` | ≥ 70% | нет (warning) |
| `clang-format` | форматирование | нет |
| `clang-tidy` | статический анализ | нет |

> До появления каталога `tests/` CI не должен создавать ложное ощущение тестов: `ctest` не запускается, в логе — предупреждение (ADR-027).

### На main
- package — артефакт `FancyConsole` и Android APK при наличии SDK/NDK.

### На тег `v*`
- `release.yml` собирает Linux Release (`build/app/FancyConsole`) и Android APK, публикует GitHub Release с changelog; тег создаётся только `tools/ci/set_tag.sh`.


## 10.6. Правила review

- 1 approval обязателен.
- Автор не мержит сам (кроме hotfix).
- Review в течение 24 часов.
- Diff ≤ 400 строк; иначе дробить PR.
- Один PR = одна задача.


## 10.7. Трассируемость

| Что | Где |
|---|---|
| Требование | `01`–`15` MD |
| Эпик | issue с `epic`, `stage:N` |
| Задача | issue с `task`, `stage:N`, `P0/P1/P2` |
| Ветка | `feature/eN-...` |
| Коммит | `feat(scope): ...` |
| PR | `Closes #N` |
| Тест | `test/eN-...`, файл `tests/...` |
| Релиз | milestone `vX.Y.Z`, тег `vX.Y.Z` |

## 10.8. Сводка по этапам и веткам

Пакет/URI приложения — `io.github.zanyxdev.funcyconsole`; target — `FancyConsole`, артефакт Linux — `build/app/FancyConsole` (ADR-027). Ветка `specs` содержит спецификацию/ADR; реализация — в `feature/eN-*`.

| Этап | Feature-ветка | Milestone | Тег |
|---|---|---|---|
| E0 | `feature/e0-project-skeleton` | v0.1.0 | v0.1.0 |
| E1 | `feature/e1-cpu-core` | v0.2.0 | v0.2.0 |
| E2 | `feature/e2-video-low-high` | v0.3.0 | v0.3.0 |
| E3 | `feature/e3-blitter` | v0.4.0 | v0.4.0 |
| E4 | `feature/e4-sprites` | v0.5.0 | v0.5.0 |
| E5 | `feature/e5-input` | v0.6.0 | v0.6.0 |
| E6 | `feature/e6-audio` | v0.7.0 | v0.7.0 |
| E7 | `feature/e7-cartridge` | v0.8.0 | v0.8.0 |
| E8 | `feature/e8-time-actuators` | v0.9.0 | v0.9.0 |
| E9 | `feature/e9-basic` | v0.10.0 | v0.10.0 |
| E10 | `feature/e10-android-release` | v1.0.0 | v1.0.0 |

## 10.9. Чек-лист перед PR

- [ ] Ветка названа по шаблону
- [ ] Conventional Commits
- [ ] `git rebase origin/main`
- [ ] Все тесты этапа проходят
- [ ] ASan/UBSan чисто
- [ ] Golden не изменились
- [ ] Детерминированный прогон — одинаковый хеш
- [ ] Документация обновлена
- [ ] Mermaid-схемы актуальны
- [ ] DoD этапа выполнен
- [ ] PR-шаблон заполнен
- [ ] `Closes #N`
- [ ] CI зелёный
- [ ] Review получен

## 10.10. Чек-лист перед релизом

- [ ] Все эпики milestone закрыты
- [ ] Все P0/P1 задачи закрыты
- [ ] CI на `release/x.y` зелёный
- [ ] Golden 0 байт
- [ ] Реплей 600 кадров совпадает
- [ ] APK подписан, пакет `io.github.zanyxdev.funcyconsole`, API 28 и 34
- [ ] Linux-артефакт `build/app/FancyConsole` собран
- [ ] 30 минут игры без crash
- [ ] 60 FPS на среднем устройстве
- [ ] Звук ≤ 100 мс, вибрация работает
- [ ] Changelog сгенерирован
- [ ] Подписанный тег `vX.Y.Z` создан через `tools/ci/set_tag.sh` (ADR-027)
- [ ] GitHub Release опубликован (`release.yml`)
- [ ] Документация пользователя обновлена


