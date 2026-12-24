# Source this file to use MATCH from the submodule (equivalent of MATCH's sourceme.sh).
#   source scripts/match_env.sh
_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
export MATCH_VENV="${MATCH_VENV:-$_root/build/match-venv}"
export MATCH_DIR="${MATCH_DIR:-$_root/third_party/match}"   # /opt/match/src in the Docker image
export TVM_HOME="$MATCH_DIR/match-tvm"
export PYTHONPATH="$_root:$MATCH_DIR:$TVM_HOME/python:$MATCH_DIR/zigzag${PYTHONPATH:+:$PYTHONPATH}"
export PATH="$MATCH_VENV/bin:$PATH"
unset _root
