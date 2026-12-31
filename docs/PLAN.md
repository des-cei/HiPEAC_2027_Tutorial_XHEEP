# Hands-on 2.2 — Work plan

Start: 15 Dec 2026. Tutorial: HiPEAC 2027, Glasgow (~mid-January).
Christmas break eats roughly a week; plan assumes ~3 effective weeks.
Phase 3 (end-to-end CPU-only flow) is the main technical risk; tackle it first.

## Phase 0 — Setup (Week 1)
- [x] Create the tutorial repo: private under `des-cei` (`HiPEAC_2027_Tutorial_XHEEP`); git done manually / by Claude Code locally
- [x] Copy GR-HEEP in as the base, rename GR-HEEP references, check that the stock build + Verilator sim + hello_world run
      (SoC renamed `heepmatch`; `heepmatch_hello_world`: 22,502 cycles, exit 0, Verilator 5.040, 15 Dec)
- [x] Add MATCH as a submodule at `third_party/match` (pinned commit, recursive); build it and run the GAP9 example
      - [x] submodule pinned at `9fef665` (12 Oct 2026), recursive
      - [x] built: `scripts/build_match.sh` (venv `build/match-venv`, TVM 0.15.dev0 + LLVM 14), `source scripts/match_env.sh`.
            Needs **Python 3.10** (MATCH breaks on 3.11 dataclass check; Debian 12 image must install 3.10),
            plus deps missing from MATCH's requirements.txt: `ortools<9.12` (newer pulls NumPy 2), `openpyxl`
      - [x] GAP9 example (`keyword_spotting`, graph executor) compiles: 10 nodes offloaded to GAP9 modules, C tree
            generated (compile only, no GAP9 SDK). Needs host `clang` (MATCH builds a host .so of the model).
            `test/test.py` writes into the submodule (`test/builds`, `tmp/`): use our own driver from Phase 3 on
- [x] Check whether MATCH can load a target from outside its package (`match_target/`); if not, write the first patch
      (yes, no patch: `match_target/xheep` compiles and runs, Phase 3)
- [x] Freeze the X-HEEP configuration: CPU, number/size of SRAM banks (one bank reserved for conv_acc), DMA, timer
      (15 Dec: cv32e40px, NtoM bus, 6×32 KiB + 4×16 KiB interleaved = 256 KiB SRAM (all = MATCH L2), code 96 KiB,
      stock DMA, rv_timer, UART. conv_acc L1 = **private 32 KiB SRAM inside conv_acc** (external slave with its regs),
      not an X-HEEP bank: avoids an OBI master port; CPU/DMA fill it through the slave port)
- [x] Make targets write full logs to `build/logs/` and print short summaries (see "Working efficiently" in CLAUDE.md)
      (`scripts/logrun.sh`, used by `mcu-gen`, `app`, `verilator-build`, `verilator-run`; `VERBOSE=1` streams; reuse it for MATCH targets)
- [x] After the first full build + sim + golden comparison: create the `sim-check` skill from the commands actually used
      (`.claude/skills/sim-check/SKILL.md`)

## Phase 1 — Model and golden data (Week 1)
- [x] Tiny int8 CNN in ONNX (3×3 stride-1 convs so they map onto conv_acc, + pool + FC)
      (`models/tiny_cnn.onnx`: 3 convs 1→8→16→16 + 2 maxpool + FC, MATCH integerized format like the carfield example;
      synthetic calibrated weights, not trained)
- [x] Script that generates it, quantizes it and dumps golden input/output
      (`make model` = `models/gen_tiny_cnn.py --check-tvm`: NumPy integer reference == TVM on the ONNX, bit exact)
