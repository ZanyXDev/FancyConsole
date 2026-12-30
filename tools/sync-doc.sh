#!/usr/bin/env bash
set -euo pipefail

# Синхронизирует doc/ из ветки specs в текущую ветку.
# Использование:
#   tools/sync-doc.sh [--check] [--force]
#
# --check  — только проверить, не менять
# --force  — перезаписать doc/ без вопросов

SPECS_BRANCH="specs"
DOC_DIR="doc"
MODE="sync"

for arg in "$@"; do
    case "$arg" in
        --check) MODE="check" ;;
        --force) MODE="force" ;;
        *) echo "Неизвестный аргумент: $arg" >&2; exit 1 ;;
    esac
done

CURRENT_BRANCH="$(git rev-parse --abbrev-ref HEAD)"

if [[ "$CURRENT_BRANCH" == "$SPECS_BRANCH" ]]; then
    echo "Текущая ветка — $SPECS_BRANCH, синхронизация не требуется."
    exit 0
fi

if ! git rev-parse --verify "$SPECS_BRANCH" >/dev/null 2>&1; then
    echo "Ошибка: ветка $SPECS_BRANCH не найдена." >&2
    exit 1
fi

# Получить doc/ из specs во временный каталог
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

git archive "$SPECS_BRANCH" "$DOC_DIR" | tar -x -C "$TMP"

if [[ "$MODE" == "check" ]]; then
    if diff -rq "$DOC_DIR" "$TMP/$DOC_DIR" >/dev/null 2>&1; then
        echo "OK: doc/ в $CURRENT_BRANCH совпадает с $SPECS_BRANCH."
        exit 0
    else
        echo "РАСХОЖДЕНИЕ: doc/ в $CURRENT_BRANCH не совпадает с $SPECS_BRANCH." >&2
        diff -rq "$DOC_DIR" "$TMP/$DOC_DIR" || true
        exit 2
    fi
fi

if [[ "$MODE" == "force" ]]; then
    rm -rf "$DOC_DIR"
    cp -r "$TMP/$DOC_DIR" "$DOC_DIR"
    git add -A "$DOC_DIR"
    if git diff --cached --quiet; then
        echo "Нет изменений."
    else
        git commit -m "chore(doc): sync doc/ from $SPECS_BRANCH"
        echo "Синхронизировано и закоммичено."
    fi
    exit 0
fi

# Интерактивный режим
if diff -rq "$DOC_DIR" "$TMP/$DOC_DIR" >/dev/null 2>&1; then
    echo "OK: doc/ уже совпадает с $SPECS_BRANCH."
    exit 0
fi

echo "Обнаружены расхождения:"
diff -rq "$DOC_DIR" "$TMP/$DOC_DIR" || true

read -r -p "Перезаписать doc/ из $SPECS_BRANCH? [y/N] " answer
if [[ "$answer" =~ ^[Yy]$ ]]; then
    rm -rf "$DOC_DIR"
    cp -r "$TMP/$DOC_DIR" "$DOC_DIR"
    git add -A "$DOC_DIR"
    git commit -m "chore(doc): sync doc/ from $SPECS_BRANCH"
    echo "Синхронизировано и закоммичено."
else
    echo "Отменено."
fi
