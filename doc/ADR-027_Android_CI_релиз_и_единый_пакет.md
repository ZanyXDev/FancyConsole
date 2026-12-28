# ADR-027. Android, CI, релиз и единый пакет `io.github.zanyxdev.funcyconsole`

## Статус
Accepted

## Контекст
В ветках `e0-repo-structure`/`e1-cpu-core` и конфигурации репозитория обнаружены расхождения:
- `AndroidManifest.xml`: `package="io.github.zanyxdev.fancyconsole"`, activity `io.github.zanyxdev.mathpvp.MainActivity`, provider `io.github.zanyxdev.mathpvp.qtprovider`, а `MainActivity.kt` лежит в `io/github/zanyxdev/fancyconsole`;
- `AGENTS.md` указывает пакет `io.github.zanyxdev.unriddle` и URI `...funcyconsole`;
- CMake задаёт minSdk 26 / targetSdk 35, а ADR-011/план — minSdk 28 / targetSdk 34;
- `ci-linux.yml` запускает `ctest`, хотя `BUILD_TEST OFF` и каталога `tests/` нет;
- `release.yml` пакует `build/console`, тогда как фактический target — `FancyConsole`, путь `build/app/FancyConsole`;
- `ci-android.yml` не задаёт Android SDK/NDK;
- `labels.yml` содержит дубли меток и неверные `stage:N`;
- `opencode.json` невалиден (лишняя запятая, `JSONDecodeError` line 33).

## Рассмотренные варианты

### Вариант A. Канонический пакет и приведение Android/CI/релиза к реальности (выбран)
- Пакет/applicationId/namespace/URI: `io.github.zanyxdev.funcyconsole`.
- minSdk 28, targetSdk/compileSdk 34.
- Исправить манифест/активити/provider/CMake/AGENTS/README/CI/labels/opencode.json.
- Плюсы: единое имя пакета, Android-сборка воспроизводима, CI не врёт о тестах, конфиги валидны.
- Минусы: требуется переименовать пакеты Kotlin/манифеста; CI Android требует установленного SDK/NDK.

### Вариант B. Заморозить Android/CI до этапа E0/E1
- Плюсы: не трогать инфраструктуру сейчас.
- Минусы: остаются нерабочий манифест, невалидный `opencode.json`, ложный `ctest` и неверный путь релиза; ADR-011 нарушен.

## Решение
Выбран **вариант A**.

### 1. Канонические имена
| Сущность | Значение |
|---|---|
| Пакет/applicationId/namespace | `io.github.zanyxdev.funcyconsole` |
| Activity | `io.github.zanyxdev.funcyconsole.MainActivity` |
| Provider authority | `io.github.zanyxdev.funcyconsole.qtprovider` |
| QML URI приложения | `io.github.zanyxdev.funcyconsole` |
| QML URI CoreModule | `io.github.zanyxdev.funcyconsole.core` |
| QML URI AndroidUtilsModule | `io.github.zanyxdev.funcyconsole.androidutils` |
| `version.txt` | текущее значение репозитория (fallback версии; в `specs` не меняется) |

- В манифесте: `package`/`namespace`/`applicationId` — канонический пакет; `android:name` activity — `.MainActivity` (или полное имя), provider — `.qtprovider` с authority `${applicationId}.qtprovider`; Kotlin-файл `MainActivity.kt` лежит в `app/android/src/main/java/io/github/zanyxdev/funcyconsole/MainActivity.kt`.
- Android-сплэш: `QNativeInterface::QAndroidApplication::hideSplashScreen()` после готовности первого кадра; JNI-вызов `MainActivity.setQtRendered` не используется.

### 2. SDK и разрешения
- `QT_ANDROID_MIN_SDK_VERSION 28`, `QT_ANDROID_TARGET_SDK_VERSION 34`, `ANDROID_PLATFORM=android-28`.
- Разрешения: только `android.permission.VIBRATE` (для вибро). Доступ к файлам — через SAF/app-specific dirs, `READ_EXTERNAL_STORAGE` не запрашивается (minSdk 28); `POST_NOTIFICATIONS` не требуется, пока нет уведомлений.
- В манифесте явный `<uses-permission android:name="android.permission.VIBRATE"/>`; лишние `qt_add_android_permission` (`POST_NOTIFICATIONS`, `READ_EXTERNAL_STORAGE`) удалить.
- ABI: `arm64-v8a` основной, `armeabi-v7a` опционально.

