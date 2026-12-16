#!/usr/bin/env bash
# Run a build/sim step with its full output in build/logs/<name>.log and
# print only a short summary: pass/fail, time, cycles, UART output, and the
# first error with some context.
#
# Usage:  scripts/logrun.sh <name> <command> [args...]
# Env:    VERBOSE=1     also stream the full output to the terminal
#         UART_LOG=path print this file after a successful run (simulations)

set -o pipefail

name="$1"; shift
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
logdir="$root/build/logs"
log="$logdir/$name.log"
mkdir -p "$logdir"

start=$(date +%s)
if [ "${VERBOSE:-0}" = "1" ]; then
    "$@" 2>&1 | tee "$log"
else
    "$@" > "$log" 2>&1
fi
rc=$?
secs=$(( $(date +%s) - start ))
rel_log="${log#$root/}"

# A simulation can exit 0 while the program itself failed: check its exit value.
prog_val=$(sed -n 's/.*Program Finished with value \([0-9-]*\).*/\1/p' "$log" | tail -n1)
if [ "$rc" -eq 0 ] && [ -n "$prog_val" ] && [ "$prog_val" != "0" ]; then
    rc=1
fi

if [ "$rc" -eq 0 ]; then
    echo "✅ $name OK (${secs}s) — full log: $rel_log"
    grep -a -h -E "Simulation finished after [0-9]+ clock cycles|Program Finished with value" "$log" | sed 's/^/   /'
    if [ -n "${UART_LOG:-}" ] && [ -f "$UART_LOG" ]; then
        echo "   --- UART output ---"
        sed 's/^/   | /' "$UART_LOG"
    fi
    exit 0
fi

echo "❌ $name FAILED (exit $rc, ${secs}s) — full log: $rel_log"
[ -n "$prog_val" ] && echo "   Program Finished with value $prog_val"
err_line=$(grep -a -n -m1 -E "%Error|[Ee]rror:|ERROR|FAILED|Traceback|\*\*\* " "$log" | cut -d: -f1)
if [ -n "$err_line" ]; then
    from=$(( err_line > 3 ? err_line - 3 : 1 ))
    echo "   First error (line $err_line):"
    sed -n "${from},$(( err_line + 8 ))p" "$log" | sed 's/^/   | /'
else
    echo "   No error pattern found; last lines:"
    tail -n 12 "$log" | sed 's/^/   | /'
fi
exit "$rc"
