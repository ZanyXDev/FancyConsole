#!/usr/bin/env bash
set -euo pipefail

# Merge doc/ из ветки specs в текущую ветку с приоритетом specs.
# Использование:
#   tools/merge-specs-doc.sh [--dry-run] [--no-commit] [--specs <branch>]
#
# --dry-run    — показать, что будет изменено, не менять
# --no-commit  — не коммитить (оставить изменения в рабочем дереве)
# --specs      — имя ветки-источника (по умолчанию specs)

SPECS_BRANCH="specs"
DOC_DIR="doc"
DRY_RUN=0
NO_COMMIT=0

while [[ $# -gt 0 ]]; do
    case "$1" in
        --dry-run)   DRY_RUN=1; shift ;;
        --no-commit) NO_COMMIT=1; shift ;;
        --specs)     SPECS_BRANCH="$2"; shift 2 ;;
        -h|--help)
            sed -n '2,10p' "$0"
            exit 0
            ;;
        *)
            echo "Неизвестный аргумент: $1" >&2
            exit 1
            ;;
    esac
done

CURRENT_BRANCH="$(git rev-parse --abbrev-ref HEAD)"

# 1. Проверка: не в specs
if [[ "$CURRENT_BRANCH" == "$SPECS_BRANCH" ]]; then
    echo "Текущая ветка — $SPECS_BRANCH. Merge не требуется."
    exit 0
fi

# 2. Проверка: specs существует
if ! git rev-parse --verify "$SPECS_BRANCH" >/dev/null 2>&1; then
    echo "Ошибка: ветка $SPECS_BRANCH не найдена." >&2
    exit 1
fi

# 3. Проверка: рабочее дерево чистое
if ! git diff --quiet || ! git diff --cached --quiet; then
    echo "Ошибка: рабочее дерево не чистое." >&2
    echo "Закоммитьте или спрячьте изменения (git stash) и повторите." >&2
    exit 1
fi

# 4. Проверка: doc/ существует в specs
if ! git cat-file -e "$SPECS_BRANCH:$DOC_DIR" 2>/dev/null; then
    echo "Ошибка: каталог $DOC_DIR не найден в ветке $SPECS_BRANCH." >&2
    exit 1
fi

# 5. Сравнение: есть ли расхождения
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
git archive "$SPECS_BRANCH" "$DOC_DIR" | tar -x -C "$TMP"

if diff -rq "$DOC_DIR" "$TMP/$DOC_DIR" >/dev/null 2>&1; then
    echo "OK: doc/ в $CURRENT_BRANCH уже совпадает с $SPECS_BRANCH."
    exit 0
fi

# 6. Показать расхождения
echo "Расхождения doc/ между $CURRENT_BRANCH и $SPECS_BRANCH:"
diff -rq "$DOC_DIR" "$TMP/$DOC_DIR" || true
echo ""

# 7. Dry-run
if [[ "$DRY_RUN" == "1" ]]; then
    echo "Dry-run: изменения не применены."
    exit 0
fi

# 8. Применить: забрать doc/ из specs
echo "Применение doc/ из $SPECS_BRANCH..."
git checkout "$SPECS_BRANCH" -- "$DOC_DIR"
git add -A "$DOC_DIR"

if git diff --cached --quiet; then
    echo "Нет изменений после применения."
    exit 0
fi

# 9. Коммит
if [[ "$NO_COMMIT" == "1" ]]; then
    echo "Изменения оставлены в рабочем дереве (--no-commit)."
    exit 0
fi

git commit -m "chore(doc): merge doc/ from $SPECS_BRANCH (specs priority)"
echo "Готово: doc/ синхронизирован из $SPECS_BRANCH."
