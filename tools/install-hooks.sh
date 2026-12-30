#!/usr/bin/env bash
set -euo pipefail

# Устанавливает git hooks из tools/hooks/ в .git/hooks/.
# Использование:
#   tools/install-hooks.sh
# Синтаксис
#   bash -n tools/install-hooks.sh && echo "Синтаксис OK"

CUR_GIT_ROOT="$(git rev-parse --show-toplevel)"

if [[ -z "$CUR_GIT_ROOT" ]]; then
    echo "Ошибка: не удалось определить корень репозитория." >&2
    exit 1
fi

HOOKS_SRC="$CUR_GIT_ROOT/tools/hooks"
HOOKS_DST="$CUR_GIT_ROOT/.git/hooks"

if [[ ! -d "$HOOKS_SRC" ]]; then
    echo "Ошибка: каталог $HOOKS_SRC не найден." >&2
    exit 1
fi

if [[ ! -d "$HOOKS_DST" ]]; then
    echo "Ошибка: каталог $HOOKS_DST не найден." >&2
    exit 1
fi

for hook in "$HOOKS_SRC"/*; do
    if [[ -f "$hook" ]]; then
        name="$(basename "$hook")"
        cp "$hook" "$HOOKS_DST/$name"
        chmod +x "$HOOKS_DST/$name"
        echo "Установлен hook: $name"
    fi
done

echo "Готово."
