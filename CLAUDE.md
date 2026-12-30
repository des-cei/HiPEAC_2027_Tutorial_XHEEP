# HEEPing Up Edge AI — Hands-on 2.2: Connecting X-HEEP and MATCH

Tutorial repository for the HiPEAC 2027 (Glasgow) half-day tutorial
"HEEPing Up Edge AI: Building Open RISC-V SoCs and Deploying DNNs with X-HEEP and MATCH".
This repo holds **Hands-on 2.2**: how an X-HEEP-based SoC is modelled as a MATCH
target, first as a CPU-only target and then with a small conv accelerator.
Hosted privately under the `des-cei` GitHub account for now; it will be shared with participants
(make it public, or at least readable, before the tutorial).

Organisers: UPM (José Miranda) with the EDA Group (MATCH authors), EDGE Group, ESL.

## Goal of the hands-on

Participants (compiler/architecture people, ~95 min, laptops, Docker) should leave
understanding that **MATCH does not need X-HEEP to physically have "L1" and "L2";
it needs an abstract memory model that describes where tensors live during
accelerator execution**, plus how execution modules, partitioning patterns, cost
models and runtime hooks connect a real SoC to the compiler.

- **Part A (~45 min, guided):** X-HEEP as a MATCH target, CPU only.
- **Part B (~50 min, design exercise):** add `conv_acc`, a small int8 conv accelerator, as a MATCH `ExecModule`.

## Upstream projects

- X-HEEP: https://github.com/x-heep/x-heep (formerly esl-epfl/x-heep; vendored through GR-HEEP)
- GR-HEEP: https://github.com/x-heep/GR-HEEP — template to vendorize X-HEEP
  (top level: `config/ hw/ sw/ tb/ test/ util/ scripts/sim/ gr-heep.core Makefile`).
  Its contents are copied into this repo as the SoC base (it is a template meant to be copied;
  rename GR-HEEP references). X-HEEP stays vendored the way GR-HEEP already does it
  (`*.vendor.hjson` + `patches/`).
- MATCH: https://github.com/eml-eda/match — TVM BYOC-based DNN compiler.
  Officially supported targets: DIANA and GAP9 (README usage also mentions `pulp_open`).
  **Use the GAP9 target as the template** (RISC-V host, DMA-driven L2→L1 transfers, C runtime hooks).
  Install: `git clone --recursive`, venv, `pip3 install -r requirements.txt`,
  `TVM_NCORES_INSTALL=$(nproc) make build_tvm`, `python3 setup.py install`, `source sourceme.sh`.
  Example: `python3 test/test.py --model keyword_spotting --executor graph --target GAP9`.
  Use `--executor graph` (MATCH runtime, per-layer profiling, external memory support).

### MATCH concepts used here (verify names against the GAP9 target before coding)
- `MatchTarget` subclass: name, list of execution modules, host memory, API paths.
- `ExecModule` (one per accelerator, not the host CPU):
  - `partitioning_patterns()` → list of `PartitioningPattern(name, relay pattern, base op, optional checks)`
  - `module_memories()` → list of `MemoryInst(name, size_kB, tensor types)`, lowest level first
    (default 32 kB L1 + 128 kB L2)
  - optimal spatial mapping per pattern (e.g. unroll OY/OX/K)
  - cost model: subclass `ZigZagMatchCostModel`, implement `def_transfer_cost` and
    `def_innermost_loops_cost`; `zigzag_cost_model()` returns the class
  - C backend API names (memory, computation, sync, platform setup, types) via `comp_apis_def` and siblings
- Frontends: `MatchModel(filename=..., model_type="onnx")` or Relay modules.

## Key design decisions (taken)

1. **Accelerator:** a new, deliberately tiny int8 conv/MAC accelerator (`conv_acc`), built and verified for this tutorial.
   - Memory-mapped config registers (src/weight/dst addresses, H/W/C/K, shift/requant, ReLU enable, start, status).
   - Fixed 3×3 kernel, stride 1, int8 in / int32 acc / int8 out with shift-based requant.
   - Reads/writes its own **private 32 KiB SRAM bank** (inside conv_acc, mapped as an X-HEEP external slave next to its registers; CPU/DMA fill it through the slave port) = MATCH "L1". X-HEEP SRAM = "L2". Done interrupt (plus pollable status).
   - Small MAC array (e.g. 4–8 PEs over K or OX), whatever keeps RTL + verification simple.
   - A **bit-exact C reference model** of conv_acc exists from day one: golden outputs and fallback if RTL slips.
