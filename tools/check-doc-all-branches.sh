#!/usr/bin/env bash
set -euo pipefail

# Проверяет, что doc/ во всех ветках совпадает с specs.

SPECS_BRANCH="specs"

if ! git rev-parse --verify "$SPECS_BRANCH" >/dev/null 2>&1; then
    echo "Ошибка: ветка $SPECS_BRANCH не найдена." >&2
    exit 1
fi

TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
git archive "$SPECS_BRANCH" doc | tar -x -C "$TMP"

FAIL=0
for branch in $(git branch --format='%(refname:short)'); do
    if [[ "$branch" == "$SPECS_BRANCH" ]]; then
        continue
    fi

    BRANCH_TMP="$(mktemp -d)"
    if git archive "$branch" doc 2>/dev/null | tar -x -C "$BRANCH_TMP" 2>/dev/null; then
        if diff -rq "$BRANCH_TMP/doc" "$TMP/doc" >/dev/null 2>&1; then
            echo "OK: $branch"
        else
            echo "РАСХОЖДЕНИЕ: $branch"
            diff -rq "$BRANCH_TMP/doc" "$TMP/doc" || true
            FAIL=1
        fi
    else
        echo "НЕТ doc/: $branch"
        FAIL=1
    fi
    rm -rf "$BRANCH_TMP"
done

exit "$FAIL"
