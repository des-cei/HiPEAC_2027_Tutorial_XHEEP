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

run_cases() {  # <python module> <header printed by the test> <✅ message> <❌ message: N failures of M> <unit>
    python3 -m "$1" >"$LOG" 2>&1
    local rc=$?
    grep -aq "$2" "$LOG" || fail_python
    local n_ok n_fail
    n_ok=$(grep -ac '^OK' "$LOG"); n_fail=$(grep -ac '^FAIL' "$LOG")
    if [ $rc -eq 0 ]; then
        echo "✅ check-$TASK: $3 ($n_ok $5)"
    else
        echo "❌ check-$TASK: $n_fail of $((n_ok + n_fail)) $4"
        grep -a -A1 '^FAIL' "$LOG" | grep -av '^--' | sed 's/^/   /'
    fi
    exit $rc
}

case "$TASK" in
B1)
    run_cases match_target.conv_acc.test_patterns "conv_acc pattern checks:" \
        "conv_acc takes exactly the conv layers it can run" "layers go to the wrong place" cases ;;
B2)
    run_cases match_target.conv_acc.test_module "conv_acc module checks:" \
        "MATCH sees conv_acc's L1 and its 4 PEs" "checks fail" checks ;;
B3)
    run_cases match_target.conv_acc.test_cost_model "conv_acc cost model checks:" \
        "the cost model gives conv_acc's measured cycles" "checks fail" checks ;;
B4)  # runs, not code: the three recorded match-runs (handson/report.py)
    python3 handson/report.py check >"$LOG" 2>&1
    rc=$?
    grep -aq "B4 runs:" "$LOG" || fail_python
    if [ $rc -eq 0 ]; then
        echo "✅ check-B4: CPU-only, conv_acc 32 KiB and 4 KiB runs recorded, all PASS: see make report"
    else
        echo "❌ check-B4: $(grep -ac '^FAIL' "$LOG") of 3 runs missing or wrong"
        grep -a -A1 '^FAIL' "$LOG" | grep -av '^--' | sed 's/^/   /'
    fi
    exit $rc ;;
*)
    echo "check-$TASK: no check for this task yet"; exit 2 ;;
esac
