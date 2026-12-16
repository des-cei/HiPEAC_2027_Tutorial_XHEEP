#!/usr/bin/env bash
# Build and run the standalone conv_acc testbench (RTL vs C model) with Verilator.
#   hw/ip/conv_acc/tb/run_tb.sh [plusargs...]      e.g. +cases=1000 +seed=7 +trace
set -euo pipefail
IP="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ROOT="$(cd "$IP/../../.." && pwd)"
OUT="$ROOT/build/conv_acc_tb"
command -v verilator >/dev/null || { echo "verilator not found in PATH (needs Verilator 5.040, see the sim-check skill)"; exit 127; }

verilator --cc --exe --build -j "$(nproc)" -Wall --trace-fst \
    --top-module conv_acc -Mdir "$OUT" -o Vconv_acc \
    -CFLAGS "-O2 -I$IP/sw -I$IP/model" \
    "$IP/rtl/conv_acc.sv" "$IP/tb/tb_conv_acc.cpp" "$IP/model/conv_acc_model.c"

cd "$OUT" && ./Vconv_acc "$@"
