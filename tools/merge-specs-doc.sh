#!/usr/bin/env bash
set -euo pipefail

# Мержит doc/ из specs в текущую ветку с приоритетом specs.
# Использование:
#   tools/merge-specs-doc.sh
#
# При конфликте в doc/ берётся версия из specs.

SPECS_BRANCH="specs"
DOC_DIR="doc"

CURRENT_BRANCH="$(git rev-parse --abbrev-ref HEAD)"
if [[ "$CURRENT_BRANCH" == "$SPECS_BRANCH" ]]; then
    echo "Текущая ветка — $SPECS_BRANCH, merge не требуется."
    exit 0
fi

if ! git rev-parse --verify "$SPECS_BRANCH" >/dev/null 2>&1; then
    echo "Ошибка: ветка $SPECS_BRANCH не найдена." >&2
    exit 1
fi

# Проверить, что рабочее дерево чистое
if ! git diff --quiet || ! git diff --cached --quiet; then
    echo "Ошибка: рабочее дерево не чистое. Закоммитьте или спрячьте изменения." >&2
    exit 1
fi

# Merge только doc/ из specs
echo "Merge doc/ из $SPECS_BRANCH в $CURRENT_BRANCH с приоритетом $SPECS_BRANCH..."
git checkout "$SPECS_BRANCH" -- "$DOC_DIR"
git add -A "$DOC_DIR"

if git diff --cached --quiet; then
    echo "Нет изменений."
    exit 0
fi

git commit -m "chore(doc): merge doc/ from $SPECS_BRANCH (specs priority)"
echo "Готово."
