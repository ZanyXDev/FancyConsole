# ADR-032. Тестирование: QTest и Data-Driven Testing

## Статус
Accepted

## Контекст

Ядро эмулятора (`plugins/core/`) содержит чистую логику на C++17 без Qt:
`CPU`, `MemoryBus`, `IoBus`, `Registers`, `Flags`, `CpuStatus`.
Требуется зафиксировать подход к тестированию:
- инструмент (QTest);
- формат тестов (unit + data-driven);
- структура каталогов (`tests/common/`, `tests/cpu/`, `tests/memory/`);
- mock-объекты (`MockMemory`, `MockIo`);
- правила именования и организации;
- покрытие и критерии готовности.

Рассмотрены варианты:
- QTest (Qt 6.12) — выбран;
- GoogleTest — не выбран (дополнительная зависимость);
- Catch2 — не выбран (дополнительная зависимость);
- самописный harness — не выбран (нет стандартных ассертов).

## Решение

Выбран **QTest** (Qt 6.12, `Qt6::Test`) с **Data-Driven Testing** для табличных проверок.

### Инструмент

| Параметр | Значение |
|---|---|
| Фреймворк | QTest (Qt 6.12) |
| Модуль | `Qt6::Test` |
| Сборка | CMake, `BUILD_TEST=ON` |
| Запуск | `ctest` или напрямую |
| Точка входа | `QTEST_MAIN` в каждом тестовом `.cpp` |
| `Q_OBJECT` | в `.hpp` |
| `private slots:` | тестовые методы |
| Ассерты | `QCOMPARE`, `QVERIFY`, `QVERIFY2`, `QFAIL`, `QSKIP` |

### Data-Driven Testing

Парные слоты:
- `имяТеста_data()` — заполняет таблицу через `QTest::addColumn<T>("name")` + `QTest::newRow("label") << v1 << v2`.
- `имяТеста()` — читает через `QFETCH(T, name)`, выполняет проверки.
- QTest автоматически вызывает `_data()` перед тестом.

### Структура каталогов

```
tests/
├── README.md                      # краткий указатель на doc/27 и ADR-032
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

### Mock-объекты

| Mock | Интерфейс | Назначение |
|---|---|---|
| `MockMemory` | `MemoryBus` | 64 КБ память, счётчики чтений/записей, last-поля |
| `MockIo` | `IoBus` | 64 КБ портов, счётчики in/out, last-поля |

### Правила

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

### CMake

Корневой `CMakeLists.txt`:

```cmake
option(BUILD_TEST "Build tests" OFF)

if(BUILD_TEST)
    enable_testing()
    add_subdirectory(tests)
endif()
```

`tests/CMakeLists.txt`:

```cmake
find_package(Qt6 REQUIRED COMPONENTS Test)
set(CMAKE_AUTOMOC ON)

add_library(test_common STATIC
    common/mock_memory.cpp
    common/mock_io.cpp
)
target_include_directories(test_common PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/common
)
target_link_libraries(test_common PUBLIC console_core)

add_subdirectory(cpu)
add_subdirectory(memory)
```

`tests/cpu/CMakeLists.txt`:

```cmake
add_executable(test_cpu
    test_cpu.cpp
)
target_link_libraries(test_cpu PRIVATE
    test_common
    Qt6::Test
)
target_include_directories(test_cpu PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/tests/common
)

add_test(NAME test_cpu COMMAND test_cpu)
```

`tests/memory/CMakeLists.txt`:

```cmake
add_executable(test_memory
    test_memory.cpp
)
target_link_libraries(test_memory PRIVATE
    test_common
    Qt6::Test
)
target_include_directories(test_memory PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/tests/common
)

add_test(NAME test_memory COMMAND test_memory)
```

### Покрытие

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

### Критерии готовности

- Все тесты этапа проходят.
- ASan/UBSan чисто.
- Покрытие нового кода ≥ 70%.
- Детерминированный прогон — одинаковый хеш.
- Golden-эталоны не затронуты (или обновлены осознанно).

## Последствия

### Положительные

- Единый инструмент (QTest) — без дополнительных зависимостей.
- Data-Driven — компактные таблицы для граничных значений.
- Mock-объекты — изоляция CPU от реальной памяти/IO.
- `tests/common/` — переиспользование mock.
- `doc/27_Тестирование.md` — спецификация тестов в стиле `doc/`.
- `ADR-032` — общая часть, ссылка из `tests/README.md`.

### Отрицательные

- QTest — зависимость от Qt (уже есть в проекте).
- `QTEST_MAIN` в каждом `.cpp` — отдельный `main()`.
- `tests/README.md` — краткий, детали в `doc/`.

### Нейтральные

- `tests/main.cpp` не нужен (QTEST_MAIN в каждом `.cpp`).
- `tests/README.md` — код, не `doc/`; живёт в `main`.

## Риски

| Риск | Митигация |
|---|---|
| Тесты не собираются при `BUILD_TEST=OFF` | CI включает `BUILD_TEST=ON` |
| `QTEST_MAIN` дублирует `main()` | Один `QTEST_MAIN` на тестовый класс |
| Mock не покрывает реальную память | Интеграционные тесты — позже |
| Покрытие < 70% | Расширять по мере реализации CPU |

## Ссылки

- `27_Тестирование.md` — спецификация тестов
- `09_План_реализации.md` — этапы
- `10_Git_ветки_и_задачи.md` — задачи
- `06_CPU_порты.md` — регистры, порты, карта
- `06_CPU_команды.md` — инструкции
- `07_Тайминги.md` — тайминги
- `12_Главный_цикл.md` — главный цикл
- `ADR-023_Служебные_регистры_Z80.md` — служебные регистры
- `ADR-029_API_BASIC_задачи_и_удаление_19_ADR.md` — API/задачи
- `ADR-030_Управление_doc_ветка_specs.md` — управление `doc/`

## Дата
2026-12-30

## Автор
Консольная спецификация v1.0
