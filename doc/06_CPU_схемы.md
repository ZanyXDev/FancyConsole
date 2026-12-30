# 06. CPU: mermaid-схемы

Документ дополняет `06_CPU_порты.md` и `12_Главный_цикл.md`. Содержит диаграммы архитектуры CPU, регистров, карты памяти, I/O-портов, тайминга, сброса и взаимодействия с периферией.

## 1. Общая архитектура CPU

```mermaid
flowchart TB
    subgraph CPU["CPU (Z80-подобный, 8 МГц)"]
        ALU[АЛУ]
        REGS[Регистры]
        FLAGS[Флаги F]
        CTRL[Устройство управления]
        PC[PC]
        SP[SP]
        IR[Регистр команд]
        DEC[Дешифратор]
    end

    subgraph BUS["Шины"]
        AB["Шина адреса 16 бит"]
        DB["Шина данных 8 бит"]
        IOB["I/O-шина 16 бит адрес / 8 бит данные"]
        CTRL_BUS["Шина управления"]
    end

    subgraph MEM["Память 64 КБ"]
        ROM1["ПЗУ №1 0x0000–0x3FFF"]
        ROM2["ПЗУ №2 0x4000–0x7FFF"]
        WIN_ROM["Окно ROM 0x8000–0x9FFF"]
        WIN_RAM["Окно RAM 0xA000–0xBFFF"]
        WIN_SRAM["Окно SRAM 0xC000–0xCFFF"]
        SYS["Системная RAM 0xD000–0xDFFF"]
        WIN2["Второе окно 0xE000–0xFFFF"]
    end

    subgraph IO["I/O-периферия"]
        VIDEO[Видео]
        BLIT[Блиттер]
        AUDIO[Аудио]
        INPUT[Ввод]
        RTCHT[RTC/HT]
        ACT[LED/Вибро]
        MAPPER[Мапперы]
        SYSIO[Система]
    end

    PC --> AB
    SP --> AB
    REGS --> AB
    REGS --> DB
    ALU --> REGS
    ALU --> FLAGS
    CTRL --> IR
    IR --> DEC
    DEC --> CTRL
    CTRL --> CTRL_BUS
    AB --> MEM
    DB --> MEM
    AB --> IOB
    DB --> IOB
    IOB --> IO
    CTRL_BUS --> MEM
    CTRL_BUS --> IO
```

## 2. Регистры CPU

```mermaid
flowchart LR
    subgraph R8["8-битные"]
        A[A]
        F[F]
        B[B]
        C[C]
        D[D]
        E[E]
        H[H]
        L[L]
    end

    subgraph R16["16-битные пары"]
        AF[AF]
        BC[BC]
        DE[DE]
        HL[HL]
        PC[PC]
        SP[SP]
    end

    subgraph RIDX["Индексные"]
        IX[IX]
        IY[IY]
    end

    subgraph RALT["Альтернативные"]
        AF2["AF'"]
        BC2["BC'"]
        DE2["DE'"]
        HL2["HL'"]
    end

    subgraph RSYS["Служебные"]
        I[I]
        R[R]
        IFF[IFF1/IFF2]
        IM[IM]
    end

    A --> AF
    F --> AF
    B --> BC
    C --> BC
    D --> DE
    E --> DE
    H --> HL
    L --> HL

    IX -.индекс.-> HL
    IY -.индекс.-> HL
    AF -.обмен.-> AF2
    BC -.обмен.-> BC2
    DE -.обмен.-> DE2
    HL -.обмен.-> HL2
```

## 3. Флаги (`F`)

```mermaid
flowchart LR
    subgraph FLAGS["Регистр F (8 бит)"]
        S["bit 7: S (знак)"]
        Z["bit 6: Z (ноль)"]
        R5["bit 5: —"]
        H["bit 4: H (полуперенос)"]
        R3["bit 3: —"]
        PV["bit 2: P/V (чётность/переполнение)"]
        N["bit 1: N (вычитание)"]
        C["bit 0: C (перенос/заём)"]
    end

    ALU[АЛУ] --> FLAGS
    FLAGS --> COND["Условия переходов"]
    COND --> NZ[NZ]
    COND --> ZC[Z]
    COND --> NC[NC]
    COND --> CC[C]
    COND --> PO[PO]
    COND --> PE[PE]
    COND --> P[P]
    COND --> M[M]
```

## 4. Карта адресного пространства

