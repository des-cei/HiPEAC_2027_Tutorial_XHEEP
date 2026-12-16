---
name: sim-check
description: Build the heepmatch SoC and a (MATCH-generated) app, run it in Verilator, check the output against the golden output and record per-layer cycles in docs/results.md. Use after any change to RTL, config, match_target/, sw/match_runtime/ or models/.
---

# sim-check

Procedure used for the first verified run (15 Dec 2026, tiny_cnn CPU-only: 5,752,302 cycles, PASS).
Every step logs to `build/logs/<step>.log` and prints a short summary; read the log only on failure.

## 0. Environment (native workstation; inside the Docker image only step 0b is needed)

```bash
source ~/miniconda3/etc/profile.d/conda.sh && conda activate x-heep
export RISCV_XHEEP=$HOME/tools/riscv_toolchain_new          # GCC 12.2; GCC 11 is too old
export PATH=$HOME/tools/verilator/5.040/bin:$HOME/tools/verible/v0.0-4023-gc1271a00/bin:$RISCV_XHEEP/bin:$PATH
cd <repo root>
```
0b. MATCH must be built once (`make match-build`, venv in `build/match-venv`). The make targets
source `scripts/match_env.sh` themselves.

## 1. Hardware (only if RTL, `config/` or `.tpl` files changed)

```bash
make mcu-gen          # regenerate RTL + headers from config/
make verilator-build  # ~1.5 min from scratch
```

## 2. Model, compile, build, simulate

```bash
make model                                   # models/tiny_cnn.onnx + golden I/O, cross-checked with TVM
make match-run MATCH_TARGET=xheep            # match-compile + app + verilator-run
```
`MODEL=` and `MATCH_TARGET=` select other models/targets (`python3 -m match_target.compile -h`).
With conv_acc: `make match-run MATCH_TARGET=xheep_conv_acc` (add `CONV_ACC_L1_KB=4` to force tiling).
The UART then also prints `[conv_acc] run N: ... cycles=` per accelerator run plus DMA/launch counters;
ZigZag's per-layer prediction is in `build/logs/match-compile.log` ("expected latency").
Expected tail of the summary:
```
✅ verilator-run OK (~40s)
   Simulation finished after <N> clock cycles
   Program Finished with value 0
   | [CHECK] PASS: output == golden (10 values)
```

## 3. Judge the result

- PASS requires **both** `Program Finished with value 0` and `[CHECK] PASS`. The checker
  (`sw/applications/<app>/golden_check.c`, generated) exits 1 on any mismatch, so `verilator-run` fails.
- `[CHECK] FAIL` → compare `[CHECK] status ... output:` with `models/<model>_golden_output.txt`.
- No UART output and no end: the sim is slow or hung. Waveforms are off by default
  (vendor patch `tb_optional_trace.patch`); `SIM_ARGS=+trace` turns them on (~20x slower).
  Plain X-HEEP runs at ~140k cycles/s here.
- Accelerated targets must give the same output as `xheep` (CPU only), bit for bit.

## 4. Record

Copy the per-layer table (`[tvmgen_...]  <cycles>` lines of the UART output) into
`docs/results.md`: date, target, total cycles, wall time, per-layer cycles, MACs, cycles/MAC, and
for ExecModule targets the ZigZag prediction next to the measurement. Recompute sums; do not round.
