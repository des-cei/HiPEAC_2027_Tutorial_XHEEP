"""How the X-HEEP memory map is presented to MATCH.

MATCH does not need the SoC to physically have "L1" and "L2": it needs an abstract memory
hierarchy that says where tensors live. For the CPU-only target there is a single level, the
X-HEEP SRAM the CPU works in (MATCH's "host memory").

heepmatch SRAM (config/mcu-gen-config.py): 6 x 32 KiB + 4 x 16 KiB interleaved = 256 KiB,
code in the first 96 KiB, data (weights, activations, stack, heap) in the remaining 160 KiB.
"""
from match.target.memory_inst import MemoryInst

# Data part of the X-HEEP SRAM available to MATCH's tensors (KiB; MemoryInst.k_bytes is in KiB).
# Keep some margin below the 160 KiB data section for stack, heap and runtime globals.
XHEEP_L2_KB = 128


def xheep_host_memories():
    return [
        MemoryInst(name="XHEEP_L2", k_bytes=XHEEP_L2_KB),
    ]
