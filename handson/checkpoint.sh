#!/usr/bin/env bash
# make checkpoint-<task>: start <task> from a working state, with every earlier task solved.
# Copies the files of the earlier tasks (handson/tasks.txt) from the solutions branch; the
# current versions are kept in build/checkpoint-backup/ first.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
TASK="${1:?usage: checkpoint.sh <task id>}"
cd "$ROOT"

grep -q "^$TASK " handson/tasks.txt || { echo "❌ checkpoint-$TASK: unknown task (see handson/tasks.txt)"; exit 1; }
REF=""
for r in solutions origin/solutions; do
    git rev-parse -q --verify "$r^{commit}" >/dev/null && { REF=$r; break; }
done
[ -n "$REF" ] || { echo "❌ checkpoint-$TASK: no solutions branch in this clone (git fetch origin solutions)"; exit 1; }

BACKUP="build/checkpoint-backup/$(date +%Y%m%d-%H%M%S)-before-$TASK"
restored=()
while read -r id file; do
    case "$id" in ''|\#*) continue ;; esac
    [ "$id" = "$TASK" ] && break
    [ "$file" = "-" ] && continue
    mkdir -p "$BACKUP/$(dirname "$file")"
    [ -f "$file" ] && cp "$file" "$BACKUP/$file"
    git show "$REF:$file" >"$file"
    restored+=("$id:$file")
done < handson/tasks.txt

if [ ${#restored[@]} -eq 0 ]; then
    echo "✅ checkpoint-$TASK: $TASK is the first task, nothing to restore"
else
    echo "✅ checkpoint-$TASK: solved ${restored[*]%%:*} (from $REF); your versions are in $BACKUP/"
    printf '   %s\n' "${restored[@]#*:}"
fi