- [x] Check that it fits X-HEEP memory (weights + activations) for the chosen configuration
      (6.4 KB params, MATCH arena 8.7 KB; app: 18.7 KiB code / 20.3 KiB data of 96/160 KiB.
      Note: whole layers fit in conv_acc's 32 KiB L1, so Part B shows no tiling unless L1 is declared smaller or the input grows)

## Phase 2 — conv_acc (Weeks 1–2, in parallel with Phase 3)
- [x] Spec: register map, data layout in the L1 bank, requant semantics, interrupt
      (`hw/ip/conv_acc/doc/spec.md`: one OBI slave = regs + private 32 KiB L1; implements MATCH's integerized chain
      conv(NCHW/OIHW) → ×scale → +bias → >>shift → clip → cast; 4 PEs over K, packed weights; CYCLES register)
- [x] Bit-exact C reference model + unit tests
      (`hw/ip/conv_acc/model/`, `make conv_acc-model-test`: 7 directed + 20 random cases bit-exact vs TVM relay;
      mutation check (logical shift) is caught)
- [x] RTL + standalone testbench against the C model
      (`hw/ip/conv_acc/rtl/`, `make conv_acc-rtl-test`: 10 directed + 200 random cases (also 1000, seed 11),
      bit exact and cycle exact vs the C model, full-L1 compare; 5 RTL mutants + 1 cycle mutant all caught)
- [x] Integrate into the SoC (memory-mapped slave, bank access, interrupt) and run a bare-metal test app in Verilator
      (`conv_acc` at 0xF000_0000 / L1 at 0xF001_0000, irq → PLIC EXT_INTR_0; driver in `sw/external/lib/drivers/conv_acc`;
      `conv_acc_test`: 7 cases (DMA, CPU byte and mixed fills; poll and IRQ) + busy lockout, outputs and CYCLES ==
      C model on the X-HEEP CPU. hello_world and tiny_cnn CPU-only unchanged (22,502 / 5,752,302 cycles))

## Phase 3 — CPU-only MATCH target (Week 2) ← main risk
- [x] `match_target/xheep`: MatchTarget with no ExecModules, host memory, API paths (starting from GAP9)
      (`target.py` + `memory.py` + `lib/tvm_runtime.{c,h}`, static arena, no malloc)
- [x] `sw/match_runtime`: platform setup, timer/profiling, printf hooks (X-HEEP SDK rv_timer)
- [x] Build MATCH-generated C as an X-HEEP app (CMake/Makefile glue)
      (`match_target/compile.py` assembles `sw/applications/match_<model>_<target>/` + generated golden check;
      `make match-compile` / `make match-run`)
- [x] Run in Verilator; output == golden; record per-layer cycles (baseline)
      (5,752,302 cycles, 40 s, PASS; `docs/results.md`. Needed vendor patch `tb_optional_trace.patch`: always-on
      FST tracing made Verilator ~20x slower)

## Phase 4 — conv_acc ExecModule (Weeks 2–3)
- [x] PartitioningPattern: conv2d + bias + requant (+ ReLU), with shape/dtype checks
      (`match_target/conv_acc/patterns.py`: `conv2d_u8` / `conv2d_s8`; 3×3, stride 1, pad ≤ 1, K % 4 == 0; ReLU = the clip)
- [x] module_memories: L1 = conv_acc bank, L2 = rest of SRAM (`CONV_ACC_L1` 32 KiB, `CONV_ACC_L1_KB=4` forces tiling)
- [x] Spatial mapping matching the PE array (`K` × 4); weights repacked at compile time (`weights.py`)
- [x] Runtime hooks: DMA L2↔L1, conv_acc launch, wait-for-interrupt sync
      (`sw/match_runtime/conv_acc_match.c`: 1D/2D DMA by registers, polling; done irq via PLIC; counters)
- [x] Cost model (ZigZagMatchCostModel): transfer cost from DMA bytes/cycle, innermost-loop cost from PE count
      (DMA transactions + words, launch, sync formula, same L1 tile for all operands; within 1% per layer)
- [x] End to end: output == CPU-only output; per-layer predicted vs measured cycles; speedup
      (`docs/results.md`: 26.4× on the sum of layers with 32 KiB, 22.0× tiled with 4 KiB; both bit exact)

## Phase 5 — Packaging (Week 3)
- [x] `docker/Dockerfile`: `FROM ghcr.io/x-heep/x-heep/x-heep-toolchain:<pinned tag>` + apt extras for TVM
      + MATCH in `/opt/match/venv` with TVM prebuilt (repo mounted, Verilator model built by participants)
      (verified 28 Dec 2026 on Linux: `heepmatch:dev` 2.52 GB download / 9.5 GB on disk; `make docker-run` as host
      user, no root-owned files; in the container `verilator-build` 92 s, conv_acc-soc-test, solutions app, CPU-only
      and conv_acc `match-run` all PASS with cycle counts identical to native)
- [ ] Publish the image on GHCR under `des-cei` (pinned tag); check size and pull time
- [x] `.devcontainer/devcontainer.json`: our image + X-HEEP IDE extension (pinned version) auto-installed
      (29 Dec 2026, Linux: starts as `heep`, extension 0.19.0 installed, its env check passes with the image's tools; see SETUP.md §6)
- [x] VS Code tasks: "MATCH: compile model", "MATCH: compile with conv_acc"
      (29 Dec 2026: run from VS Code in the dev container; plus "compile + run" variants)
- [x] Test that the X-HEEP IDE extension uses the tools inside our image (no pull of its own container)
      and builds/simulates our modified SoC (with conv_acc)
      (29 Dec 2026, Linux, 0.19.0: env check uses the image's tools; Run on match_tiny_cnn_xheep_conv_acc
      gives PASS, 551,402 cycles, same as `make match-run`)
- [ ] Test on clean machines: Linux; Windows (Docker Desktop + WSL2); macOS Intel and Apple Silicon (emulated amd64, check speed)
- [ ] "Before the tutorial" instructions: install Docker + VS Code, pull the image in advance (conference wifi)

## Phase 6 — Teaching material (Weeks 3–4)
Format and task list: see "Hands-on format" in CLAUDE.md.
- [ ] Lab guide skeleton + concepts section (can start now, before the code is final)
      Skeleton done (LaTeX, docs/lab_guide, `make lab-guide`); concepts not yet. Pages done: B0 (conv_acc card), B1, B2
      (2 pages, worked example), B3 (2 pages), B4 (run + discuss), tutorial layout; Setup has "How each task works"; `lab-guide-page` skill written
- [x] `solutions` branch = the working code from Phases 3–4 (created 29 Dec 2026 at 90abcff; push both branches)
- [ ] `main`: cut the gaps (`TODO(A1)`…`TODO(B4)`), 3–15 lines each, with hints and § references
      **30 Dec 2026: format changed to a tutorial** (user decision): each gap is a paste block naming a snippet
      in `handson/snippets/`; the lab guide prints the snippet, explains it line by line and adds a
      predict-then-run experiment. `make check-snippets`: main + snippets == solutions (cherry-pick, no merges).
      B1 and B2 converted and verified (pasted: check-B1/B2 ✅, 551,402 cycles; 4 KiB experiment 817,302).
      B3 (`cost_model.py`: transfer + run cost; check-B3 = `test_cost_model.py`, real tiles vs measured cycles).
      Stubs fall back to MATCH's generic model: 32 KiB still 551,402 (predictions ~1e11+), 4 KiB 1,080,102;
      with B3: 817,302 and predictions within 1%. Experiment: generic transfers only → column tiles, 872,802.
      Ablations in docs/results.md.
      B4 (run-only): `make match-run` records each run (handson/report.py); `make report` = per-layer table,
      measured vs predicted, speedup (layers 26.4× / 22.0×, whole run 10.4× / 7.0×); `make check-B4` = the three
      runs recorded and PASS (not in check-all: needs ~2 min of simulation). Part B complete on main/solutions.
      (after the first gap: create the `cut-gap` skill; after the first task page: the `lab-guide-page` skill)
      Done: B1 (`patterns.py`; check-B1 fails on main with hints, passes on solutions and after checkpoint-B2;
      main still runs end to end, 551,402 cycles PASS); `cut-gap` skill written.
      B2 (`module.py`: memory + spatial mapping; check-B2 = unit test `test_module.py`, because a wrong
      mapping still runs and passes). With the B2 gap main runs everything on the CPU (5,837,802 cycles, PASS;
      `conv_acc_match.c` now builds without `CONV_ACC_L1`); after checkpoint-B3: 551,402 cycles PASS;
      check-all (B1 B2) passes on solutions
- [ ] `make check-<task>` for every task, with actionable messages; `make check-all` passes on `solutions`
- [ ] `make checkpoint-<task>` for every task
- [ ] Lab guide: one page per task (goal, file, background, what to fill, hints, expected output, check),
      expected outputs copied from real runs; setup and troubleshooting sections; `make lab-guide` → PDF
- [ ] Slides for 02:15–03:50, aligned with the MATCH overview (02:00–02:15) and with the lab guide
- [ ] Full dry run with someone from the EDA group, using only the PDF, timed per task; cut scope if it overruns

## Hands-on timing (from the deck)
| Time | Block |
|---|---|
| 02:00–02:15 | MATCH overview (EDA Group) |
| 02:15–03:00 | Part A: X-HEEP as a MATCH target, CPU only (guided) |
| 03:00–03:50 | Part B: conv_acc ExecModule + cost model + comparison (design exercise) |
| 03:50–04:00 | Wrap-up and research directions |

### Part A tasks (~45 min)
- A1 — write the `xheep` MatchTarget (no ExecModules)
- A2 — compile the model, build the app, run in Verilator; check output and baseline cycles
- A3 — map X-HEEP banks to MATCH memories: which bank becomes L1, what is L2, where weights live
- A4 — connect MATCH runtime hooks to the X-HEEP SDK (DMA copy, timer)

### Part B tasks (~50 min)
- B1 — conv_acc partitioning pattern + checks; see how the graph gets partitioned
- B2 — module memories + spatial mapping
- B3 — cost model; compare ZigZag predictions with measured cycles
- B4 — rerun end to end; speedup over Part A; discuss where prediction and measurement differ

## Fallbacks
- conv_acc RTL late → run Part B against the C model behind the same register interface (functional simulation, cycles from the cost model only)
- Verilator too slow on laptops → precomputed logs for comparison + smaller model
- Docker issues on site → a few prepared remote machines
- X-HEEP IDE extension misbehaves → same steps from the container terminal with make targets (lab guide covers both)
- Participant falls behind → `make checkpoint-<task>` and continue from the next task
- Apple Silicon too slow (emulated amd64) → precomputed logs; consider an arm64 image after the tutorial
