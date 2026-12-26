#!/usr/bin/env bash
set -euo pipefail

cd ../

mkdir -p .github/ISSUE_TEMPLATE
mkdir -p .github/workflows

cat > .github/ISSUE_TEMPLATE/epic.md << 'EOF'
---
name: Эпик этапа
about: Крупная задача этапа
title: "[E1] "
labels: epic, stage:1
milestone: v0.2.0
---

## Цель

## Задачи
- [ ] #

## DoD

## Ветка
`feature/e1-...`
EOF

cat > .github/ISSUE_TEMPLATE/task.md << 'EOF'
---
name: Задача
about: Задача реализации
title: ""
labels: task, stage:1, P0
milestone: v0.2.0
---

## Описание

## Требования

## Тесты
- [ ] 

## DoD
- [ ] Код
- [ ] Тесты проходят
- [ ] ASan/UBSan чисто
- [ ] Покрытие ≥ 70%

## Ветка
EOF

cat > .github/ISSUE_TEMPLATE/bug.md << 'EOF'
---
name: Баг
about: Ошибка
title: ""
labels: bug, P0
---

## Воспроизведение

## Ожидание

## Причина

## Исправление

## Тесты
- [ ] 

## Ветка
`fix/...`
EOF

cat > .github/ISSUE_TEMPLATE/test.md << 'EOF'
---
name: Тест
about: Тест-кейс
title: ""
labels: test, golden, P0
---

## Что тестируем

## Сценарий

## Критерии

## Ветка
`test/...`
EOF

cat > .github/ISSUE_TEMPLATE/spike.md << 'EOF'
---
name: Spike
about: Исследование
title: ""
labels: spike
---

## Вопрос

## План

## Результат

## Ветка
`spike/...`
EOF

cat > .github/ISSUE_TEMPLATE/adr.md << 'EOF'
---
name: ADR
about: Architecture Decision Record
title: "ADR-XXX: "
labels: adr
---

## Контекст

## Решение

## Последствия

## Статус
Proposed
EOF

cat > .github/PULL_REQUEST_TEMPLATE.md << 'EOF'
## Что

## Зачем

Closes #

## Как

## Тесты
- [ ] Unit
- [ ] Integration
- [ ] Golden
- [ ] ASan/UBSan
- [ ] Детерминированный прогон

## Риски

## Чек-лист
- [ ] DoD этапа
- [ ] Документация обновлена
- [ ] CI зелёный
EOF

cat > .github/workflows/ci-linux.yml << 'EOF'
name: CI Linux

on:
  push:
    branches: [main]
  pull_request:
    branches: [main]

jobs:
  build-debug:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4
      - name: Install Qt
        uses: jurplel/install-qt-action@v4
        with:
          version: '6.12.0'
      - name: Configure
        run: cmake -B build -DCMAKE_BUILD_TYPE=Debug
      - name: Build
        run: cmake --build build -j
      - name: Test
        run: ctest --test-dir build --output-on-failure

  build-release:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4
      - name: Install Qt
        uses: jurplel/install-qt-action@v4
        with:
          version: '6.12.0'
      - name: Configure
        run: cmake -B build -DCMAKE_BUILD_TYPE=Release
      - name: Build
        run: cmake --build build -j
      - name: Test
        run: ctest --test-dir build --output-on-failure

  asan-ubsan:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4
      - name: Install Qt
        uses: jurplel/install-qt-action@v4
        with:
          version: '6.12.0'
      - name: Configure
        run: cmake -B build -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer"
      - name: Build
        run: cmake --build build -j
      - name: Test
        run: ctest --test-dir build --output-on-failure
EOF

cat > .github/workflows/ci-android.yml << 'EOF'
name: CI Android

on:
  push:
    branches: [main]
  pull_request:
    branches: [main]

jobs:
  build-android:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4
      - name: Setup Android NDK
        uses: nttld/setup-ndk@v1
        with:
          ndk-version: r26b
      - name: Install Qt
        uses: jurplel/install-qt-action@v4
        with:
          version: '6.12.0'
          target: 'android'
      - name: Configure
        run: cmake -B build-android -DQT_ANDROID_ABIS=arm64-v8a -DANDROID_PLATFORM=android-28
      - name: Build
        run: cmake --build build-android -j
EOF

cat > .github/workflows/release.yml << 'EOF'
name: Release

on:
  push:
    tags:
      - 'v*'

jobs:
  release:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4
      - name: Install Qt
        uses: jurplel/install-qt-action@v4
        with:
          version: '6.12.0'
      - name: Build Linux
        run: |
          cmake -B build -DCMAKE_BUILD_TYPE=Release
          cmake --build build -j
      - name: Package Linux
        run: tar -czf console-emulator-linux.tar.gz -C build console
      - name: Upload
        uses: actions/upload-artifact@v4
        with:
          name: release-artifacts
          path: console-emulator-linux.tar.gz
EOF
echo "github готов"