2. **MATCH target:** a "GAP9-lite" X-HEEP target, X-HEEP SDK DMA for L2↔L1, X-HEEP timer for profiling.
3. **Delivery: Docker image + VS Code Dev Container + X-HEEP IDE extension.** Participants never build TVM
   live (they do build the SoC Verilator model, in the X-HEEP part).
   - **Image:** `FROM ghcr.io/x-heep/x-heep/x-heep-toolchain:<tag>` (official X-HEEP image, `util/docker` in
     x-heep; pin the tag matching the X-HEEP version vendored in GR-HEEP, never `latest`). It already has
     Debian 12, Verilator 5.040, Verible, GCC/Clang RISC-V + CORE-V toolchains, and the `x-heep` conda env
     (auto-activated via /etc/profile.d). We only add layers on top:
     1. apt extras TVM needs (e.g. `llvm-dev`), cleaned up afterwards;
     2. MATCH (pinned commit) in **its own venv** (`/opt/match/venv`), TVM built once — do not install
        MATCH into the `x-heep` conda env;
     3. nothing else: the repo is **mounted** (`/workspace/heepmatch`), not copied, and participants
        build the Verilator model themselves (`make mcu-gen verilator-build`, part of the X-HEEP tutorial).
   - **amd64 only** (upstream image hardcodes `linux/amd64`, Verible is x86_64). Apple Silicon runs it
     emulated, so keep simulations short and ship precomputed logs as fallback.
   - **Publish** our image on GHCR under `des-cei`, pinned tag; participants pull it before the session.
   - **`.devcontainer/devcontainer.json`** in this repo: uses our image and auto-installs the
     **X-HEEP IDE** VS Code extension (`luigigiuffrida98.x-heep-ide-alpha`, pinned version; alpha, so
     the dry run must use exactly that version). The extension builds/runs/debugs X-HEEP apps in
     Verilator, shows the memory map and platform config (useful for Part A), and opens GR-HEEP-based
     projects. It does not know MATCH: add VS Code tasks ("MATCH: compile model", "MATCH: compile with
     conv_acc") for the compiler step; the extension then builds and runs the generated app.
4. **Model:** a tiny int8 ONNX CNN (few conv layers + pooling + FC) whose Verilator run takes seconds to ~1 min.

## Repository layout (target)

Both upstream projects live inside this repo, pinned:
- **GR-HEEP** copied in as the base (top-level `hw/ sw/ tb/ config/ util/ ...`), X-HEEP vendored under it.
- **MATCH** as a git submodule at `third_party/match`, pinned to one commit, cloned with
  `--recursive` (it carries TVM and ZigZag submodules; do not copy them into this repo).

```
third_party/match/    MATCH submodule (pinned); our changes to it only as files in third_party/patches/match/
hw/                   GR-HEEP base + conv_acc RTL (hw/ip/conv_acc), integration into the SoC
sw/                   X-HEEP apps; sw/match_runtime/ = C implementation of MATCH hooks for X-HEEP
match_target/         Python package: xheep MatchTarget, conv_acc ExecModule, cost model
models/               ONNX models + scripts that generate/quantize them + golden I/O
handson/               check-<task> and checkpoint-<task> scripts (TODOs live in the real files above, not here)
docker/               Dockerfile (FROM the X-HEEP toolchain image) + build scripts for the participant image
.devcontainer/        devcontainer.json: our image + X-HEEP IDE extension
.vscode/              tasks for the MATCH compile steps
docs/                 PLAN.md, slides sources, results.md
docs/lab_guide/       lab guide sources (Markdown or LaTeX) + `make lab-guide` → PDF
```

## Hands-on format: placeholders, checks, checkpoints, lab guide

Participants follow a **tutorial** (decided 30 Dec 2026): in otherwise working code they paste small
given snippets, and a PDF lab guide explains what they pasted and why the hardware needs it.

- **Small snippets only.** Each task pastes 2–15 lines; never a whole file. Build glue, runtime,
  model, hardware and everything not being taught are given and working.
- **Tutorial format.** Each task is a paste block
  `# TODO(<task>): paste handson/snippets/<task>_<what>.py here, replacing this block (lab guide §<task>).`
  plus one line on what it does, ending in a stub line that keeps `main` building and running.
  Participants copy the snippet in VS Code (a PDF loses Python indentation). The lab guide prints the
  same file, explains it line by line, and ends with a predict-then-run experiment from a real run.
  Same marker in Python and C so VS Code's TODO list shows them all.
- **Check per task:** `make check-<task id>` (e.g. `make check-A1`) prints ✅ or a specific,
  actionable message (wrong memory size, pattern matches no layer, output ≠ golden, …).
- **Checkpoints:** `make checkpoint-<task id>` copies in the solution up to (not including) that
  task, so a participant stuck earlier can continue.
- **Branches:** `main` = paste blocks + snippets + infrastructure; `solutions` = completed files.
  `make check-snippets` (`main` + snippets == `solutions`) must pass on `main`, and `make check-all`
  must pass on `solutions`. Given-code changes: commit on `main`, cherry-pick to `solutions`.

### Tasks (first cut; adjust once the code exists)
| Task | File | Participants paste + understand |
|---|---|---|
| A1 | `match_target/xheep/target.py` | `xheep` MatchTarget: name, host memory, no ExecModules |
| A2 | — (run) | compile, build, simulate; check output + baseline cycles |
| A3 | `match_target/xheep/memory.py` | map X-HEEP banks to MATCH memories (use the extension's Memory Map view) |
| A4 | `sw/match_runtime/xheep_hooks.c` | 2–3 runtime hooks → X-HEEP SDK (DMA copy, timer) |
| B1 | `match_target/conv_acc/patterns.py` | partitioning pattern + checks (3×3, stride 1, int8) |
| B2 | `match_target/conv_acc/module.py` | module memories + spatial mapping |
| B3 | `match_target/conv_acc/cost_model.py` | transfer cost + innermost-loop cost |
| B4 | — (run + discuss) | rerun; speedup; ZigZag predicted vs Verilator measured cycles |

### Lab guide (PDF)
- Lives in `docs/lab_guide/`, versioned with the code; `make lab-guide` builds the PDF.
- Sections: setup (pull image, open dev container) → concepts (X-HEEP memory map, MATCH pieces,
  with figures) → Part A tasks → Part B tasks → troubleshooting.
- **Every task uses the same layout:** goal → file to edit → background (the idea, a figure, a
  worked example) → paste (the snippet file) → what you pasted (line by line) → check → run it →
  experiment (predict, then run).
- File names, snippets and expected outputs are taken from the real code and real runs, never
  written from memory; regenerate them whenever the code changes.

## Ground rules for working in this repo

- Never claim something works without running it: build, simulate, and compare against golden outputs.
- conv_acc RTL output must match the C reference model bit for bit; MATCH accelerated
  output must match the CPU-only output bit for bit.
- Our code lives outside the upstream trees (`match_target/`, `sw/match_runtime/`, `hw/ip/conv_acc/`).
  Never edit X-HEEP or MATCH in place: if a change is unavoidable, keep it as a small, documented
  patch file (X-HEEP: the vendor `patches/` folder; MATCH: `third_party/patches/match/`, applied by a
  make target) so it can be upstreamed.
- Early check: can MATCH load a target defined outside its own package? If not, that is the first patch.
- Record ZigZag predicted cycles and Verilator measured cycles per layer in `docs/results.md`.
- Everything a participant runs must work offline inside the Docker image.
- Exercise text must be in English and fit the time slots in docs/PLAN.md.

## Working efficiently

- **Logs to files, summaries to the terminal.** Every `make` target that builds or simulates
  (Verilator, TVM/MATCH, apps) writes its full log to `build/logs/<target>.log` and prints only a
  short summary: pass/fail, cycles, and the first error with a few lines of context. Read the full
  log only when the summary isn't enough. This also keeps participants' output readable.
- **Headroom** is installed on the workstation: start Claude Code with `headroom wrap claude`
  (check routing with `headroom doctor`). Compression is reversible; when exact lines matter
  (RTL or compiler errors), retrieve the original.
- `headroom learn` may only write to `CLAUDE.local.md` (its default, gitignored), never to this
  shared `CLAUDE.md`. Changes to this file are deliberate and reviewed.
- **Project skills** live in `.claude/skills/<name>/SKILL.md` (versioned). Create each one only after
  the procedure has been done once for real, from the commands actually used:
  - `sim-check` (after Phase 0): build SoC + app, run Verilator, compare with golden, record cycles in `docs/results.md`
  - `cut-gap` (after the first gap in Phase 6): solution → snippet + paste block `TODO(Xn)` on `main`,
    keep `solutions` = `main` + snippets, add `make check-Xn` and `make checkpoint-Xn`
  - `lab-guide-page` (after the first task page): task page in the fixed layout, expected output from a real run
- Tick the checkboxes in `docs/PLAN.md` as tasks are completed (and only when verified).

See `docs/PLAN.md` for phases, tasks and timeline.
