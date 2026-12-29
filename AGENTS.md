# AGENTS.md

Qt 6.12 / C++17 / QML приложение — игра «Эмулятор не существующей консоли» (FuncyConsole).
Основная цель сборки — Android (minSdk 28, targetSdk 34), Desktop нужен для отладки.
Единый пакет/namespace/applicationId и QML URI приложения — **`io.github.zanyxdev.funcyconsole`** (ADR-027).
Модули: `io.github.zanyxdev.funcyconsole.core` и `io.github.zanyxdev.funcyconsole.androidutils`.

## Структура

Каноническая структура (ADR-028):

```
app/                 main.cpp, qml/, android/, CMakeLists.txt; цель FancyConsole
plugins/core/        CoreModule — QML-плагин (appcontroller.*, чистая логика CPU/память/видео/...)
plugins/androidutils/ AndroidUtilsModule — платформенные адаптеры Android
assets/              шрифты, изображения
tools/               dev-инструменты (pack_cartridge, ci/set_tag.sh)
doc/                 спецификация, ADR, отчёты
tests/               появляется при включении BUILD_TEST (этап E0)
```

- Три QML-модуля, все через `qt_add_qml_module` (типы и moc регистрируются автоматически, руками ничего не генерировать):
  | Модуль | URI | Исходники |
  |---|---|---|
  | app | `io.github.zanyxdev.funcyconsole` | `app/main.cpp`, `app/qml/*.qml` |
  | CoreModule | `io.github.zanyxdev.funcyconsole.core` | `plugins/core/*` |
  | AndroidUtilsModule | `io.github.zanyxdev.funcyconsole.androidutils` | `plugins/androidutils/*` |
- Точка входа — `app/main.cpp`, `engine.loadFromModule("io.github.zanyxdev.funcyconsole", "Main")`. Имя пакета продублировано в CMake и `app/main.cpp` — менять синхронно.
- Плагины экспортируются в QML через `QML_ELEMENT` + `QML_SINGLETON` в заголовке — оттуда доступны напрямую как `Core` и `AndroidUtils`. `CoreModule` является QML-плагином и может линковать Qt (`Qt6::Gui`, `Qt6::Network`, `Qt6::Concurrent`); чистую игровую логику внутри `plugins/core/` отделять от Qt-обвязки по возможности (ADR-028).
- **Новый QML-файл обязан быть вписан в `QML_FILES` в `app/CMakeLists.txt`**, иначе он не попадёт ни в qmldir, ни в ресурсы и не найдётся в рантайме. Сейчас используется переменная `QML_FILES`; при добавлении файла придерживайтесь того же стиля.
- QML-синглтоны `MColors.qml` / `MFonts.qml` требуют **и** `pragma Singleton` в файле, **и** `QT_QML_SINGLETON_TYPE TRUE` в CMake (`app/CMakeLists.txt`). Ошибка в них ловится через `objectCreationFailed` (`app/main.cpp`).
- Ассеты регистрируются отдельным `qt_add_resources(... PREFIX "/assets" BASE ../assets)` (`app/CMakeLists.txt`), а не через `RESOURCES` у `qt_add_qml_module`. В QML пути абсолютные: `qrc:/assets/fonts/...`, `qrc:/assets/images/...` (см. `MFonts.qml`). Из пяти шрифтов реально используются `nokia-sans-condensed-regular.ttf` и `681-font.otf`.

## Сборка и запуск

Окружение: Qt **6.12.0** в `/opt/qt/v6.12.0` (киты `gcc_64`), генератор Ninja. `CMakePresets.json` нет — конфигурировать руками или через Qt Creator.

```sh
cmake -G Ninja -B build/Desktop_Debug -DCMAKE_BUILD_TYPE=Debug -DCMAKE_PREFIX_PATH=/opt/qt/v6.12.0/gcc_64
cmake --build build/Desktop_Debug
```

