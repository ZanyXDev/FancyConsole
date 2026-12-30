#!/usr/bin/env bash
# Post-checkout hook: синхронизирует doc/ из specs при переключении на ветку eN-* или main.

set -euo pipefail

PREV_HEAD="$1"
NEW_HEAD="$2"
BRANCH_FLAG="$3"  # 1 = branch checkout, 0 = file checkout

if [[ "$BRANCH_FLAG" != "1" ]]; then
    exit 0
fi

CURRENT_BRANCH="$(git rev-parse --abbrev-ref HEAD)"

# Пропустить specs
if [[ "$CURRENT_BRANCH" == "specs" ]]; then
    exit 0
fi

# Проверить, что specs существует
if ! git rev-parse --verify specs >/dev/null 2>&1; then
    exit 0
fi

# Проверить, что doc/ в specs отличается
if diff -rq doc <(git show specs:doc 2>/dev/null) >/dev/null 2>&1; then
    exit 0
fi

echo "Обнаружено расхождение doc/ с веткой specs."
echo "Запустите: tools/sync-doc.sh"
