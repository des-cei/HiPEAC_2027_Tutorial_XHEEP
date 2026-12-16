"""X-HEEP as a MATCH target, CPU only (no execution modules).

Every layer is compiled by TVM to plain C for the X-HEEP CPU; MATCH contributes the graph
runtime, the static memory plan and per-layer profiling. The conv_acc target (Part B) is a
*sibling* class, never a subclass: MatchTarget is a per-class singleton.
"""
import os

from match.target.target import MatchTarget
from match.transform.requant import MatchRequantRewriter

from .memory import xheep_host_memories

LIB_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), "lib")


def configure_xheep_host(target):
    """Settings shared by every X-HEEP target (CPU-only and with conv_acc)."""
    target.cpu_type = "riscv_cpu"
    # bare metal: one statically planned arena, no malloc, no external memory
    target.has_external_memory = False
    target.alloc_fn = ""
    target.free_fn = ""
    target.params_off_chip_file = False
    target.fix_io_tensors_in_ext_mem = False
    target.params_data_on_chip_flag = "__attribute__((aligned(4)))"
    # C runtime files copied into the generated code
    target.tvm_runtime_include_path = os.path.join(LIB_DIR, "tvm_runtime.h")
    target.tvm_runtime_src_path = os.path.join(LIB_DIR, "tvm_runtime.c")
    target.crt_config_path = os.path.join(LIB_DIR, "crt_config.h")
    # hooks implemented in sw/match_runtime/xheep_match.c
    target.include_list = ["xheep_match"]
    target.init_funcs = ["xheep_match_init"]
    target.start_get_timestamp_api = "xheep_match_cycles"
    target.end_get_timestamp_api = "xheep_match_cycles"
    target.timestamp_type = "uint32_t"
    target.timestamp_to_ms = ""  # report raw cycles
    target.print_fn = "printf"


class XHeepCpu(MatchTarget):
    def __init__(self):
        super().__init__([], name="xheep")
        configure_xheep_host(self)

    def network_transformations(self, opts):
        # Div(2^n)+Floor -> right_shift: same integer result, and the form conv_acc matches
        return [("requant", MatchRequantRewriter())]

    def host_memories(self):
        return xheep_host_memories()
