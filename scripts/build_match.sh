#!/usr/bin/env bash
# Build MATCH (third_party/match) in its own virtual environment:
#   1. create the venv and install MATCH's Python requirements
#   2. build TVM (match-tvm) with LLVM 14
# MATCH itself is used from the submodule through PYTHONPATH (see scripts/match_env.sh),
# so the submodule is never modified apart from the ignored match-tvm/build/ directory.
#
# Env:
#   PYTHON        interpreter used to create the venv (default: python3; must be Python 3.10)
#   MATCH_VENV    venv location (default: build/match-venv; the Docker image uses /opt/match/venv)
#   LLVM_CONFIG   llvm-config of LLVM 14 (default: llvm-config-14)
#   TVM_NCORES    parallel jobs for the TVM build (default: nproc/2, TVM objects are memory hungry)
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
MATCH_DIR="$ROOT/third_party/match"
TVM_DIR="$MATCH_DIR/match-tvm"
PYTHON="${PYTHON:-python3}"
MATCH_VENV="${MATCH_VENV:-$ROOT/build/match-venv}"
LLVM_CONFIG="${LLVM_CONFIG:-$(command -v llvm-config-14 || echo /usr/lib/llvm-14/bin/llvm-config)}"
TVM_NCORES="${TVM_NCORES:-$(( $(nproc) / 2 > 0 ? $(nproc) / 2 : 1 ))}"

[ -f "$TVM_DIR/CMakeLists.txt" ] || { echo "MATCH submodules missing: git submodule update --init --recursive"; exit 1; }
[ -x "$LLVM_CONFIG" ] || { echo "LLVM 14 not found ($LLVM_CONFIG): apt install llvm-14-dev libedit-dev libncurses-dev"; exit 1; }

echo "### [1/2] venv $MATCH_VENV ($($PYTHON --version))"
if [ ! -x "$MATCH_VENV/bin/python" ]; then
    "$PYTHON" -m venv "$MATCH_VENV"
fi
"$MATCH_VENV/bin/pip" install --upgrade pip
"$MATCH_VENV/bin/pip" install -r "$MATCH_DIR/requirements.txt" -r "$ROOT/scripts/match-requirements-extra.txt"

echo "### [2/2] TVM ($TVM_NCORES jobs, LLVM $("$LLVM_CONFIG" --version))"
mkdir -p "$TVM_DIR/build"
cp "$TVM_DIR/cmake/config.cmake" "$TVM_DIR/build/config.cmake"
# config.cmake is the only way to set options (it overrides -D flags): point USE_LLVM at LLVM 14
sed -i "s|^set(USE_LLVM .*)|set(USE_LLVM $LLVM_CONFIG)|" "$TVM_DIR/build/config.cmake"
cmake -S "$TVM_DIR" -B "$TVM_DIR/build" -DCMAKE_BUILD_TYPE=Release
cmake --build "$TVM_DIR/build" -j "$TVM_NCORES"

echo "### MATCH ready: source scripts/match_env.sh"
