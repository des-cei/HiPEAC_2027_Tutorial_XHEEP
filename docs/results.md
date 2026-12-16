# Results: ZigZag predicted vs Verilator measured cycles

All numbers from real runs (`make match-run`), Verilator 5.040, heepmatch SoC (cv32e40px,
config frozen 15 Dec 2026), riscv32-unknown-elf GCC 12.2, MATCH @ 9fef665.

## tiny_cnn, CPU only (target `xheep`), 15 Dec 2026

Model: `models/tiny_cnn.onnx` (16×16×1 input, 463,360 MACs). Output == golden (bit exact).
Total: **5,752,302 cycles** simulated (includes boot and printf); Verilator wall time 40 s.

| Layer (TVM fused function) | Measured cycles | MACs | cycles/MAC |
|---|---:|---:|---:|
| fused_layout_transform (NCHW→NCHWc input) | 2,196 | | |
| conv1 3×3 1→8 + requant (`conv2d_NCHWc_…_cast`) | 257,994 | 18,432 | 14.0 |
| conv2 3×3 8→16 + requant (`…_cast_1`) | 3,393,829 | 294,912 | 11.5 |
| maxpool 2×2 | 65,368 | | |
| conv3 3×3 16→16 + requant (`…_cast_2`) | 1,690,556 | 147,456 | 11.5 |
| maxpool 2×2 | 16,737 | | |
| layout_transform + flatten | 2,017 | | |
| fc 256→10 + bias (`dense_pack_add`) | 31,432 | 2,560 | 12.3 |
| **Sum of layers** | **5,460,129** | | |

ZigZag predictions: not applicable (no ExecModule); filled in for Part B.

Notes:
- TVM lowers convs to `conv2d_NCHWc` (x86-style schedule) for the `c -device=riscv_cpu` target.
- conv_acc compute cycles for the same convs (spec §4, 4 PEs; RTL `CYCLES`, verified by
  `make conv_acc-rtl-test`): conv1 6,658, conv2 77,826, conv3 37,890 (before data movement).

## tiny_cnn with conv_acc (target `xheep_conv_acc`), 16 Dec 2026

`make match-run MATCH_TARGET=xheep_conv_acc` (L1 size MATCH plans with: `CONV_ACC_L1_KB`, default 32).
The 3 convs are offloaded (pattern `conv2d_u8`); pooling and fc stay on the CPU as TVM C code.
Output == golden == CPU-only output (bit exact) in both configurations. Measured cycles include the
statistics counters in `sw/match_runtime/conv_acc_match.c` (timer reads around every transfer and run).

| Layer | CPU only | conv_acc, L1 32 KiB: measured / ZigZag | conv_acc runs (accel. CYCLES) | L1 4 KiB: measured / ZigZag | runs |
|---|---:|---:|---|---:|---|
| conv1 | 257,994 | **10,759** / 10,838 (+0.7%) | 1 (6,658) | 19,562 / 19,480 (−0.4%) | 4 × OY tiles |
| conv2 | 3,393,829 | **83,140** / 83,252 (+0.1%) | 1 (77,826) | 105,707 / 105,104 (−0.6%) | 8 (2 K × 4 OY) |
| maxpool | 65,368 | 30,754 | CPU | 30,753 | CPU |
| conv3 | 1,690,556 | **42,468** / 42,580 (+0.3%) | 1 (37,890) | 51,846 / 51,904 (+0.1%) | 4 × K tiles |
| maxpool | 16,737 | 8,534 | CPU | 8,532 | CPU |
| fc | 31,432 | 31,433 | CPU | 31,431 | CPU |
| **Sum of layers** | **5,460,129** | **207,088 (26.4×)** | | **247,831 (22.0×)** | |

Per conv layer, 32 KiB: conv1 24×, conv2 41×, conv3 40× faster than the CPU. The CPU-only build has two
layout transforms (4,213 cycles) and NCHWc maxpools; with conv_acc the graph stays NCHW (pools are faster).

Where the time goes (hook counters, 32 KiB / 4 KiB): DMA 15 / 54 transactions, 5,992 / 14,754 cycles;
conv_acc runs 125,005 / 136,183 cycles of which 2,631 / 13,783 are CPU-side launch + interrupt
(~870 cycles per run); the rest of each layer is MATCH's generated tile bookkeeping.

Cost model (`match_target/conv_acc/cost_model.py`): DMA = 160 cycles per transaction + 1 per word
(per byte for unaligned rows), fitted on the hook counters of both configurations (158 / 1.01);
launch 870 per run (measured); per-tile 1,500 and per-layer 400 cycles of generated code (fitted).
History of the model, for the B4 discussion:
- MATCH default async model + bytes-only transfers: 8,484 / 80,612 / 39,972 vs 11,958 / 84,456 / 43,784
  measured (32 KiB, before the DMA changes), and 2–3× off once tiled: it ignored that a tile of an
  NCHW tensor cut along OX needs one copy per row.
- Counting DMA transactions also changed ZigZag's choice for 4 KiB from OX tiles to OY/K tiles:
  conv1 24,836 → 19,562 cycles, conv2 142,995 → 105,707.
