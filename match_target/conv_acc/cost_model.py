"""ZigZag cost model for conv_acc (task B3).

MATCH/ZigZag call it for every candidate schedule of an offloaded layer. It returns
  * def_transfer_cost: cycles to move one tile of each operand (I input, W weights, O output)
    between XHEEP_L2 and CONV_ACC_L1, and
  * def_innermost_loops_cost: cycles of one innermost iteration = one conv_acc run on the tiles in L1,
and def_overall_execution combines them (transfers and runs do not overlap: the hooks block).

Constants measured on heepmatch in Verilator with the counters in sw/match_runtime/conv_acc_match.c
(docs/results.md): DMA ~158 cycles per transaction + 1 cycle per data unit; one conv_acc launch
~870 cycles over the accelerator's own CYCLES.
"""
import os
from math import ceil, prod

from match.cost_model.zigzag import ZigZagMatchCostModel

from .patterns import CONV_ACC_PE

DEBUG = bool(os.environ.get("CONV_ACC_DEBUG"))

# X-HEEP DMA as driven by conv_acc_match_transfer(): one transaction per 2D block of rows
DMA_CYCLES_PER_TRANSACTION = 160
DMA_CYCLES_PER_UNIT = 1          # a unit is a word, or a byte when rows are not word aligned
# conv_acc (spec §4): CYCLES = OH*OW*ceil(K/4)*(9*C + 4) + T_START + T_END
CONV_ACC_T_FIXED = 2
CONV_ACC_LAUNCH_CYCLES = 870     # write the registers, start, sleep until the done interrupt
# generated C around each tile (loop and pointer bookkeeping) and around each layer
MATCH_CYCLES_PER_TILE = 1500
MATCH_CYCLES_PER_LAYER = 400


def dma_cycles(tile, full, elem_bytes):
    """Cost of copying a tile (sizes per dim, outermost first) out of a tensor of size `full`,
    the way conv_acc_match_transfer() does it: inner dims that are whole form one row, the next
    dim gives the rows of a 2D transaction, every outer dim multiplies the transactions."""
    inner = len(tile) - 1
    row = tile[inner] * elem_bytes
    while inner > 0 and tile[inner] == full[inner]:
        inner -= 1
        row *= tile[inner]
    transactions = prod(tile[:max(inner - 1, 0)])
    stride = prod(full[inner:]) * elem_bytes
    aligned = row % 4 == 0 and (inner == 0 or stride % 4 == 0)
    units = prod(tile) * elem_bytes // (4 if aligned else 1)
    return transactions * DMA_CYCLES_PER_TRANSACTION + units * DMA_CYCLES_PER_UNIT


class ConvAccCostModel(ZigZagMatchCostModel):
    def tile(self, operand, dim):
        """Size of loop dimension `dim` of `operand` in the tile held in L1 (level 0)."""
        return self.size_per_mem_level[operand][dim][0]

    def adjust_temporal_mapping(self, temporal_mapping_dict, operand_list, layer):
        """conv_acc reads dense tensors (no stride registers), so one run must find exactly its own
        input, weight and output tiles in L1. Keep the same innermost loops in L1 for every operand
        (the default only does this for the output): every tile is then loaded for its own run.
        C, FY and FX must stay inside L1 for every operand (conv_acc does not accumulate partial sums).
        """
        n = min(len(temporal_mapping_dict[op][0]) for op in operand_list)
        for op in operand_list:
            temporal_mapping_dict[op][1] = temporal_mapping_dict[op][0][n:] + temporal_mapping_dict[op][1]
            temporal_mapping_dict[op][0] = temporal_mapping_dict[op][0][:n]
        unordered = layer.layer_attrs["unordered_loops"]
        valid = all(lp[0] not in unordered for op in operand_list
                    for level in temporal_mapping_dict[op][1:] for lp in level)
        return temporal_mapping_dict, valid

    def def_transfer_cost(self):
        # DMA cycles to move one tile of each operand between XHEEP_L2 and CONV_ACC_L1
        cost = {}
        for op in self.operands:  # "I" input, "W" weights, "O" output
            dims = self.layer.operand_dimensionality_order[op]  # this operand's dims, outermost first
            levels = self.size_per_mem_level[op]  # size of each dim per memory level: [L1, L2]
            tile = [levels[d][0] for d in dims]   # the tile in CONV_ACC_L1
            full = [levels[d][-1] for d in dims]  # the whole tensor in XHEEP_L2
            cost[op] = dma_cycles(tile, full, self.precision[op] // 8)
        return cost

    def def_innermost_loops_cost(self):
        # one conv_acc run on the tiles in L1: the card's formula + the CPU's launch cost
        k, oy, ox = self.tile("O", "K"), self.tile("O", "OY"), self.tile("O", "OX")
        c = self.tile("W", "C")
        accel = oy * ox * ceil(k / CONV_ACC_PE) * (9 * c + 4) + CONV_ACC_T_FIXED
        return CONV_ACC_LAUNCH_CYCLES + accel

    def def_overall_execution(self):
        # the hooks block: nothing overlaps. Each operand is loaded once per tile of its own
        # (outermost_loop_iters), the output stored once per run.
        loads = sum(self.transfer_costs[op] * self.outermost_loop_iters[op] for op in self.input_operands)
        stores = self.transfer_costs["O"] * self.computational_iters
        # scale and bias (int32 per output channel) are loaded once per layer, whole
        scale_bias = 2 * (DMA_CYCLES_PER_TRANSACTION + self.loop_sizes["K"] * DMA_CYCLES_PER_UNIT)
        self.match_overall_latency = (MATCH_CYCLES_PER_LAYER + scale_bias + loads + stores
                                      + self.computational_iters * (MATCH_CYCLES_PER_TILE
                                                                    + self.innermost_loops_cost_per_it))
        if DEBUG:
            tiles = {op: {d: self.tile(op, d) for d in self.size_per_mem_level[op]} for op in self.operands}
            print(f"[conv_acc cost] tiles {tiles} -> transfers {self.transfer_costs}, "
                  f"run {self.innermost_loops_cost_per_it}, layer {self.match_overall_latency}")