```mermaid
flowchart TB
    subgraph SPACE["64 КБ адресное пространство"]
        direction TB
        A["0x0000–0x3FFF<br/>ПЗУ №1 BASIC runtime 16 КБ<br/>R"]
        B["0x4000–0x7FFF<br/>ПЗУ №2 API + монитор 16 КБ<br/>R"]
        C["0x8000–0x9FFF<br/>Окно ROM картриджа 8 КБ<br/>банки 0–15, R"]
        D["0xA000–0xBFFF<br/>Окно RAM консоли 8 КБ<br/>банки 0–15, R/W"]
        E["0xC000–0xCFFF<br/>Окно SRAM картриджа 4 КБ<br/>банки 0–3, R/W"]
        F["0xD000–0xDEFF<br/>Системная RAM 3.75 КБ<br/>0xD800–0xD97F спрайты<br/>0xDE80–0xDEFF USR-буфер"]
        P["0xDF00–0xDFFF<br/>Preserved RAM 256 Б"]
        G["0xE000–0xFFFF<br/>Второе окно RAM/ROM 8 КБ<br/>по выбору MAPPER_WIN2"]
    end

    subgraph MAP["Мапперы"]
        MROM[MAPPER_ROM]
        MRAM[MAPPER_RAM]
        MSRAM[MAPPER_SRAM]
        MWIN2[MAPPER_WIN2]
    end

    MROM --> C
    MRAM --> D
    MSRAM --> E
    MWIN2 --> G
```

## 5. I/O-пространство и порты

```mermaid
flowchart TB
    subgraph IOBUS["I/O-пространство (16-бит адрес, 8-бит данные)"]
        direction TB

        subgraph VIDEO["Видео 0x00–0x0D"]
            V1[VIDEO_DATA 0x00]
            V2[VIDEO_ADDR 0x01–0x02]
            V3[VIDEO_CTRL 0x03]
            V4[PAGE 0x05]
            V5[PAL_SELECT 0x06]
            V6[PAL_DATA 0x07]
            V7[VBLANK_STATUS 0x0B]
            V8[FRAME_COUNTER 0x0C–0x0D]
        end

        subgraph BLITTER["Блиттер 0x10–0x1B"]
            B1[BLIT_DATA 0x10]
            B2[BLIT_CMD 0x11]
            B3[BLIT_CTRL 0x12]
            B4[BLIT_STATUS 0x13]
            B5[BLIT_X/Y 0x14–0x17]
        end

        subgraph AUDIO["Аудио 0x20–0x26"]
            A1[AUDIO_MODE 0x20]
            A2[AUDIO_STATUS 0x21]
            A3[AUDIO_SPEAKER_PERIOD 0x22]
            A4[AUDIO_COVOX_DATA 0x23]
            A5[AUDIO_COUNTER 0x24–0x25]
        end

        subgraph INPUT["Ввод 0x30–0x3A"]
            I0[KEMPSTON 0x1F]
            I1[INPUT_STATE 0x30–0x31]
            I2[INPUT_PRESS 0x32–0x33]
            I3[INPUT_UP 0x34–0x35]            
            I4[INPUT_EVENT 0x36]
            I4b[INPUT_CTRL 0x37]
            I5[INPUT_STATUS 0x38]
        end

        subgraph RTCHT["RTC/HT 0x40–0x47"]
            R1[RTC_ADDR 0x40]
            R2[RTC_DATA 0x41]
            R3[RTC_CTRL 0x42]
            R4[HT_LO..HI 0x44–0x47]
        end

        subgraph ACT["LED/Вибро 0x50–0x5E"]
            L1[LED_COLOR 0x50]
            L2[LED_DUR 0x52–0x53]
            L3[LED_CTRL 0x54]
            L4[VIB_INTENSITY 0x58]
            L5[VIB_DUR 0x59–0x5A]
            L6[VIB_CTRL 0x5B]
        end

        subgraph MAP["Мапперы 0x60–0x63"]
            M1[MAPPER_ROM 0x60]
            M2[MAPPER_RAM 0x61]
            M3[MAPPER_SRAM 0x62]
            M4[MAPPER_WIN2 0x63]
        end

        subgraph SYS["Система 0x70–0x7F"]
            S1[SYS_CTRL 0x70]
            S2[SYS_STATUS 0x71]
            S3[BOOT_CAUSE 0x72]
            S4[MEM_CTRL 0x73]
            S5[PRNG 0x75–0x79]
            S6[DEBUG_PORT 0x7F]
            S7[PRESERVED_MAGIC 0x7A]

        end
    end
```

## 6. Классы портов и доступ

```mermaid
flowchart LR
    CPU[CPU IN/OUT] --> DISP[Диспетчер портов]

    DISP --> IMM[Immediate]
    DISP --> STR[Strobed]
    DISP --> STA[Status]
    DISP --> LAT[Latched]
    DISP --> CMD[Command]

    IMM --> IMM_R["Чтение: последнее записанное"]
    IMM --> IMM_W["Запись: сразу или на vblank"]

    STR --> STR_W["Запись: FIFO / действие"]
    STR --> STR_OV["При переполнении: OVERFLOW, байт отбрасывается"]

    STA --> STA_R["Чтение: статус/значение"]
    STA --> STA_RTC["Read-to-clear для VBLANK_STATUS"]

    LAT --> LAT_R["Чтение младшего: защёлка старших"]
    LAT --> LAT_RST["Сброс защёлки при reset"]

    CMD --> CMD_W["Запись 1: запуск"]
    CMD --> CMD_NB["Не блокирует CPU"]

    DISP --> UNK["Несуществующий порт"]
    UNK --> UNK_R["Чтение: 0xFF"]
    UNK --> UNK_W["Запись: no-op"]
```

