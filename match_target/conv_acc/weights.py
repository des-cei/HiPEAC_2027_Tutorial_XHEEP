"""Compile-time weight repacking for conv_acc (spec §3: packed weights).

conv_acc reads weights as [G][C][9][4]: groups of 4 output channels (one per PE), then input
channel, then the 9 kernel taps, then the 4 PEs. With K a multiple of 4 this has exactly the size
of OIHW, and a tile of whole groups of K with all C is contiguous in both layouts, so MATCH's
OIHW tile offsets stay valid.
"""
import os

import numpy as np

from .patterns import CONV_ACC_PE

DEBUG = bool(os.environ.get("CONV_ACC_DEBUG"))


def pack_oihw(w):
    k, c, fy, fx = w.shape
    assert (fy, fx) == (3, 3) and k % CONV_ACC_PE == 0, w.shape
    # (G, 4, C, 9) -> (G, C, 9, 4)
    return np.ascontiguousarray(
        w.reshape(k // CONV_ACC_PE, CONV_ACC_PE, c, 9).transpose(0, 2, 3, 1)).reshape(k, c, fy, fx)


def pack_weights(match_node):
    for t in match_node.const_tensors.values():
        if DEBUG:
            print(f"[conv_acc] const {t.name}: layout={t.layout} shape={t.data.shape} "
                  f"dtype={t.data.dtype} dims={[d.name for d in t.dims]}")
        if t.data.ndim == 4 and t.data.shape[2:] == (3, 3) and t.layout in ("OIHW", "NCHW", ""):
            t.data = pack_oihw(t.data)
            t.layout = "CONV_ACC_PACKED"
