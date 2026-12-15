# HEEPing Up Edge AI — Hands-on 2.2: Connecting X-HEEP and MATCH

Material for Hands-on 2.2 of the HiPEAC 2027 tutorial
*"HEEPing Up Edge AI: Building Open RISC-V SoCs and Deploying DNNs with X-HEEP and MATCH"*.
It shows how an [X-HEEP](https://github.com/x-heep/x-heep)-based SoC is modelled as a
[MATCH](https://github.com/eml-eda/match) target: first CPU only, then with a small int8
conv accelerator (`conv_acc`) as a MATCH execution module.

> Work in progress. See `docs/PLAN.md` for the plan and status.

## What is in this repository

The SoC, `heepmatch`, is built from the [GR-HEEP](https://github.com/x-heep/GR-HEEP) template:
X-HEEP is vendored (not forked) under `hw/vendor/x-heep/`, pinned by
`hw/vendor/x-heep.vendor.hjson`, and everything we own lives around it.

| Directory | Purpose |
|---|---|
| `config/` | SoC configuration: `mcu-gen-config.py` (CPU, memory banks, peripherals, interrupts, external slaves) and `heepmatch_pad_cfg.py` (pad ring). |
| `hw/heepmatch/` | RTL wrapper around X-HEEP (bus fabric, crossbar, pad ring, peripheral subsystem). |
| `hw/vendor/` | Vendored X-HEEP and its patches. |
| `heepmatch.core` | FuseSoC core (`x-heep:systems:heepmatch`). |
| `sw/` | Applications (`sw/applications/`) and SoC-specific runtime (`sw/external/`). |
| `tb/`, `test/` | Testbench and the app compile-and-simulate test suite. |
| `third_party/match/` | MATCH compiler, git submodule pinned to one commit (clone with `--recursive`). |

The root `Makefile` forwards any target it does not define to X-HEEP's Makefile, so the
standard X-HEEP commands work from the repository root.

## Getting started (development)

```bash
git clone --recursive <this repo>
conda activate x-heep                 # env from hw/vendor/x-heep/util/conda_environment.yml
export RISCV_XHEEP=<riscv toolchain prefix, without /bin>

make mcu-gen                                 # generate RTL and SW headers from config/
make app PROJECT=heepmatch_hello_world       # firmware -> sw/build/main.hex
make verilator-build                         # Verilator model
make verilator-run                           # run the app on the simulated SoC
```

Build and simulation targets write their full output to `build/logs/<target>.log` and print a
short summary (pass/fail, cycles, UART output, first error). Add `VERBOSE=1` to see everything.

Participants will use a prebuilt Docker image and a VS Code Dev Container instead (coming soon).

## Credits

SoC base: GR-HEEP and X-HEEP (EPFL, Politecnico di Torino, Universidad Politécnica de Madrid).
Compiler: MATCH (EDA Group, Politecnico di Torino). See `LICENSE` and the licenses of the vendored projects.
