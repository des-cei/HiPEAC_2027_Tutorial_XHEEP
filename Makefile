# Copyright 2026 EPFL, Politecnico di Torino, and Universidad Politecnica de Madrid.
# Solderpad Hardware License, Version 2.1, see LICENSE.md for details.
# SPDX-License-Identifier: Apache-2.0 WITH SHL-2.1
#
# Author: Michele Caon, Luigi Giuffrida, Daniel Vázquez, David Mallasén
# Description: Top-level makefile for HEEPMATCH

# Global configuration
ROOT_DIR		:= $(realpath .)
X_HEEP_DIR 		:= $(ROOT_DIR)/hw/vendor/x-heep
BUILD_DIR 		:= build
SW_BUILD_DIR	:= sw/build

FUSESOC_BUILD_DIR = $(shell find $(BUILD_DIR) -maxdepth 1 -type d -name 'x-heep_systems_heepmatch_*' 2>/dev/null | sort -V | head -n 1)
VERILATOR_DIR     = $(FUSESOC_BUILD_DIR)/sim-verilator
QUESTASIM_DIR     = $(FUSESOC_BUILD_DIR)/sim-modelsim

# FUSESOC and Python values (default)
ifndef CONDA_DEFAULT_ENV
$(info USING VENV)
FUSESOC = ./.venv/bin/fusesoc
PYTHON  = ./.venv/bin/python
else
$(info USING MINICONDA $(CONDA_DEFAULT_ENV))
FUSESOC := $(shell which fusesoc)
PYTHON  := $(shell which python)
endif

# Implementation specific variables
# TARGET options are 'asic' (default), 'pynq-z2', 'nexys-a7-100t', 'genesys2', 'aup-zu3', 'zcu102', and 'zcu104'
TARGET ?= asic

# X-HEEP mcu-gen configuration
X_HEEP_CFG  		?= $(ROOT_DIR)/config/mcu-gen-config.py
PADS_CFG_ASIC		?= $(ROOT_DIR)/config/heepmatch_pad_cfg.py
PADS_CFG_FPGA		?= $(ROOT_DIR)/config/heepmatch_pad_cfg.py  # Currently the same as ASIC, but can be different if needed in the future
EXTERNAL_DOMAINS	:= 0 # TO BE UPDATED according to the number of external domains. FIXME: move to mcu-gen

