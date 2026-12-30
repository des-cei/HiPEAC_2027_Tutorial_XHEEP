"""conv_acc as a MATCH execution module (tasks B2, B3 use this file and cost_model.py).

Memory model seen by MATCH: tensors live in X-HEEP SRAM ("XHEEP_L2", the host memory); for each
offloaded layer MATCH moves tiles into conv_acc's private 32 KiB SRAM ("CONV_ACC_L1") through the
hooks in sw/match_runtime/conv_acc_match.c, runs the accelerator on them and moves the output back.
"""
import os

from match.target.exec_module import ExecModule
from match.target.memory_inst import MemoryInst

from .cost_model import ConvAccCostModel
from .patterns import CONV_ACC_PE, conv_acc_patterns
from .weights import pack_weights

# L1 size MATCH plans with (KiB). The hardware has 32; a smaller value forces MATCH to tile.
CONV_ACC_L1_KB = int(os.environ.get("CONV_ACC_L1_KB") or 32)


class ConvAcc(ExecModule):
    def __init__(self, l1_kb=CONV_ACC_L1_KB):
        super().__init__(name="conv_acc")
        self.l1_kb = l1_kb

    def partitioning_patterns(self):
        return conv_acc_patterns()

    def module_memories(self):
        # TODO(B2): paste handson/snippets/B2_memories.py here, replacing this block (lab guide §B2).
        # It declares where conv_acc's tiles live while it runs.
        return []  # stub: no memory, so MATCH offloads nothing

    def zigzag_optimal_spatial_mapping_def(self, match_node=None, pattern_name="conv2d_u8"):
        # TODO(B2): paste handson/snippets/B2_mapping.py here, replacing this block (lab guide §B2).
        # It tells ZigZag which loop conv_acc's PEs compute in parallel.
        return None  # stub: MATCH falls back to [("K", 1)], no parallelism

    def zigzag_cost_model(self):
        return ConvAccCostModel

    def update_constants(self, match_node=None, pattern_name="conv2d_u8"):
        pack_weights(match_node)

    # ---- C hooks (sw/match_runtime/conv_acc_match.{h,c}) ----
    def include_list(self):
        return ["conv_acc_match"]

    def mem_apis_def(self, memory_apis=None, pattern_name="conv2d_u8"):
        memory_apis.mem_transfer = "conv_acc_match_transfer"
        memory_apis.init_memory["CONV_ACC_L1"] = "conv_acc_match_l1_base"
        return memory_apis

    def comp_apis_def(self, computational_apis=None, pattern_name="conv2d_u8"):
        computational_apis.compute_tile = "conv_acc_match_compute_tile"
        return computational_apis

    def sync_apis_def(self, sync_apis=None, pattern_name="conv2d_u8"):
        # transfers are synchronous (the hook waits for the DMA); computation is waited for
        sync_apis.must_sync_after_computation = True
        sync_apis.wait_tile_computation = "conv_acc_match_wait"
        return sync_apis