## 7. Взаимодействие CPU с блиттером

```mermaid
sequenceDiagram
    participant CPU
    participant BLIT as Блиттер
    participant VRAM

    CPU->>BLIT: BLIT_CMD = FILL
    CPU->>BLIT: BLIT_X/Y, W/H, COLOR
    CPU->>BLIT: BLIT_CTRL = start
    BLIT->>BLIT: BUSY = 1
    BLIT->>VRAM: FILL прямоугольника
    Note over CPU,BLIT: CPU продолжает работу
    BLIT-->>BLIT: DONE = 1, BUSY = 0
    CPU->>BLIT: BLIT_STATUS (polling)
    BLIT-->>CPU: DONE
    CPU->>BLIT: BLIT_CTRL = abort (опционально)
```

## 8. Взаимодействие CPU с аудио

```mermaid
sequenceDiagram
    participant CPU
    participant AUD as Аудио
    participant BUF as Кольцевой буфер
    participant VBL as Vblank

    CPU->>AUD: AUDIO_MODE = covox
    Note over AUD: Применяется на vblank

    loop Каждый кадр
        CPU->>BUF: AUDIO_COVOX_DATA × 735
        VBL-->>AUD: vblank
        AUD->>AUD: counter += 735
        AUD->>BUF: забрать 735 байт
        alt данных меньше 735
            AUD->>AUD: underrun, 0x80
        end
    end
```

## 9. Взаимодействие CPU с вводом

```mermaid
sequenceDiagram
    participant CPU
    participant INP as Ввод
    participant FIFO

    VBL-->>INP: vblank
    INP->>INP: опрос матрицы 4×4
    INP->>INP: Left — независимые биты (Kempston)
    INP->>INP: Right — last-pressed-wins
    INP->>INP: Service — независимы
    INP->>INP: STATE, PRESS_MASK, UP_MASK
    INP->>INP: KEMPSTON = STATE_LO & 0x1F
    INP->>FIFO: события KEY_PRESS/KEY_PRESSED/KEY_UP

    CPU->>INP: INPUT_STATE
    INP-->>CPU: STATE
    CPU->>INP: INPUT_PRESS
    INP-->>CPU: PRESS_MASK
    CPU->>INP: INPUT_EVENT
    INP-->>CPU: type + button
```

## 10. Взаимодействие CPU с HT, LED, вибро

```mermaid
sequenceDiagram
    participant CPU
    participant HT
    participant LED as LED/Вибро

    loop Каждый тик HT (1 мс)
        HT->>LED: тик
        LED->>LED: декремент down-counter
        alt counter = 0
            LED->>LED: off, EXPIRED = 1
        end
    end

    CPU->>LED: LED_SET(color, bright, duration)
    LED->>LED: загрузить down-counter
    CPU->>LED: VIB_SET(intensity, duration)
    LED->>LED: загрузить down-counter
    CPU->>LED: LED_STATUS / VIB_STATUS
    LED-->>CPU: on/expired/counting
    CPU->>LED: LED_REMAIN / VIB_REMAIN
    LED-->>CPU: остаток мс
```

## 11. Сброс CPU

```mermaid
stateDiagram-v2
    [*] --> POWER_ON
    POWER_ON --> RESET_COLD: подача питания
    POWER_ON --> RESET_HARD: аппаратный reset
    POWER_ON --> RESET_SOFT: SYS_CTRL.reset

<<<<<<< HEAD
    RESET_COLD --> INIT_MEM: очистка RAM/VRAM
    INIT_MEM --> INIT_PERIPH: инициализация портов
    INIT_PERIPH --> BOOT_LOADER: PC = 0x0000

    RESET_HARD --> INIT_PERIPH
    RESET_SOFT --> BOOT_LOADER

    BOOT_LOADER --> RUN
    RUN --> RESET_SOFT: SYS_CTRL.reset
    RUN --> SLEEP: SYS_CTRL.sleep
    SLEEP --> RESET_HARD: wake
    RESET_COLD --> INIT_MEM: очистка RAM/VRAM/системной RAM/preserved RAM
    INIT_MEM --> INIT_PERIPH: инициализация портов, HT=0, LED/вибро/AUDIO_MODE off
    INIT_PERIPH --> BOOT_LOADER: PC = 0x0000, BOOT_CAUSE=COLD

    RESET_HARD --> INIT_PERIPH
    RESET_SOFT --> BOOT_LOADER: PC = 0x0000, память не очищается, LED/вибро/AUDIO_MODE off, BOOT_CAUSE=SOFT

    BOOT_LOADER --> RUN
    RUN --> RESET_SOFT: SYS_CTRL bit0
    RUN --> SLEEP: SYS_CTRL bit1 (сохранить preserved RAM)
    SLEEP --> RESET_HARD: SYS_CTRL bit2 (wake, BOOT_CAUSE=WARM)
```

