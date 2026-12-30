# Тесты FancyConsole

Краткий указатель. Детали — в `doc/27_Тестирование.md`, общая часть — в `doc/ADR-032_Тестирование_QTest_и_Data_Driven.md`.

## Структура

```
tests/
├── README.md                      # этот файл
├── CMakeLists.txt                 # корневой CMake для тестов
├── common/                        # общие mock-объекты
│   ├── mock_memory.hpp/.cpp       # MockMemory : MemoryBus
│   └── mock_io.hpp/.cpp           # MockIo : IoBus
├── cpu/                           # unit-тесты CPU
│   ├── CMakeLists.txt
│   ├── test_cpu.hpp
│   └── test_cpu.cpp
└── memory/                        # data-driven тесты памяти и I/O
    ├── CMakeLists.txt
    ├── test_memory.hpp
    └── test_memory.cpp
```

## Сборка и запуск

```bash
# Конфигурация с тестами
cmake -B build/Desktop_Debug -DCMAKE_BUILD_TYPE=Debug -DBUILD_TEST=ON

# Сборка
cmake --build build/Desktop_Debug -j

# Все тесты
ctest --test-dir build/Desktop_Debug --output-on-failure

# Конкретный тест
ctest --test-dir build/Desktop_Debug -R test_cpu --output-on-failure
ctest --test-dir build/Desktop_Debug -R test_memory --output-on-failure

# Напрямую
./build/Desktop_Debug/tests/cpu/test_cpu
./build/Desktop_Debug/tests/memory/test_memory
```

## Формат

- **QTest** (Qt 6.12, `Qt6::Test`).
- **Data-Driven Testing**: парные слоты `имяТеста_data()` + `имяТеста()`.
- **QTEST_MAIN** в каждом тестовом `.cpp`.
- **Q_OBJECT** в `.hpp`, `private slots:` — тестовые методы.
- **QCOMPARE**, **QVERIFY**, **QVERIFY2** — ассерты.
- **QFETCH** — извлечение данных из таблицы.
- **QTest::addColumn<T>("name")** + **QTest::newRow("label") << v1 << v2** — заполнение таблицы.

## Что тестируется

| Каталог | Тестовый класс | Что проверяет |
|---|---|---|
| `tests/cpu/` | `TestCpu` | `reset`, `step` (NOP, HALT, illegal), `stepUntil`, `cycles`, `halted`, `lastStatus`, детерминизм |
| `tests/memory/` | `TestMemory` (Data-Driven) | `MockMemory` (read/write, счётчики, last-поля, `resetCounters`, `fill`), `MockIo` (in/out, счётчики) |

Детали — в `doc/27_Тестирование.md`.

## Покрытие

| Компонент | Покрытие | Статус |
|---|---|---|
| `CPU::reset()` | 100% | ✅ |
| `CPU::step()` (NOP, HALT, illegal) | частично | ⚠️ |
| `CPU::stepUntil()` | 100% | ✅ |
| `CPU::cycles()` | 100% | ✅ |
| `CPU::halted()` | 100% | ✅ |
| `CPU::lastStatus()` | 100% | ✅ |
| `CPU::regs()` | 100% | ✅ |
| `MemoryBus` (через `MockMemory`) | 100% | ✅ |
| `IoBus` (через `MockIo`) | 100% | ✅ |
| Арифметика CPU | 0% | ❌ |
| Переходы CPU | 0% | ❌ |
| Стек CPU | 0% | ❌ |
| Биты/сдвиги CPU | 0% | ❌ |
| Блочные CPU | 0% | ❌ |
| I/O CPU | 0% | ❌ |
| Служебные регистры | 0% | ❌ |
| Флаги | 0% | ❌ |
| Тайминги | 0% | ❌ |
| Детерминизм (600 кадров) | 0% | ❌ |

## Добавление новых тестов

### Unit-тест в `tests/cpu/`

```cpp
// tests/cpu/test_cpu.hpp
private slots:
    void addA_b_setsCarryFlag();
```

```cpp
// tests/cpu/test_cpu.cpp
void TestCpu::addA_b_setsCarryFlag() {
    MockMemory mem;
    MockIo io;
    CPU cpu(mem, io);
    cpu.reset();

    cpu.regs().a = 0xFF;
    cpu.regs().b = 0x01;
    mem.data()[0x0000] = 0x80; // ADD A, B

    cpu.step();

    QVERIFY(cpu.regs().f & Flags::C);
    QCOMPARE(cpu.regs().a, uint8_t(0x00));
}
```

### Data-Driven тест в `tests/memory/`

```cpp
// tests/memory/test_memory.hpp
private slots:
    void newTest_data();
    void newTest();
```

```cpp
// tests/memory/test_memory.cpp
void TestMemory::newTest_data() {
    QTest::addColumn<int>("input");
    QTest::addColumn<int>("expected");

    QTest::newRow("case 1") << 1 << 2;
    QTest::newRow("case 2") << 2 << 4;
}

void TestMemory::newTest() {
    QFETCH(int, input);
    QFETCH(int, expected);

    QCOMPARE(input * 2, expected);
}
```

### CMake

Добавить `.cpp` в `tests/cpu/CMakeLists.txt` или `tests/memory/CMakeLists.txt`:

```cmake
add_executable(test_cpu
    test_cpu.cpp
    test_cpu_new.cpp
)
```

## Правила

1. **Один тестовый класс — один `.cpp`** (или несколько `.cpp` с общим `.hpp`).
2. **Q_OBJECT** — в `.hpp`.
3. **QTEST_MAIN** — в `.cpp` (один раз на тестовый класс).
4. **Data-Driven** — для табличных проверок (граничные значения, множества входов).
5. **Unit** — для отдельных сценариев (reset, step, halt).
6. **Mock** — в `tests/common/`, не в `tests/cpu/` или `tests/memory/`.
7. **Не коммитить** `build/`, `*.moc`, `moc_*.cpp`.
8. **Именование**: `test_<module>.cpp`, `Test<Module>`.
9. **`tests/README.md`** — краткий указатель; детали — в `doc/27_Тестирование.md`.
10. **`doc/27_Тестирование.md`** — спецификация тестов; `ADR-032` — общая часть.

## Ссылки

- `doc/27_Тестирование.md` — спецификация тестов
- `doc/ADR-032_Тестирование_QTest_и_Data_Driven.md` — общая часть
- `doc/09_План_реализации.md` — этапы
- `doc/10_Git_ветки_и_задачи.md` — задачи
- `doc/06_CPU_порты.md` — регистры, порты, карта
- `doc/06_CPU_команды.md` — инструкции
- `doc/07_Тайминги.md` — тайминги
- `doc/12_Главный_цикл.md` — главный цикл
- `doc/ADR-023_Служебные_регистры_Z80.md` — служебные регистры
- `doc/ADR-029_API_BASIC_задачи_и_удаление_19_ADR.md` — API/задачи
- `doc/ADR-030_Управление_doc_ветка_specs.md` — управление `doc/`

## Дата

2026-12-30
