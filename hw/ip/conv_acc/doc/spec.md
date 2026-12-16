# conv_acc — specification (v1)

A deliberately tiny int8 3×3 convolution accelerator for the X-HEEP + MATCH tutorial.
It computes exactly the integer chain MATCH produces for a quantized conv layer, so that
offloading a layer gives **bit-identical** results to the CPU (TVM) execution:

```
acc  = conv2d(in, w)                 # 3x3, stride 1, NCHW / OIHW, int32 accumulation
t    = acc * scale[k]                # int32 per-output-channel multiplier (relay multiply)
t    = t + bias[k]                   # int32 per-output-channel offset    (relay add)
t    = t >> shift                    # arithmetic shift right              (relay right_shift)
t    = clip(t, clip_min, clip_max)   # relay clip (0..255 = ReLU + uint8, -128..127 = int8)
out  = t[7:0]                        # relay cast to uint8 / int8
```

All int32 arithmetic wraps modulo 2^32 (same as TVM's generated C and the RTL).
`>>` is an arithmetic shift, i.e. `floor(t / 2^shift)`.

## 1. System view

conv_acc is **one OBI external slave** of the `heepmatch` SoC (`ext_xbar_slaves` in
`config/mcu-gen-config.py`), plus one interrupt line.

| Region | Offset in slave | Size | Content |
|---|---|---|---|
| Registers | `0x0000_0000` | 4 KiB | configuration, start, status (§3) |
| L1 SRAM | `0x0001_0000` | 32 KiB | private memory: inputs, weights, scale/bias, outputs |

With the slave at `0xF000_0000` (start of the `ext_slaves` region) the registers are at
`0xF000_0000` and L1 at `0xF001_0000`. The slave decodes only `addr[16]` (registers / L1),
`addr[11:2]` (register) and `addr[14:0]` (L1), so it needs a 128 KiB window
(`0x0002_0000`) and aliases inside it.

**Bus timing** (X-HEEP OBI): `gnt` in the request cycle (always ready), `rvalid` and `rdata`
one cycle later, for reads and writes; back-to-back requests every cycle are supported.

- **L1 is MATCH's "L1" memory** for the conv_acc `ExecModule`; the X-HEEP SRAM banks are "L2".
  The CPU or the X-HEEP DMA fills L1 through the slave port (byte, half-word and word accesses).
- conv_acc has **no bus master port**: it only reads and writes its own L1.
- L1 is a behavioural multi-port memory (bus port + 2 datapath read ports + 1 datapath write port).
  A real implementation would bank it; for the tutorial (simulation only) this keeps the RTL small.
- While `STATUS.BUSY = 1` software must not access L1: bus writes to L1 are dropped and bus reads
  return 0 (and set `STATUS.ERR`). Registers can always be read; while busy, writes to the
  configuration registers (`SRC` … `FLAGS`) are ignored, `CTRL.IRQ_EN` and `STATUS` W1C still work.

## 2. Data layout in L1

Notation: `C` input channels, `H×W` input height/width (without padding), `K` output channels,
`pt, pb, pl, pr ∈ {0,1}` zero padding per edge,
`OH = H + pt + pb − 2`, `OW = W + pl + pr − 2`, `G = ceil(K/4)`.

| Tensor | Type | Layout | Address of element | Alignment |
|---|---|---|---|---|
| input | uint8 or int8 (`FLAGS.IN_SIGNED`) | CHW | `SRC + (c·H + y)·W + x` | 1 |
| weights | int8 | packed **G·C·3·3·4** (4 output channels interleaved) | `WGT + (((g·C + c)·3 + fy)·3 + fx)·4 + j`, with `k = 4g + j` | 4 |
| scale | int32 | `[K]` | `SCALE + 4k` | 4 |
| bias | int32 | `[K]` | `BIAS + 4k` | 4 |
| output | 8 bit | CHW (`K·OH·OW`) | `DST + (k·OH + oy)·OW + ox` | 1 |

The packed weight layout is what lets the 4 PEs read the weights of 4 output channels with one
32-bit access. When `K` is not a multiple of 4 the unused lanes `j` of the last group must be 0
(their outputs are not written). Converting OIHW weights to this layout is done at compile time
(MATCH `update_constants`).

Input pixel `(c, iy, ix)` with `iy = oy + fy − pt`, `ix = ox + fx − pl` is zero when it falls
outside `[0,H) × [0,W)` (zero padding; MATCH's integerized graphs use zero-point 0).

## 3. Registers

All registers are 32 bit, word aligned. Unlisted offsets read 0, writes ignored.

| Offset | Name | Access | Description |
|---|---|---|---|
| 0x00 | `CTRL` | RW | bit 0 `START` (write 1 to start; reads 0). bit 1 `IRQ_EN` (raise the interrupt when done) |
| 0x04 | `STATUS` | RO / W1C | bit 0 `BUSY`. bit 1 `DONE` (set at end of run, write 1 to clear; also clears the interrupt). bit 2 `ERR` (bus touched L1 while busy, or bad config; write 1 to clear) |
| 0x08 | `SRC` | RW | input byte offset in L1 |
| 0x0C | `WGT` | RW | packed weights byte offset in L1 (4-aligned) |
| 0x10 | `DST` | RW | output byte offset in L1 |
| 0x14 | `SCALE` | RW | scale vector byte offset in L1 (4-aligned) |
| 0x18 | `BIAS` | RW | bias vector byte offset in L1 (4-aligned) |
| 0x1C | `DIM_HW` | RW | bits [15:0] `H`, bits [31:16] `W` (input, without padding) |
| 0x20 | `DIM_CK` | RW | bits [15:0] `C`, bits [31:16] `K` |
| 0x24 | `PAD` | RW | bit 0 top, bit 1 bottom, bit 2 left, bit 3 right |
| 0x28 | `SHIFT` | RW | bits [4:0] right shift amount |
| 0x2C | `CLIP_MIN` | RW | int32 lower clip bound |
| 0x30 | `CLIP_MAX` | RW | int32 upper clip bound |
| 0x34 | `FLAGS` | RW | bit 0 `IN_SIGNED` (input is int8 instead of uint8) |
| 0x38 | `CYCLES` | RO | clock cycles of the last run (START to DONE) |
| 0x3C | `ID` | RO | `0xCA0C_0001` (conv_acc, version 1) |

Writing `START` while `BUSY` is ignored. `START` clears `DONE`, `ERR` and `CYCLES`. A run with `C=0`, `K=0`, `OH≤0` or `OW≤0`, or with
misaligned `WGT/SCALE/BIAS`, does nothing and finishes immediately with `DONE=1, ERR=1`.
A run whose tensors do not fit in L1 is a software bug (addresses wrap modulo 32 KiB).

**Interrupt:** level-sensitive, high while `DONE=1 && IRQ_EN=1`. Software can also poll `STATUS`.

## 4. Datapath and timing

4 PEs, one per output channel of a group. For each output pixel `(oy, ox)` and group `g`:

1. **MAC phase**, `C·9` cycles: each cycle reads 1 input byte (broadcast) and 1 packed weight word,
   and the 4 PEs accumulate `in · w[j]` into int32 accumulators.
2. **Requant + write phase**, 4 cycles: one output channel per cycle (scale, bias, shift, clip, byte
   write). Lanes beyond `K` are skipped but still take their cycle.

Loop order: `oy` → `ox` → `g` → (`c`, `fy`, `fx`).

Cycle count (also the value of `CYCLES`, verified against the RTL):

```
CYCLES = OH · OW · G · (9·C + 4) + T_START + T_END
```

with `T_START = 1` (SETUP: config check, counter init) and `T_END = 1` (FINISH: sets `DONE`),
`CONV_ACC_T_START/T_END` in `sw/conv_acc_regs.h`. An invalid configuration takes 2 cycles.
Software polling sees `DONE` 2 cycles after `CYCLES` because of the START write and the
STATUS read. This formula is what the MATCH cost model (task B3) approximates.

## 5. RTL and verification

- `rtl/conv_acc.sv` (flat OBI ports), `rtl/conv_acc_obi.sv` (X-HEEP `xheep_obi_req_t/rsp_t` wrapper).
- `tb/tb_conv_acc.cpp` (`make conv_acc-rtl-test`): Verilator testbench that mirrors every bus access
  into the C model and, after each run, compares the whole L1, `STATUS`, `CYCLES` and `irq_o`.
  Directed cases (incl. the three tiny_cnn layers, invalid config, busy lockout, register map) plus
  random cases (mixed byte/half-word/word bus writes, odd tensor offsets, padding, int8/uint8,
  full-range scale/bias to force int32 wrap-around).

## 6. SoC integration (heepmatch)

- `config/mcu-gen-config.py`: external slave `conv_acc` at `EXT_SLAVE_START_ADDRESS` (`0xF000_0000`),
  length `0x2_0000`; `external_interrupts = 1`, bit 0 = conv_acc done → PLIC `EXT_INTR_0` (52)
  (also ORed into the external-peripheral fast interrupt by X-HEEP).
- `hw/heepmatch/heepmatch_peripherals.sv.tpl` instantiates `conv_acc_obi` on the external crossbar;
  RTL listed in `heepmatch.core`. The X-HEEP DMA reaches L1 through the same crossbar.
- Driver: `sw/external/lib/drivers/conv_acc/conv_acc_driver.{h,c}` (configure, start, poll or PLIC interrupt).
  Not `conv_acc.h`: MATCH generates an `include/conv_acc.h` for the execution module of the same name.
- Integration test: `sw/applications/conv_acc_test` (DMA and CPU fills, polling and interrupt,
  outputs and `CYCLES` compared with the C model running on the X-HEEP CPU).

## 7. Software model

`hw/ip/conv_acc/model/` holds the **bit-exact C reference model** (`conv_acc_model.c`): the same
register interface on a byte array that represents L1. It is used as the golden reference for the
RTL testbench, in host unit tests, and as the fallback "accelerator" if the RTL is not ready.