## 12. Прерывания и polling

```mermaid
flowchart LR
    subgraph POLL["Polling (основной режим)"]
        P1[VBLANK_STATUS]
        P2[INPUT_STATE]
        P3[AUDIO_STATUS]
        P4[BLIT_STATUS]
        P5[HT_LO..HI]
        P6[LED_STATUS]
    end

    subgraph IRQ["Прерывания (не требуются)"]
        I1[NMI — аварийный дамп]
        I2[IRQ vblank — опционально]
    end

    CPU[CPU] --> POLL
    CPU -.-> IRQ
```

## 13. Тайминг кадра

```mermaid
flowchart LR
    subgraph FRAME["Кадр 133 333 T @ 8 МГц"]
        T0["T = 0"] --> LOOP["Исполнение CPU"]
        LOOP --> EVT["Ближайшее событие"]
        EVT --> HANDLE["Обработка события"]
        HANDLE --> LOOP
        LOOP --> END["T = 133 333"]
        END --> VBL["Vblank-обработка"]
        VBL --> READY["frameReady"]
    end

    subgraph EVENTS["События"]
        E1[HT_TICK 8 000 T]
        E2[BLIT_DONE]
        E3[VBLANK]
        E4[RESET]
    end

    EVT --> EVENTS
```

## 14. Сводная диаграмма CPU и периферии

```mermaid
flowchart TB
    CPU[CPU]

    subgraph MEM["Память"]
        M1[ПЗУ №1]
        M2[ПЗУ №2]
        M3[RAM 128 КБ]
        M4[SRAM 16 КБ]
        M5[Системная RAM 4 КБ]                
        M6[Preserved RAM 256 Б]
    end

    subgraph MAP["Мапперы"]
        MP1[MAPPER_ROM]
        MP2[MAPPER_RAM]
        MP3[MAPPER_SRAM]
    end

    subgraph IO["I/O-порты"]
        IO1[Видео]
        IO2[Блиттер]
        IO3[Аудио]
        IO4[Ввод]
        IO5[RTC/HT]
        IO6[LED/Вибро]
        IO7[Система]
    end

    subgraph PERIPH["Периферия"]
        P1[Видео-контроллер + VRAM]
        P2[Блиттер]
        P3[Аудио]
        P4[Ввод]
        P5[RTC + HT]
        P6[LED + Вибро]
        P7[Мапперы]
    end

    CPU --> MEM
    CPU --> MAP
    CPU --> IO
    MAP --> M3
    MAP --> M4
    IO1 --> P1
    IO2 --> P2
    IO3 --> P3
    IO4 --> P4
    IO5 --> P5
    IO6 --> P6
    IO7 --> P7
```

## 15. Машина состояний CPU

```mermaid
stateDiagram-v2
    [*] --> RESET
    RESET --> FETCH: PC = 0x0000
    FETCH --> DECODE: чтение опкода
    DECODE --> EXEC: выбор инструкции
    EXEC --> FETCH: обычная инструкция
    EXEC --> IO: IN/OUT
    IO --> FETCH: T = 11–12
    EXEC --> HALT: HALT
    HALT --> FETCH: vblank или reset
    EXEC --> RESET: RESET
    EXEC --> SLEEP: SYS_CTRL.sleep
    SLEEP --> RESET: wake
```

## 16. Пример: цикл `runFrame()`

```mermaid
sequenceDiagram
    participant CPU
    participant SCHED as Планировщик
    participant VDC as Видео
    participant INP as Ввод
    participant AUD as Аудио
    participant HT as HT

    CPU->>SCHED: runFrame()
    loop до T = 133 333
        SCHED->>CPU: stepUntil(next_event)
        CPU-->>SCHED: executed T
        SCHED->>HT: processHtAccumulator() (HT_TICK каждые 8 000 T)
        SCHED->>VDC: BLIT_DONE (если готов)
    end
    SCHED->>VDC: VBLANK
    SCHED->>SCHED: FRAME_COUNTER++ (один раз)
    VDC->>INP: опрос матрицы
    VDC->>AUD: +735 семплов
    VDC->>VDC: применить PAGE/PAL/FONT/AUDIO_MODE
    SCHED-->>CPU: frameReady
```

## Примечания

Диаграммы дополняют `06_CPU_порты.md` и `12_Главный_цикл.md`.
