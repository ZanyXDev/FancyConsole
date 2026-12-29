# ADR-028. Фактическая структура проекта и Core как QML-плагин

## Статус
Accepted

## Контекст
ADR-001/002 требовали отдельный Core на чистом C++17 без Qt и каталоги `core/`, `frontend/`, `platform/linux/`, `platform/android/`, `qml/`, `tests/`, `docs/`.
Фактическая ветка `e0-repo-structure` устроена иначе:
- `app/` — QML-приложение (`main.cpp`, `qml/`, `android/`), цель `FancyConsole`;
- `plugins/core/` — QML-плагин `CoreModule` (`appcontroller.*`), линкующий `Qt6::Gui`, `Qt6::Network`, `Qt6::Concurrent`;
- `plugins/androidutils/` — QML-плагин `AndroidUtilsModule` (`androidutils.*`);
- `assets/`, `tools/`, `doc/`;
- отдельного Qt-free `core/` нет; `BUILD_TEST OFF`, каталога `tests/` нет;
- `app/CMakeLists.txt` использует `qt_standard_project_setup(REQUIRES 6.10)`.

Это расхождение делало план E0 и ADR-001/002 нереализуемыми буквально.

## Рассмотренные варианты

### Вариант A. Привести репозиторий к старой структуре ADR-001/002
- Создать `core/`, `frontend/`, `platform/*`, `qml/`, `tests/`.
- Плюсы: строгое разделение Core/GUI, headless-тесты без Qt.
- Минусы: переписывание уже существующего каркаса, дублирование плагинов, большой объём миграции до первого рабочего кадра.

### Вариант B. Зафиксировать фактическую структуру и скорректировать ADR-001/002 (выбран)
- Каноническая структура: `app/`, `plugins/`, `assets/`, `tools/`, `doc/`, при необходимости позже `tests/`.
- `CoreModule` — QML-плагин; ему разрешено линковать Qt (регистрация типов, Gui/Network/Concurrent). Чистая логика внутри плагина по возможности отделена от Qt-обвязки.
- Плюсы: соответствует коду, минимум переделок, Qt-интеграция естественна.
- Минусы: headless-тесты потребуют либо линковки Qt в тестах, либо выделения отдельных plain-C++ файлов внутри `plugins/core`.

## Решение
Выбран **вариант B**.

1. Структура репозитория:
```
app/                 main.cpp, qml/, android/, CMakeLists.txt
plugins/core/        CoreModule (QML_ELEMENT/QML_SINGLETON + appcontroller)
plugins/androidutils/ AndroidUtilsModule
assets/              шрифты, изображения
tools/               dev-инструменты (pack_cartridge, ci/set_tag.sh)
doc/                 спецификация и ADR
tests/               появляется при включении BUILD_TEST (каталог создаётся в E0)
```
2. Три QML-модуля (как в фактическом CMake):
   - `app` — URI `io.github.zanyxdev.funcyconsole`, target `FancyConsole`, `app/main.cpp` + `app/qml/*.qml`;
   - `CoreModule` — URI `io.github.zanyxdev.funcyconsole.core`, `plugins/core/core.{h,cpp}` / `appcontroller.*`;
   - `AndroidUtilsModule` — URI `io.github.zanyxdev.funcyconsole.androidutils`, `plugins/androidutils/androidutils.{h,cpp}`.
3. ADR-001 обновляется: Qt 6.12.0 остаётся целевой версией (фактический `REQUIRES 6.10` — технический долг, который нужно поднять до 6.12 при следующей правке CMake); frontend/QML — в `app/`; Core — QML-плагин `CoreModule`, линкующий Qt при необходимости. `QSGTexture`, `QAudioSink`/AAudio остаются в frontend/адаптерах.
4. ADR-002 обновляется: отдельный Qt-free `core/` не создаётся; чистая логика (CPU, память, видео, блиттер, аудиоядро, ввод, время, картридж, save, MEMR) размещается в `plugins/core/` отдельными файлами/классами, не зависящими от Qt, где это практически возможно; Qt-обвязка (`appcontroller`, QML-регистрация) — в том же плагине. Платформенное — в `plugins/androidutils/` и Qt-адаптерах. Headless-тесты могут линковать Qt-модули или собирать plain-C++ подмножество; цель — детерминизм и тестируемость, а не запрет Qt во всём плагине.
5. `tests/` и `BUILD_TEST ON` — цель этапа 0 (см. ADR-027); до появления тестов CI не запускает фиктивный `ctest`.
6. Пакет и URI — см. ADR-027 (`io.github.zanyxdev.funcyconsole`).

## Последствия
- **Положительные:** документация соответствует фактическому каркасу; не нужно переписывать структуру до E0; QML-плагины регистрируются штатно.
- **Отрицательные:** Core не является отдельной Qt-free библиотекой; для строгих headless-тестов нужно поддерживать дисциплину зависимостей внутри `plugins/core`.

## Изменения в документах (в соответствии с ADR-028)
- `ADR-001.Qt_6.12_QML_frontend.md` — ADR-001 и ADR-002.
- `01_Архитектура.md` — 1.6, 1.9.
- `05_Среда_отладки_и_исполнения.md` — 5.1, 5.2, 5.12.
- `09_План_реализации.md` — этап 0.
- `16_Список_файлов.md` — 16.3–16.7.
- `AGENTS.md` — структура, сборка, тесты.

## Ссылки
- `ADR-001.Qt_6.12_QML_frontend.md`
- `05_Среда_отладки_и_исполнения.md`
- `09_План_реализации.md`

## Дата
2026-12-29

## Автор
Консольная спецификация v1.0