- Цель приложения — `FancyConsole`, бинарник — `build/<config>/app/FancyConsole` (для отладочного каталога: `build/Desktop_Debug/app/FancyConsole`).
- Имя каталога сборки произвольное (`build/Desktop_Debug`, `build/Desktop_Release`, ...). `.clangd` читает `build/compile_commands.json` — это симлинк на БД **последней** сконфигурированной конфигурации; его пересоздаёт корневой `CMakeLists.txt` (`CMAKE_EXPORT_COMPILE_COMMANDS ON`). После переключения Debug↔Release clangd может потребовать перезапуска LSP.
- `QML_DEV_IMPORT_PATH` (путь к модулям в build-каталоге, без него QML не резолвится) задан в `app/CMakeLists.txt` через `$<CONFIG:Debug>` — точное сравнение строки. `CMAKE_BUILD_TYPE=debug` в нижнем регистре его не включит.
- `app/CMakeLists.txt` использует `qt_standard_project_setup(REQUIRES 6.10)`; целевая версия — Qt 6.12.0, поднятие `REQUIRES` до 6.12 входит в технический долг (ADR-028).
- `tbuild.sh` — Release-сборка с установкой в `deploy/`. Он удаляет `build/*` и не задаёт `CMAKE_PREFIX_PATH`, поэтому Qt должен быть в `PATH`; для отладки им не пользоваться.

## Проверка изменений

Тестов в репозитории сейчас нет: в корневом `CMakeLists.txt` стоит `BUILD_TEST OFF`, `add_subdirectory(tests)` закомментирован и каталога `tests/` нет. `ctest` ничего не запустит; CI Linux запускает `ctest` только при наличии `tests/` (до этапа E0 шаг помечается предупреждением). Верифицировать так:

```sh
/opt/qt/v6.12.0/gcc_64/bin/qmllint -I build/Desktop_Debug/qt/qml app/qml/*.qml
QT_QPA_PLATFORM=offscreen ./build/Desktop_Debug/app/FancyConsole   # headless-прогон, ловит ошибки QML
```

- `qmllint` даже с `-I` продолжает ругаться на `MColors`/`MFonts` («Member … not found», «Type … not declared as singleton in qmldir»): он линтит исходники, а не сгенерированный qmldir. Это известный шум — не «исправлять».
- Headless-прогон печатает `ReferenceError`, `objectCreationFailed` и `Unable to assign [undefined] to …` — читать обязательно. Любое `Unable to assign` считать дефектом.

## Линт и форматирование

- **Не запускать `qmlformat -i` по репозиторию.** Он молча удаляет `#pragma ComponentBehavior: Bound` из `Main.qml` и даёт массовые посторонние диффы (выравнивание, пустые строки, `signal x()` → `signal x`). Формат писать руками по `.qmlformat.ini`: 4 пробела, без сортировки импортов, `NormalizeOrder=false`. Файла `qmllint.ini` в репозитории нет.
- `.qmlls.ini` генерируются Qt Creator (`QT_QML_GENERATE_QMLLS_INI ON`), содержат абсолютные пути машины и заигнорены — не редактировать и не коммитить.

## i18n

`qt_add_translations` подключён (`app/CMakeLists.txt`). Не считать i18n готовым.

## Android

- Канонический пакет — `io.github.zanyxdev.funcyconsole`; activity — `io.github.zanyxdev.funcyconsole.MainActivity`, provider authority — `io.github.zanyxdev.funcyconsole.qtprovider` (ADR-027). `MainActivity.kt` лежит в `app/android/src/main/java/io/github/zanyxdev/funcyconsole/MainActivity.kt`.
- Манифест `app/android/AndroidManifest.xml` — шаблон Qt: плейсхолдеры `-- %%INSERT_*%% --` подставляет androiddeployqt, руками не заменять. `versionCode` = `major*10000 + minor*100 + patch`.
- Разрешения: только `android.permission.VIBRATE` (normal permission) для вибро. Доступ к файлам — SAF/app-specific dirs; `POST_NOTIFICATIONS`/`READ_EXTERNAL_STORAGE` не запрашивать (minSdk 28).
- SDK: `QT_ANDROID_MIN_SDK_VERSION 28`, `QT_ANDROID_TARGET_SDK_VERSION 34`, `ANDROID_PLATFORM=android-28`; ABI — `arm64-v8a` (основной), `armeabi-v7a` опционально.
- Сплэш: `QNativeInterface::QAndroidApplication::hideSplashScreen()` после готовности первого кадра; JNI-вызов `MainActivity.setQtRendered` не используется.
- Имя приложения в `app/android/res/values/strings.xml` до сих пор шаблонное (`My New Android App`), есть `values-en` / `values-ru`.
- `.gradle` подключает `androidx.core:core`; `resConfigs = "en", "ru"`.

## CI, версия и релиз

