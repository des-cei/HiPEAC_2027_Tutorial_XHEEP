# Developer setup (and what the Docker image has to contain)

For collaborators working on the repo itself, in particular on Phase 5 (Docker image + dev container,
see `docs/PLAN.md`). Participants will never do this: they get the prebuilt image.

## 1. What is in the repo (state on 16 Dec 2026)

| Path | What |
|---|---|
| `hw/heepmatch/`, `config/`, `heepmatch.core` | the SoC: GR-HEEP template renamed *heepmatch*, X-HEEP vendored at `ba927f1` in `hw/vendor/x-heep` |
| `hw/ip/conv_acc/` | the int8 3×3 conv accelerator: spec (`doc/spec.md`), RTL, C reference model, testbench |
| `sw/external/lib/drivers/conv_acc/` | bare-metal driver; `sw/applications/conv_acc_test` = SoC test app |
| `third_party/match/` | MATCH, git submodule pinned at `9fef665` (carries TVM and ZigZag as its own submodules) |
| `match_target/` | our MATCH targets: `xheep` (CPU only, Part A) and `xheep_conv_acc` (Part B), `compile.py` |
| `sw/match_runtime/` | C hooks MATCH-generated code calls (timer, DMA, conv_acc launch/wait) |
| `models/` | `gen_tiny_cnn.py` → `tiny_cnn.onnx` + golden input/output |
| `sw/applications/solutions/` | MATCH-generated reference apps, buildable without MATCH |
| `docs/results.md`, `docs/match_notes.md` | measured cycles; MATCH facts and pitfalls |

Everything is driven by the top `Makefile`. Each build/simulation target writes its full log to
`build/logs/<target>.log` and prints a short summary.

## 2. Tools

| Tool | Version used | Notes |
|---|---|---|
| OS | Linux x86_64 (developed on Ubuntu; the image is Debian 12) | amd64 only |
| X-HEEP Python env | conda env `x-heep` from `hw/vendor/x-heep/util/conda_environment.yml` | mcu-gen, FuseSoC |
| RISC-V GCC | riscv32-unknown-elf **GCC 12.2** (rv32imc) | needs GCC ≥ 12 (`-march=rv32imc_zicsr`); set `RISCV_XHEEP` to its root |
| Verilator | **5.040** | same as the X-HEEP image |
| Verible | v0.0-4023 | only for `make verible` / formatting |
| MATCH venv | **Python 3.10** (MATCH fails on 3.11), separate venv, not the `x-heep` env | built by `make match-build` |
| LLVM | **14** (`llvm-config-14`, `llvm-14-dev libedit-dev libncurses-dev`) | for the TVM build |
| clang | any recent host clang | MATCH's graph flow calls it at compile time |
| cmake, ninja/make, g++ | distro versions | TVM build |

Disk: TVM build ~340 MB, MATCH venv ~630 MB, Verilator model ~300 MB. The TVM build is memory hungry:
`TVM_NCORES` defaults to half the cores.

## 3. From a fresh clone

```bash
git clone --recursive <repo-url>          # or: git submodule update --init --recursive
cd HiPEAC_2027_Tutorial_XHEEP

# X-HEEP side (every shell)
conda activate x-heep
export RISCV_XHEEP=/path/to/riscv-gcc-12     # root of the toolchain (bin/riscv32-unknown-elf-gcc)
export PATH=/path/to/verilator-5.040/bin:$RISCV_XHEEP/bin:$PATH

make mcu-gen            # required: generates the SoC RTL and C headers from config/ (not committed)
make verilator-build    # Verilator model of heepmatch (~2 min)
make app PROJECT=heepmatch_hello_world && make verilator-run     # 22,502 cycles, prints Hello World

# MATCH side (once): venv in build/match-venv + TVM built in third_party/match/match-tvm/build
PYTHON=/path/to/python3.10 make match-build  # long (TVM C++ build); MATCH_VENV=/opt/match/venv in the image
```

`make match-*` targets source `scripts/match_env.sh` themselves (venv + PYTHONPATH); MATCH is used from
the submodule, never pip-installed, and the submodule is never modified.

## 4. Checks, from quick to complete

| Command | Needs | Expected |
|---|---|---|
| `make conv_acc-model-test` | MATCH venv | C model == TVM reference, PASS |
| `make conv_acc-rtl-test` | Verilator | RTL == C model, 10 directed + 200 random cases |
| `make conv_acc-soc-test` | Verilator model | `conv_acc SoC test: PASS (7 cases + busy lockout)` |
| `make match-solution-run SOLUTION=<app>` | Verilator model | see `sw/applications/solutions/README.md` |
| `make model && make match-run` | MATCH | CPU-only tiny_cnn, 5,752,302 cycles, `[CHECK] PASS` |
| `make match-run MATCH_TARGET=xheep_conv_acc` | MATCH | convs on conv_acc, `[CHECK] PASS` (add `CONV_ACC_L1_KB=4` to see tiling) |
| `make test` | Verilator model | X-HEEP example apps + ours; on 16 Dec: "20 out of 21 apps finished successfully. 1 apps were skipped: solutions" (the folder is skipped on purpose; its apps are checked with `match-solution-run`) |