# Application spacific makefile
APP_MAKE 	:= $(wildcard sw/applications/$(PROJECT)/*akefile)
APP_PARAMS  ?=

ifeq ($(TARGET),asic)
	PADS_CFG := $(PADS_CFG_ASIC)
else ifeq ($(filter $(TARGET),pynq-z2 nexys-a7-100t genesys2 aup-zu3 zcu102 zcu104),$(TARGET))
	PADS_CFG := $(PADS_CFG_FPGA)
else
	$(error ### ERROR: Unsupported target implementation: $(TARGET))
endif

# Verilog format and linting variables
RTL_FILES := $(wildcard hw/heepmatch/*.sv)
# HEEPMATCH templated files
# Collects all .tpl files in the project excluding certain directories
HEEPMATCH_GEN_TPLS := $(shell find . \( -path './hw/vendor' -o -path './hw/fpga' -o -path './sw/device' -o -path './sw/linker' \) -prune -o -name '*.tpl' -print)
EXTERNAL_MCU_GEN_TEMPLATES = $(addprefix $(HEEP_REL_PATH)/,$(HEEPMATCH_GEN_TPLS))

# Testing flags
# Optional TEST_FLAGS options are '--compile-only'
TEST_FLAGS=

# Software
PROJECT := hello_world

# Compiler prefix options are 'riscv32-corev-' (default) and 'riscv32-unknown-'
COMPILER_PREFIX ?= $(shell basename $$(ls $(RISCV_XHEEP)/bin/*gcc 2>/dev/null | head -1) | sed 's/elf-gcc$$//')

# Vendor
MODULE_NAME ?= x-heep

.PHONY: verible
verible:
	@for file in $(RTL_FILES); do \
		verible-verilog-format $$file --inplace \
			--formal_parameters_indentation indent --named_parameter_indentation indent \
			--named_port_indentation indent --port_declarations_indentation indent 2> /dev/null; \
		verible-verilog-lint $$file --lint_fatal=false --parse_fatal=false; \
	done

## Runs black formating for python files
format-python:
	$(PYTHON) -m black config
	$(PYTHON) -m black test

# Build/sim steps write their full output to build/logs/<step>.log and print a
# short summary (see scripts/logrun.sh). Use VERBOSE=1 to also stream the full output.
LOGRUN   := $(ROOT_DIR)/scripts/logrun.sh
UART_LOG  = $(VERILATOR_DIR)/uart0.log

.PHONY: app _app
app:
	@$(LOGRUN) app $(MAKE) --no-print-directory _app

_app: $(POLHEEPO_GEN_LOCK) | $(BUILD_DIR)/sw/app/
ifneq ($(APP_MAKE),)
	@echo "### Calling application-specific makefile '$(APP_MAKE)'..."
	$(MAKE) -C $(dir $(APP_MAKE)) APP_PARAMS="$(APP_PARAMS)"
endif
	@echo "### Building application for SRAM execution with GCC compiler..."
	$(MAKE) -f $(XHEEP_MAKE) app

## @section RTL & SW generation

## Generate X-HEEP MCU files
.PHONY: mcu-gen _mcu-gen
mcu-gen:
	@$(LOGRUN) mcu-gen $(MAKE) --no-print-directory _mcu-gen

_mcu-gen: | $(BUILD_DIR)/
	@echo "### Building X-HEEP MCU for '$(TARGET)'..."
	$(MAKE) -f $(XHEEP_MAKE) mcu-gen \
		X_HEEP_CFG=$(realpath $(X_HEEP_CFG)) \
		PADS_CFG=$(realpath $(PADS_CFG)) \
		EXTERNAL_DOMAINS=$(EXTERNAL_DOMAINS) \
		EXTERNAL_MCU_GEN_TEMPLATES="$(EXTERNAL_MCU_GEN_TEMPLATES)"
	$(MAKE) verible
	@echo "✅ DONE! X-HEEP MCU and HEEPMATCH generated successfully"

## @section Verilator

## Verilator simulation with C++
.PHONY: verilator-build
verilator-build:
	@$(LOGRUN) verilator-build \
		$(FUSESOC) --cores-root . run --no-export --target=sim --tool=verilator $(FUSESOC_FLAGS) \
		--build x-heep:systems:heepmatch $(FUSESOC_PARAM)

## First builds the app and then uses Verilator to simulate the HW model and run the FW
.PHONY: verilator-run-app
verilator-run-app:
	@$(MAKE) --no-print-directory app
	@$(MAKE) --no-print-directory verilator-run

## Launches the RTL simulation with the compiled firmware (`app` target) using
## the C++ Verilator model previously built (`verilator-build` target).
.PHONY: verilator-run
verilator-run:
	@rm -f $(UART_LOG)
	@UART_LOG=$(UART_LOG) $(LOGRUN) verilator-run \
		$(FUSESOC) --cores-root . run --no-export --target=sim --tool=verilator $(FUSESOC_FLAGS) \
		--run x-heep:systems:heepmatch $(FUSESOC_PARAM) \
		--run_options="+firmware=../../../sw/build/main.hex $(SIM_ARGS)"

## @section Questasim

## Questasim simulation
.PHONY: questasim-build
questasim-build:
	$(FUSESOC) --cores-root . run --no-export --target=sim --tool=modelsim $(FUSESOC_FLAGS) \
		--build x-heep:systems:heepmatch $(FUSESOC_PARAM) 2>&1 | tee buildsim.log

## Questasim simulation with HDL optimized compilation
.PHONY: questasim-build-opt
questasim-build-opt: questasim-build
	$(MAKE) -C $(QUESTASIM_DIR) opt

## Launches the RTL simulation with the compiled firmware (`app` target) using
## the Questasim model previously built (`questasim-build` target).
questasim-run: 
	$(MAKE) -C $(QUESTASIM_DIR) run PLUSARGS="c firmware=../../../sw/build/main.hex"
	@echo -e "\033[1m### DONE! Simulation finished. UART output:\033[0m"
	@cat $(QUESTASIM_DIR)/uart0.log

## First builds the app and then uses Questasim to simulate the HW model and run the FW
.PHONY: questasim-run-app
questasim-run-app:
	$(MAKE) app
	$(MAKE) -C $(QUESTASIM_DIR) run PLUSARGS="c firmware=../../../sw/build/main.hex"
	@echo -e "\033[1m### DONE! Simulation finished. UART output:\033[0m"
	@cat $(QUESTASIM_DIR)/uart0.log

## Launches the RTL simulation with the compiled firmware (`app` target) using
## the Questasim model with HDL optimized compilation previously built (`questasim-build-opt` target).
questasim-run-opt: 
	$(MAKE) -C $(QUESTASIM_DIR) run RUN_OPT=1 PLUSARGS="c firmware=../../../sw/build/main.hex"
	@echo -e "\033[1m### DONE! Simulation finished. UART output:\033[0m"
	@cat $(QUESTASIM_DIR)/uart0.log

## First builds the app and then uses Questasim to simulate the HW model and run the FW
.PHONY: questasim-run-opt-app
questasim-run-opt-app:
	$(MAKE) app
	$(MAKE) -C $(QUESTASIM_DIR) run RUN_OPT=1 PLUSARGS="c firmware=../../../sw/build/main.hex"
	@echo -e "\033[1m### DONE! Simulation finished. UART output:\033[0m"
	@cat $(QUESTASIM_DIR)/uart0.log

.PHONY: questasim-run-app-gui
questasim-run-app-gui:
	$(MAKE) app
	$(MAKE) -C $(QUESTASIM_DIR) run-gui RUN_OPT=1 PLUSARGS="c firmware=../../../sw/build/main.hex"
	@echo -e "\033[1m### DONE! Simulation finished. UART output:\033[0m"
	@cat $(QUESTASIM_DIR)/uart0.log

## @section Vivado

## Builds (synthesis and implementation) the bitstream for the FPGA version using Vivado
## @param FPGA_BOARD=pynq-z2,nexys-a7-100t,genesys2,aup-zu3,zcu102,zcu104
## @param FUSESOC_FLAGS=--flag=<flagname>
vivado-fpga:
	$(FUSESOC) --cores-root . run --no-export --target=$(FPGA_BOARD) $(FUSESOC_FLAGS) \
		--build x-heep:systems:heepmatch $(FUSESOC_PARAM) 2>&1 | tee buildvivado.log

## Loads the generated bitstream into the FPGA
## @param FPGA_BOARD=pynq-z2,nexys-a7-100t,genesys2,aup-zu3,zcu102,zcu104
vivado-fpga-pgm:
	$(FUSESOC) --cores-root . run --no-export --target=$(FPGA_BOARD) $(FUSESOC_FLAGS) \
		--run x-heep:systems:heepmatch $(FUSESOC_PARAM) 2>&1 | tee programfpga.log

## @section Testing

## Run HEEPMATCH tests
.PHONY: test
test: mcu-gen
	$(RM) test/*.log
	python test/heepmatch_test_apps.py $(TEST_FLAGS) 2>&1 | tee test/heepmatch_test_apps.log
	@echo "You can also find the output in test/heepmatch_test_apps.log"

## @section Tutorial (MATCH + conv_acc)

MATCH_ENV := source $(ROOT_DIR)/scripts/match_env.sh &&

## Build MATCH (venv + TVM) once; see scripts/build_match.sh for PYTHON/MATCH_VENV/LLVM_CONFIG
.PHONY: match-build
match-build:
	@$(LOGRUN) match-build $(ROOT_DIR)/scripts/build_match.sh

## MATCH model and target used by match-compile / match-run
##   MATCH_TARGET=xheep           CPU only (Part A)
##   MATCH_TARGET=xheep_conv_acc  convs offloaded to conv_acc (Part B); CONV_ACC_L1_KB=4 makes MATCH tile
MODEL        ?= models/tiny_cnn.onnx
MATCH_TARGET ?= xheep
export CONV_ACC_L1_KB
MODEL_NAME    = $(basename $(notdir $(MODEL)))
MATCH_APP     = match_$(MODEL_NAME)_$(MATCH_TARGET)

## Generate the model and its golden input/output (models/gen_tiny_cnn.py)
.PHONY: model
model:
	@bash -c '$(MATCH_ENV) $(LOGRUN) model python3 models/gen_tiny_cnn.py --check-tvm'

## Compile MODEL with MATCH for MATCH_TARGET into the X-HEEP app sw/applications/$(MATCH_APP)
.PHONY: match-compile
match-compile:
	@bash -c '$(MATCH_ENV) $(LOGRUN) match-compile python3 -m match_target.compile --model $(MODEL) --target $(MATCH_TARGET)'

## match-compile + build the app + run it in Verilator (output checked against the golden output);
## the run is recorded for make report (handson/report.py)
.PHONY: match-run report
match-run: match-compile
	@$(MAKE) --no-print-directory app PROJECT=$(MATCH_APP)
	@$(MAKE) --no-print-directory verilator-run
	@python3 $(ROOT_DIR)/handson/report.py record $(MATCH_TARGET) $(CONV_ACC_L1_KB)

## Per-layer cycles of every recorded match-run, measured vs MATCH predicted, and the speedup (task B4)
report:
	@python3 $(ROOT_DIR)/handson/report.py show

## Reference MATCH apps committed under sw/applications/solutions/ (see its README.md).
## match-solutions regenerates them; match-solution-run SOLUTION=<app> builds + simulates one.
SOLUTIONS_DIR = sw/applications/solutions
SOLUTION     ?= match_tiny_cnn_xheep_conv_acc
.PHONY: match-solutions match-solution-run
match-solutions:
	@bash -c '$(MATCH_ENV) CONV_ACC_L1_KB=32 $(LOGRUN) match-compile python3 -m match_target.compile --model $(MODEL) --target xheep --app solutions/match_tiny_cnn_xheep'
	@bash -c '$(MATCH_ENV) CONV_ACC_L1_KB=32 $(LOGRUN) match-compile python3 -m match_target.compile --model $(MODEL) --target xheep_conv_acc --app solutions/match_tiny_cnn_xheep_conv_acc'
	@bash -c '$(MATCH_ENV) CONV_ACC_L1_KB=4 $(LOGRUN) match-compile python3 -m match_target.compile --model $(MODEL) --target xheep_conv_acc --app solutions/match_tiny_cnn_xheep_conv_acc_l1_4k'
match-solution-run:
	@$(MAKE) --no-print-directory app PROJECT=solutions/$(SOLUTION)
	@$(MAKE) --no-print-directory verilator-run

## conv_acc RTL vs C model (standalone Verilator testbench); TB_ARGS e.g. "+cases=1000 +seed=7 +trace"
.PHONY: conv_acc-rtl-test
conv_acc-rtl-test:
	@$(LOGRUN) conv_acc-rtl-test hw/ip/conv_acc/tb/run_tb.sh $(TB_ARGS)

## conv_acc in the full SoC: bare-metal app sw/applications/conv_acc_test in Verilator (needs verilator-build)
.PHONY: conv_acc-soc-test
conv_acc-soc-test:
	@$(MAKE) --no-print-directory app PROJECT=conv_acc_test
	@$(MAKE) --no-print-directory verilator-run

## Bit-exact check of the conv_acc C model against TVM (needs match-build)
.PHONY: conv_acc-model-test
conv_acc-model-test:
	@bash -c '$(MATCH_ENV) $(LOGRUN) conv_acc-model-test python3 hw/ip/conv_acc/model/test_conv_acc_model.py'

## Hands-on tasks (handson/): check-<task> says whether a task is done (e.g. make check-B1);
## checkpoint-<task> solves every earlier task from the solutions branch, to start <task> from there;
## check-all runs every static check (must pass on the solutions branch; check-B4 needs simulations, not in it)
## check-snippets (organisers, on main): main's files + handson/snippets/ pasted == the solutions branch
HANDSON_CHECKS = B1 B2 B3
.PHONY: check-all check-snippets
check-snippets:
	@python3 $(ROOT_DIR)/handson/snippets.py check
check-%:
	@$(ROOT_DIR)/handson/check.sh $*
checkpoint-%:
	@$(ROOT_DIR)/handson/checkpoint.sh $*
check-all:
	@rc=0; for t in $(HANDSON_CHECKS); do $(ROOT_DIR)/handson/check.sh $$t || rc=1; done; exit $$rc

## Lab guide PDF (docs/lab_guide, LaTeX) -> build/lab_guide/lab_guide.pdf. Needs latexmk + TeX Live
## (organisers only: participants get the PDF, so it is not in the Docker image)
.PHONY: lab-guide
lab-guide:
	@mkdir -p $(BUILD_DIR)/lab_guide
	@cd docs/lab_guide && $(LOGRUN) lab-guide latexmk -pdf -interaction=nonstopmode -halt-on-error \
		-outdir=$(ROOT_DIR)/build/lab_guide lab_guide.tex

## Participant Docker image (docker/Dockerfile); MATCH is cloned at the commit pinned by the submodule
DOCKER_IMAGE ?= heepmatch:dev
.PHONY: docker-build
docker-build:
	@$(LOGRUN) docker-build docker build --progress=plain --platform linux/amd64 -f docker/Dockerfile \
		--build-arg MATCH_REV=$$(git rev-parse HEAD:third_party/match) -t $(DOCKER_IMAGE) .

## Interactive shell in DOCKER_IMAGE with this repo mounted at /workspace/heepmatch
## (:Z relabels the folder for SELinux hosts, ignored elsewhere).
## Runs as your host user, not root, so files written into the repo stay yours; HOME (caches,
## e.g. FuseSoC) lives in the gitignored build/home. Rootless Podman: use --userns=keep-id instead.
.PHONY: docker-run
docker-run:
	@mkdir -p "$(ROOT_DIR)/build/home"
	docker run -it --rm --platform linux/amd64 \
		--user $$(id -u):$$(id -g) -e HOME=/workspace/heepmatch/build/home \
		-v "$(ROOT_DIR)":/workspace/heepmatch:Z $(DOCKER_IMAGE)

## @section Utilities

## Update vendor submodules
## @note These targets are used to update the vendored submodules.
## @param MODULE_NAME=module_name The name of the submodule to update when using vendor-update.
.PHONY: vendor-update
vendor-update:
	@echo "Updating vendored module '$(MODULE_NAME)'..."
	$(PYTHON) util/vendor.py hw/vendor/$(MODULE_NAME).vendor.hjson -Uv

.PHONY: vendor-update-all
vendor-update-all:
	@echo "Updating all vendored modules..."
	find hw/vendor -maxdepth 1 -type f -name "*.vendor.hjson" -exec ./util/vendor.py -vU {} \;

## Create directories
%/:
	mkdir -p $@

# Export variables
export HEEP_DIR = $(X_HEEP_DIR)
export X_HEEP_CFG
export PADS_CFG
export EXTERNAL_DOMAINS
export XHEEP_CONFIG_CACHE
export PROJECT
export COMPILER_PREFIX

# Include X-HEEP targets
XHEEP_MAKE = $(HEEP_DIR)/external.mk
ifneq ("$(wildcard $(XHEEP_MAKE))","")
	include $(XHEEP_MAKE)
endif
