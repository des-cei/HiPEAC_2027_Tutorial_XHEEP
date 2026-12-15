# Hands-on 2.2 — Work plan

Start: 15 Dec 2026. Tutorial: HiPEAC 2027, Glasgow (~mid-January).
Christmas break eats roughly a week; plan assumes ~3 effective weeks.
Phase 3 (end-to-end CPU-only flow) is the main technical risk; tackle it first.

## Phase 0 — Setup (Week 1)
- [x] Create the tutorial repo: private under `des-cei` (`HiPEAC_2027_Tutorial_XHEEP`); git done manually / by Claude Code locally
- [x] Copy GR-HEEP in as the base, rename GR-HEEP references, check that the stock build + Verilator sim + hello_world run
      (SoC renamed `heepmatch`; `heepmatch_hello_world`: 22,502 cycles, exit 0, Verilator 5.040, 15 Dec)
- [ ] Add MATCH as a submodule at `third_party/match` (pinned commit, recursive); build it and run the GAP9 example
- [ ] Check whether MATCH can load a target from outside its package (`match_target/`); if not, write the first patch
- [ ] Ask the EDA group: unreleased targets (e.g. pulp_open), recommended MATCH commit, who reviews the target code
- [ ] Freeze the X-HEEP configuration: CPU, number/size of SRAM banks (one bank reserved for conv_acc), DMA, timer
- [x] Make targets write full logs to `build/logs/` and print short summaries (see "Working efficiently" in CLAUDE.md)
      (`scripts/logrun.sh`, used by `mcu-gen`, `app`, `verilator-build`, `verilator-run`; `VERBOSE=1` streams; reuse it for MATCH targets)
- [ ] After the first full build + sim + golden comparison: create the `sim-check` skill from the commands actually used

## Phase 1 — Model and golden data (Week 1)
- [ ] Tiny int8 CNN in ONNX (3×3 stride-1 convs so they map onto conv_acc, + pool + FC)
- [ ] Script that generates it, quantizes it and dumps golden input/output
- [ ] Check that it fits X-HEEP memory (weights + activations) for the chosen configuration

## Phase 2 — conv_acc (Weeks 1–2, in parallel with Phase 3)
- [ ] Spec: register map, data layout in the L1 bank, requant semantics, interrupt
- [ ] Bit-exact C reference model + unit tests
- [ ] RTL + standalone testbench against the C model
- [ ] Integrate into the SoC (memory-mapped slave, bank access, interrupt) and run a bare-metal test app in Verilator

## Phase 3 — CPU-only MATCH target (Week 2) ← main risk
- [ ] `match_target/xheep`: MatchTarget with no ExecModules, host memory, API paths (starting from GAP9)
- [ ] `sw/match_runtime`: platform setup, timer/profiling, printf hooks
- [ ] Build MATCH-generated C as an X-HEEP app (CMake/Makefile glue)
- [ ] Run in Verilator; output == golden; record per-layer cycles (baseline)

## Phase 4 — conv_acc ExecModule (Weeks 2–3)
- [ ] PartitioningPattern: conv2d + bias + requant (+ ReLU), with shape/dtype checks
- [ ] module_memories: L1 = conv_acc bank, L2 = rest of SRAM
- [ ] Spatial mapping matching the PE array
- [ ] Runtime hooks: DMA L2↔L1, conv_acc launch, wait-for-interrupt sync
- [ ] Cost model (ZigZagMatchCostModel): transfer cost from DMA bytes/cycle, innermost-loop cost from PE count
- [ ] End to end: output == CPU-only output; per-layer predicted vs measured cycles; speedup

## Phase 5 — Packaging (Week 3)
- [ ] `docker/Dockerfile`: `FROM ghcr.io/x-heep/x-heep/x-heep-toolchain:<pinned tag>` + apt extras for TVM
      + MATCH in `/opt/match/venv` with TVM prebuilt + this repo with the Verilator model prebuilt
- [ ] Publish the image on GHCR under `des-cei` (pinned tag); check size and pull time
- [ ] `.devcontainer/devcontainer.json`: our image + X-HEEP IDE extension (pinned version) auto-installed
- [ ] VS Code tasks: "MATCH: compile model", "MATCH: compile with conv_acc"
- [ ] Test that the X-HEEP IDE extension uses the tools inside our image (no pull of its own container)
      and builds/simulates our modified SoC (with conv_acc)
- [ ] Test on clean machines: Linux; Windows (Docker Desktop + WSL2); macOS Intel and Apple Silicon (emulated amd64, check speed)
- [ ] "Before the tutorial" instructions: install Docker + VS Code, pull the image in advance (conference wifi)

### Questions for the X-HEEP IDE authors (Luigi Giuffrida, Alessandro Varaldi)
1. Inside our container (built on the X-HEEP image), does the extension just use the tools it finds,
   or does it try to pull its own X-HEEP container?
2. Does it build/simulate a GR-HEEP-based SoC with an added accelerator (conv_acc) without problems?
3. Which extension version should we pin for mid-January?

## Phase 6 — Teaching material (Weeks 3–4)
Format and task list: see "Hands-on format" in CLAUDE.md.
- [ ] Lab guide skeleton + concepts section (can start now, before the code is final)
- [ ] `solutions` branch = the working code from Phases 3–4
- [ ] `main`: cut the gaps (`TODO(A1)`…`TODO(B4)`), 3–15 lines each, with hints and § references
      (after the first gap: create the `cut-gap` skill; after the first task page: the `lab-guide-page` skill)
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