### 3. CI
- `ci-linux.yml`:
  - configure Ninja + Qt 6.12.0, `-DBUILD_TEST=ON` при наличии каталога `tests/`; сборка `cmake --build build`.
  - `ctest --test-dir build --output-on-failure` запускается только если цель/бинарник тестов реально существует; до появления `tests/` шаг `ctest` не должен создавать ложное ощущение тестов (job падает/помечается, что тесты не собраны, либо шаг удалён до E0-тестов).
  - Sanitizers: ASan/UBSan в отдельной debug-конфигурации; `clang-format`/`clang-tidy` — обязательные проверки после появления исходников.
- `ci-android.yml`:
  - устанавливает Android SDK/NDK (cmdline-tools, platform 34, build-tools, NDK) и задаёт `ANDROID_SDK_ROOT`/`ANDROID_NDK_ROOT`;
  - configure с `-DQT_ANDROID_ABIS=arm64-v8a -DANDROID_PLATFORM=android-28` и Qt Android kit;
  - сборка APK (`assembleDebug`/`androiddeployqt`), артефакт APK.
- `labels.yml` (в `.github/`, не в `workflows/`): дедуплицировать метки, `stage:0`…`stage:10` соответствуют этапам `09_План_реализации.md`/`10_Git_ветки_и_задачи.md`.
- `opencode.json`: исправить лишнюю запятую, проверить `jq . opencode.json`.

### 4. Релиз
- Версия — из `version.txt`/git-тега (`git describe --tags --abbrev=0`), тег только через `tools/ci/set_tag.sh <версия>` (подписанный аннотированный тег, `git push --tags`).
- `release.yml`: собирает Linux Release с target `FancyConsole` и публикует `build/app/FancyConsole` (не `build/console`); для Android — APK, если настроен Android SDK/NDK; создаёт GitHub Release с артефактами и changelog для тега `v*`. Ручное создание unsigned-тегов не допускается.
- `release` workflow не подменяет `set_tag.sh` и не пушит теги сам.

### 5. AGENTS.md и документация
- Пакет везде `io.github.zanyxdev.funcyconsole`.
- Убрать устаревшие утверждения: «MainActivity отсутствует», «версия 0.0.10», «ветки `вум`/`dev`», «`doc/` в `.gitignore`», «`tests/` есть»; актуальные ветки/факты — по текущему репозиторию; `doc/` — каталог заметок, отчёты — в `docs/` (если создаётся).
- `16_Список_файлов.md`: перечислить 4 workflow + labels.yml, реальные пути/пакеты.

## Последствия
- **Положительные:** единый пакет, валидный JSON, честный CI, корректный путь релизного бинарника, Android manifest соответствует коду.
- **Отрицательные:** нужно переименовать Kotlin-пакет и обновить манифест/CMake; Android CI требует полного SDK/NDK и может быть тяжёлым.

## Изменения в документах (в соответствии с ADR-027)
- `AGENTS.md`, `README.md`, `opencode.json`, `.github/workflows/ci-linux.yml`, `.github/workflows/ci-android.yml`, `.github/workflows/release.yml`, `.github/labels.yml`, `.github/workflows/labels.yml` (удалить/перенести).
- `05_Среда_отладки_и_исполнения.md` — 5.12.
- `09_План_реализации.md` — этап 0, 10.
- `10_Git_ветки_и_задачи.md` — 10.4, 10.5, 10.8.
- `16_Список_файлов.md` — 16.4, 16.7.
- `18_Трассируемость.md` — Android/CI задачи.

## Ссылки
- `05_Среда_отладки_и_исполнения.md`
- `09_План_реализации.md`
- `10_Git_ветки_и_задачи.md`
- `16_Список_файлов.md`

## Дата
2026-12-29

## Автор
Консольная спецификация v1.0