The cycle counts above come from riscv32-unknown-elf GCC 12.2.0. A different compiler version gives
slightly different CPU cycle counts (outputs must still be `[CHECK] PASS`); record the version used.

## 5. Notes for the Docker image (Phase 5)

- **Draft in `docker/Dockerfile`, built with `make docker-build`** (`DOCKER_IMAGE=heepmatch:dev`;
  passes `MATCH_REV` = the submodule pin, MATCH is cloned inside the build). Built and checked on Linux
  (28 Dec 2026): section 4 checks pass in the container with the same cycle counts as native; `verilator-build` 92 s. It takes
  the official image `v1.0.7` (pinned by digest), deletes the CORE-V GCC (~1.9 GB of the ~4.1 GB
  compressed image; we use `riscv32-unknown-elf`) and flattens it, builds MATCH/TVM in a throwaway stage and
  copies only the runtime files to `/opt/match` (`MATCH_DIR=/opt/match/src`, honoured by `scripts/match_env.sh`).
- Base: `ghcr.io/x-heep/x-heep/x-heep-toolchain:<tag>`; pin the release matching the vendored X-HEEP
  (`rev ba927f1…` in `hw/vendor/x-heep.vendor.hjson`), never `latest`. Its dockerfile is in
  `hw/vendor/x-heep/util/docker/`: Debian 12, Verilator 5.040 and Verible under `/tools`,
  conda env `x-heep`. It installs **two** RISC-V toolchains into the same `RISCV_XHEEP=/tools/riscv`:
  X-HEEP's GCC/LLVM toolchain (`riscv32-unknown-elf-*`, from a CI-built `toolchain.tar.gz`) and the
  CORE-V GCC (`riscv32-corev-elf-*`, corev-openhw-gcc 20240530, with the cv32e40p custom extensions).
  Our Makefile picks the prefix from the first `$RISCV_XHEEP/bin/*gcc` alphabetically, which there is
  the **CORE-V** one. Set `COMPILER_PREFIX=riscv32-unknown-` in the image (env) to use the plain GCC,
  as in development, and note its version (`riscv32-unknown-elf-gcc --version`).
- Layers to add (CLAUDE.md, "Delivery"): apt extras for TVM (`llvm-14-dev`, `libedit-dev`,
  `libncurses-dev`, `clang`, `cmake`, a Python 3.10), then MATCH via
  `PYTHON=python3.10 MATCH_VENV=/opt/match/venv scripts/build_match.sh`, no repo copy: the repo is
  mounted at `/workspace/heepmatch`, participants run `make mcu-gen verilator-build` themselves. Do not install MATCH into the `x-heep` conda env.
- `scripts/match_env.sh` honours `MATCH_VENV`; make sure the image sets it (`/opt/match/venv`).
- Everything must work offline inside the image: MATCH/ZigZag write scratch files relative to the cwd
  (our `compile.py` runs them from `build/match/work`), nothing downloads at run time.
- The vendored `hw/vendor/x-heep/tb/tb_top.cpp` carries our patch
  `hw/vendor/patches/x-heep/tb_optional_trace.patch` (FST waveform only with `+trace`; without it a MATCH
  app simulation is ~20× slower). Re-vendoring X-HEEP must keep it.
- Acceptance test inside the container: the table in section 4, top to bottom.

## 6. Dev container (VS Code)

- `.devcontainer/devcontainer.json`: image `heepmatch:dev` (build it first with `make docker-build`;
  switch to the GHCR tag once published), repo mounted at `/workspace/heepmatch` as in `make docker-run`,
  `remoteUser: heep` (UID 1000 user added in the Dockerfile; on Linux VS Code remaps it to your UID, so
  files stay yours), X-HEEP IDE `luigigiuffrida98.x-heep-ide-alpha@0.19.0` + Python, and
  `xheep.envSetup = source /etc/profile.d/env.sh` (what the extension's own container template sets).
- VS Code: **Dev Containers: Reopen in Container**. The first open downloads the VS Code server and
  the extensions (network needed once: participants must open it before the session).
- `.vscode/tasks.json` (**Terminal: Run Task**): "MATCH: compile model", "MATCH: compile with conv_acc",
  and "compile + run" variants (`make match-compile` / `make match-run` with `MATCH_TARGET`). The compile
  tasks leave the app in `sw/applications/match_tiny_cnn_<target>`, which the extension builds and runs.
- Checked 29 Dec 2026 on Linux (VS Code 1.151): the container starts as `heep`, the extension's
  environment check finds every tool in the image (Python env, `/tools/riscv`, Verilator 5.040, Verible;
  no pull of its own container) and picks `config/mcu-gen-config.py`; `make match-run
  MATCH_TARGET=xheep_conv_acc` in the container gives 551,402 cycles, PASS, and no file in the repo
  ends up owned by anyone but the host user.
- Also checked from the VS Code GUI: the task "MATCH: compile with conv_acc", then the extension's Run on
  `match_tiny_cnn_xheep_conv_acc`: UART shows PASS, 551,402 cycles (identical to `make match-run`).