- Workflows (`.github/workflows/`): `ci-linux.yml`, `ci-android.yml`, `release.yml`. CI Linux и Android не создают ложных тестов: `ctest` выполняется только при наличии `tests/`; Android устанавливает SDK 34/NDK r26b и собирает `arm64-v8a` с `android-28`/target 34.
- Метки — `.github/labels.yml`; workflow синхронизации меток удалён по ADR-027.
- Версия (`CMakeLists.txt`): последний git-тег (`git describe --tags --abbrev=0`, ведущий `v` отбрасывается), иначе fallback на `version.txt`. **Тегов в репозитории сейчас нет**, поэтому используется `version.txt` (в текущей структуре — `0.0.1`), `git describe` при конфигурации падает (это ожидаемо, ERROR_QUIET).
- Релиз — **только** `tools/ci/set_tag.sh <версия>`: пишет `version.txt`, коммитит, создаёт **подписанный** аннотированный тег (`git tag -s -a`) и пушит теги (`git push --tags`; сам коммит в ветку не пушится). Агенту запускать нельзя. В обычных задачах версию не трогать.
- `release.yml` собирает `FancyConsole` и публикует `build/app/FancyConsole` (не `build/console`), а также Android APK при настроенном SDK/NDK; создаёт GitHub Release для тегов `v*`.

## Git

- Ветки: `main` — релизная линия, `specs` — ветка спецификации (текущая), `feature/eN-*` — ветки реализации (фактические: `e0-repo-structure`, `e1-cpu-core`); PR — в `main`.
- Не коммитить: `build/`, `*.qmlls.ini`, `compile_commands.json`, `.qtcreator/` (включая `*.user`), `*_qmlcache.qrc`, `*.qm`, `deploy/`. В ветке `specs` каталог `doc/` отслеживается (это спецификация и ADR), а не игнорируется.

## IDE и документация

- `opencode.json` настроен и валиден (JSON): `clangd` для `.cpp/.h`, `qmlls` для `.qml`. `.clangd` указывает на `build/compile_commands.json` (см. «Сборка и запуск»), поэтому имя каталога сборки не важно.
- Спецификация и отчёты — в `doc/` (включая `doc/problems.md`). В `.opencode/skills/` лежат локальные промпты `research`/`review` — это не скиллы OpenCode (нет frontmatter), а текстовые заготовки.

## MCP

`opencode.json` подключает MCP-сервер **`context7`** — актуальная документация библиотек, включая Qt 6/QML. Из агента он доступен через Code Mode: `tools.context7["query-docs"]({ libraryId, query, language })`, а для подбора id — `tools.context7["resolve-library-id"]({ libraryName, query })`. Проверенные id:

- `/websites/doc_qt_io_qt-6_8` — Qt 6.8: QDoc-мануалы, API-референс, примеры (~123k сниппетов);
- `/qt/qtdeclarative` — QML / Qt Quick / Controls / Layouts (из исходников qtdeclarative).

Также подключены:

- **`qtcreator`** — локальный MCP Qt Creator из `/opt/qt-creator`, Streamable HTTP на `http://127.0.0.1:3001/` (`"oauth": false`). Инструменты IDE: `list_projects` / `get_current_project`, `build` / `get_build_status` / `list_issues`, `run_project`, `debug` + `debugger_*` / `get_call_stack` / `get_variable`, `run_tests` / `get_test_details`, файлы (`open_file`, `list_open_files`, `search_in_files`, `replace_in_file`), сессии (`get_current_session`, `load_session`), `find_actions` / `call_action`, `quit`. Доступны как `tools.qtcreator.*`.
  Сервер существует **только внутри запущенного Qt Creator**: расширение `mcpserver` выключено по умолчанию и включено в `~/.config/QtProject/QtCreator.ini` строкой `[Plugins] ForceEnabled=..., mcpserver`, фиксированный порт — `[McpServer] Port=3001` там же (0 = автоподбор, тогда URL в `opencode.json` не совпадёт). Две копии Qt Creator одновременно порт не поделят — второму MCP-сервер не поднимется. Если Qt Creator закрыт, соединение отваливается, но `opencode mcp list` всё равно показывает сервер.
- **`qt-docs`** — официальный док-сервер Qt (`https://qt-docs-mcp.qt.io/mcp`): `tools["qt-docs"].qt_documentation_search` / `qt_documentation_read` (фильтры `version`, `module`, `product`, `intent`).

context7 и qt-docs — только документация: линт/сборку/рендер они не делают (для этого `qmllint`, `qmlformat`, `cmake --build` либо `qtcreator`-инструменты, см. выше). Проверка подключения: `opencode mcp list` → `✓ context7 connected`, `✓ qtcreator connected`, `✓ qt-docs connected`.
