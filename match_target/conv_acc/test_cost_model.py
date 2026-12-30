#!/usr/bin/env python3
"""Does the conv_acc cost model give the cycles measured on heepmatch? (python3 -m match_target.conv_acc.test_cost_model)

Feeds the two cost functions the tiles ZigZag really evaluates for the tiny CNN (taken from a real compile,
30 Dec 2026) and compares with:
  * one conv_acc run: 870 launch cycles + the accelerator cycles measured in Verilator (conv_acc run log);
  * one tile transfer: the X-HEEP DMA model of dma_cycles() (fitted on the measured DMA counters).
A wrong cost model still compiles and still gives the right output (only the schedule changes),
so this test checks the functions themselves.
"""
import inspect
import sys
from types import SimpleNamespace

from .cost_model import CONV_ACC_LAUNCH_CYCLES, ConvAccCostModel

DIMS = {"O": ["B", "K", "OY", "OX"], "W": ["K", "C", "FY", "FX"], "I": ["B", "C", "IY", "IX"]}

# (description, sizes per operand and dim as [L1 tile, whole tensor], measured accelerator cycles of one run,
#  expected transfer cycles per operand)
CASES = [
    ("conv2 whole layer (32 KiB): C=8 16x16 K=16",
     {"O": {"B": [1, 1], "K": [16, 16], "OY": [16, 16], "OX": [16, 16]},
      "W": {"K": [16, 16], "C": [8, 8], "FY": [3, 3], "FX": [3, 3]},
      "I": {"B": [1, 1], "C": [8, 8], "IY": [16, 16], "IX": [16, 16]}},
     77826, {"O": 1184, "W": 448, "I": 672}),
    ("conv2 tile (4 KiB): C=8, 6 input rows, K=8",
     {"O": {"B": [1, 1], "K": [8, 16], "OY": [4, 16], "OX": [16, 16]},
      "W": {"K": [8, 16], "C": [8, 8], "FY": [3, 3], "FX": [3, 3]},
      "I": {"B": [1, 1], "C": [8, 8], "IY": [6, 16], "IX": [16, 16]}},
     9730, {"O": 288, "W": 304, "I": 352}),
    ("conv1 tile (4 KiB): C=1, 4 output columns, K=8",
     {"O": {"B": [1, 1], "K": [8, 8], "OY": [16, 16], "OX": [4, 16]},
      "W": {"K": [8, 8], "C": [1, 1], "FY": [3, 3], "FX": [3, 3]},
      "I": {"B": [1, 1], "C": [1, 1], "IY": [16, 16], "IX": [6, 16]}},
     1666, {"O": 1408, "W": 178, "I": 256}),
]

results = []  # (ok, description, hint)


def model(sizes):
    """A ConvAccCostModel with only what the two functions read (ZigZag fills these in a real compile)."""
    m = ConvAccCostModel.__new__(ConvAccCostModel)
    m.operands = ["O", "W", "I"]
    m.precision = {"O": 8, "W": 8, "I": 8}
    m.layer = SimpleNamespace(operand_dimensionality_order=DIMS)
    m.size_per_mem_level = sizes
    return m


def is_stub(method):
    return "super()" in inspect.getsource(method)


def check_compute(desc, sizes, measured):
    want = CONV_ACC_LAUNCH_CYCLES + measured
    if is_stub(ConvAccCostModel.def_innermost_loops_cost):
        results.append((False, f"one run, {desc}: still the stub", "paste handson/snippets/B3_compute.py"))
        return
    got = model(sizes).def_innermost_loops_cost()
    o, w = sizes["O"], sizes["W"]
    k, oy, ox, c = o["K"][0], o["OY"][0], o["OX"][0], w["C"][0]
    hint = ("OY, OX and K come from the output tile (\"O\"), C from the weight tile (\"W\"); "
            "formula on the conv_acc card: OH*OW*ceil(K/4)*(9C+4) + 2, plus the launch")
    if got == measured:
        hint = "add CONV_ACC_LAUNCH_CYCLES: every run also costs the CPU writing registers and the interrupt"
    elif got == CONV_ACC_LAUNCH_CYCLES + oy * ox * k * (9 * c + 4) + 2:
        hint = "the 4 PEs compute 4 output channels at once: ceil(k / CONV_ACC_PE), not k"
    results.append((got == want, f"one run, {desc}: {got} cycles (want {CONV_ACC_LAUNCH_CYCLES} launch "
                                 f"+ {measured} measured = {want})", hint))


def check_transfer(desc, sizes, want):
    if is_stub(ConvAccCostModel.def_transfer_cost):
        results.append((False, f"tile transfers, {desc}: still the stub", "paste handson/snippets/B3_transfer.py"))
        return
    got = model(sizes).def_transfer_cost()
    ok = isinstance(got, dict) and all(got.get(op) == v for op, v in want.items())
    hint = ("tile = level 0 (L1), whole tensor = last level (L2), each in the operand's own dim order; "
            "bytes per element = precision // 8")
    if not isinstance(got, dict):
        hint = "return the dict: one cost per operand, {\"I\": ..., \"W\": ..., \"O\": ...}"
    results.append((ok, f"tile transfers, {desc}: {got} (want {want})", hint))


def main():
    for desc, sizes, measured, transfers in CASES:
        check_compute(desc, sizes, measured)
        check_transfer(desc, sizes, transfers)
    print("conv_acc cost model checks:")
    for ok, what, hint in results:
        print(f"{'OK  ' if ok else 'FAIL'} {what}")
        if not ok:
            print(f"     hint: {hint}")
    return 0 if all(ok for ok, _, _ in results) else 1


if __name__ == "__main__":
    sys.exit(main())
