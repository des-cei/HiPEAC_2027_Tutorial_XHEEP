#!/usr/bin/env python3
"""What the conv_acc ExecModule tells MATCH about the hardware (python3 -m match_target.conv_acc.test_module).

Checks module_memories() (where tiles live during a conv_acc run) and the spatial mapping (which loop
the PEs unroll) against the conv_acc card. A wrong answer here still compiles and usually still gives
the right output, only a different schedule, so this test is what catches it.
"""
import sys

from match.target.memory_inst import MemoryInst

from .module import ConvAcc
from .patterns import CONV_ACC_PE

results = []  # (ok, description, hint)


def check(ok, what, hint):
    results.append((bool(ok), what, hint))
    return bool(ok)


def check_memories(l1_kb, size_only=False):
    mems = ConvAcc(l1_kb=l1_kb).module_memories()
    if not check(isinstance(mems, list) and all(isinstance(m, MemoryInst) for m in mems),
                 f"module_memories() returns a list of MemoryInst (l1_kb={l1_kb})",
                 "return a list: [MemoryInst(...)]"):
        return
    if not check(len(mems) == 1, f"one memory of conv_acc's own (l1_kb={l1_kb}, got {len(mems)})",
                 "the list is empty: without conv_acc's private SRAM MATCH has nowhere to put the tiles "
                 "and offloads nothing" if not mems else
                 "list only conv_acc's private SRAM; XHEEP_L2 is the host memory, the target declares it"):
        return
    m = mems[0]
    check(m.k_bytes == l1_kb, f"its size is self.l1_kb = {l1_kb} KiB (got k_bytes={m.k_bytes})",
          "k_bytes is in KiB" if m.k_bytes == l1_kb * 1024 else
          "use self.l1_kb, not a number: B4 reruns MATCH with CONV_ACC_L1_KB=4")
    if size_only:
        return
    check(m.name == "CONV_ACC_L1", f"its name is CONV_ACC_L1 (got {m.name!r})",
          "the C runtime looks the memory up by name: see mem_apis_def, init_memory[\"CONV_ACC_L1\"]")
    check(m.sw_controlled, "it is software controlled (sw_controlled=True)",
          "conv_acc's L1 is a scratchpad the DMA fills under software control, not a cache")


def check_spatial_mapping():
    sm = ConvAcc().zigzag_optimal_spatial_mapping_def(pattern_name="conv2d_u8")
    if not check(isinstance(sm, list) and all(isinstance(t, tuple) and len(t) == 2 for t in sm),
                 f"spatial mapping is a list of (loop, size) tuples (got {sm!r})",
                 "return a list of tuples, e.g. [(\"OY\", 2)]"):
        return
    check(len(sm) == 1, f"one loop unrolled (got {len(sm)})", "conv_acc's PEs form a single row: one tuple")
    if not sm:
        return
    loop, size = sm[0]
    check(loop == "K", f"the PEs unroll K (got {loop!r})",
          "each PE computes a different output channel (conv_acc card §B0)")
    check(size == CONV_ACC_PE, f"{CONV_ACC_PE} PEs (got {size!r})", "use CONV_ACC_PE, the number of PEs")


def main():
    check_memories(32)
    check_memories(4, size_only=True)
    check_spatial_mapping()
    print("conv_acc module checks:")
    for ok, what, hint in results:
        print(f"{'OK  ' if ok else 'FAIL'} {what}")
        if not ok:
            print(f"     hint: {hint}")
    return 0 if all(ok for ok, _, _ in results) else 1


if __name__ == "__main__":
    sys.exit(main())
