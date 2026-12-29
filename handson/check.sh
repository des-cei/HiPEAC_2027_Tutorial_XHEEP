#!/usr/bin/env bash
# make check-<task>: is the task done? Prints ✅, or ❌ with what to look at.
# Full output in build/logs/check-<task>.log.
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
TASK="${1:?usage: check.sh <task id>}"
LOG="$ROOT/build/logs/check-$TASK.log"
mkdir -p "$(dirname "$LOG")"
cd "$ROOT"

# shellcheck source=/dev/null
source scripts/match_env.sh >/dev/null 2>&1 || { echo "❌ check-$TASK: MATCH environment not found (scripts/match_env.sh)"; exit 1; }

fail_python() {  # Python error: show where it is
    echo "❌ check-$TASK: Python error in your code — full log: build/logs/check-$TASK.log"
    # from the last traceback line in our own files to the end: file, line, code and the error
    awk -v root="$ROOT/" 'index($0, "File \"" root "match_target") { buf = "" } { buf = buf $0 "\n" }
        END { printf "%s", buf }' "$LOG" | sed "s|$ROOT/||" | tail -8 | sed 's/^/   /'
    exit 1
}

case "$TASK" in
B1)
    python3 -m match_target.conv_acc.test_patterns >"$LOG" 2>&1
    rc=$?
    grep -aq "conv_acc pattern checks:" "$LOG" || fail_python
    if [ $rc -eq 0 ]; then
        echo "✅ check-B1: conv_acc takes exactly the conv layers it can run ($(grep -ac '^OK' "$LOG") cases)"
    else
        echo "❌ check-B1: $(grep -ac '^FAIL' "$LOG") of $(grep -ac '^OK\|^FAIL' "$LOG") layers go to the wrong place"
        grep -a -A1 '^FAIL' "$LOG" | grep -av '^--' | sed 's/^/   /'
    fi
    exit $rc ;;
*)
    echo "check-$TASK: no check for this task yet"; exit 2 ;;
esac
