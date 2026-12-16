#!/usr/bin/env python3
"""Unit tests for the conv_acc C reference model.

Golden reference = TVM executing the exact relay chain MATCH offloads to conv_acc:
    conv2d(NCHW/OIHW, 3x3, stride 1, out int32) -> multiply -> add -> right_shift -> clip -> cast
so passing here means "model == what the CPU-only MATCH flow computes", bit for bit.
Also checks the register interface (W1C status, IRQ, errors, ID, cycles formula).

Run inside the MATCH env:  source scripts/match_env.sh && python3 hw/ip/conv_acc/model/test_conv_acc_model.py
"""
import ctypes
import os
import subprocess
import sys
import tempfile

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
SW = os.path.join(HERE, "..", "sw")
L1_SIZE = 32 * 1024

# Register offsets (must match conv_acc_regs.h)
CTRL, STATUS, SRC, WGT, DST, SCALE, BIAS = 0x00, 0x04, 0x08, 0x0C, 0x10, 0x14, 0x18
DIM_HW, DIM_CK, PAD, SHIFT, CLIP_MIN, CLIP_MAX, FLAGS, CYCLES, ID = (
    0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C)


class Regs(ctypes.Structure):
    _fields_ = [(n, ctypes.c_uint32) for n in (
        "ctrl", "status", "src", "wgt", "dst", "scale", "bias", "dim_hw", "dim_ck",
        "pad", "shift", "clip_min", "clip_max", "flags", "cycles")]


def build_lib(tmp):
    so = os.path.join(tmp, "libconv_acc_model.so")
    subprocess.run(["cc", "-O2", "-Wall", "-Wextra", "-Werror", "-shared", "-fPIC", "-I", SW,
                    os.path.join(HERE, "conv_acc_model.c"), "-o", so], check=True)
    lib = ctypes.CDLL(so)
    lib.conv_acc_model_write.argtypes = [ctypes.POINTER(Regs), ctypes.c_void_p, ctypes.c_uint32, ctypes.c_uint32]
    lib.conv_acc_model_read.argtypes = [ctypes.POINTER(Regs), ctypes.c_uint32]
    lib.conv_acc_model_read.restype = ctypes.c_uint32
    lib.conv_acc_model_irq.argtypes = [ctypes.POINTER(Regs)]
    lib.conv_acc_model_cycles.restype = ctypes.c_uint32
    lib.conv_acc_model_cycles.argtypes = [ctypes.c_uint32] * 4
    lib.conv_acc_pack_weights.argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.c_uint32, ctypes.c_uint32]
    return lib


def tvm_reference(x, w, scale, bias, shift, cmin, cmax, pad, out_dtype):
    import tvm
    from tvm import relay
    pt, pb, pl, pr = pad
    K = w.shape[0]
    xv = relay.var("x", shape=x.shape, dtype=str(x.dtype))
    y = relay.nn.conv2d(xv, relay.const(w), kernel_size=(3, 3), padding=(pt, pl, pb, pr),
                        channels=K, out_dtype="int32")
    y = relay.multiply(y, relay.const(scale.reshape(1, K, 1, 1)))
    y = relay.add(y, relay.const(bias.reshape(1, K, 1, 1)))
    y = relay.right_shift(y, relay.const(np.int32(shift)))
    y = relay.clip(y, cmin, cmax)
    y = relay.cast(y, out_dtype)
    mod = tvm.IRModule.from_expr(relay.Function([xv], y))
    # Unoptimized interpreter: runs the ops exactly as written (the opt_level=3 x86 build
    # legalizes uint8 x int8 conv2d and fails type inference in this TVM version).
    return relay.create_executor("debug", mod=mod, target="llvm").evaluate()(x).numpy()


class Model:
    def __init__(self, lib):
        self.lib = lib
        self.regs = Regs()
        self.l1 = (ctypes.c_uint8 * L1_SIZE)()

    def wr(self, off, val):
        self.lib.conv_acc_model_write(ctypes.byref(self.regs), self.l1, off, val & 0xFFFFFFFF)

    def rd(self, off):
        return self.lib.conv_acc_model_read(ctypes.byref(self.regs), off)

    def put(self, addr, arr):
        b = np.ascontiguousarray(arr).tobytes()
        ctypes.memmove(ctypes.addressof(self.l1) + addr, b, len(b))

    def get(self, addr, n, dtype):
        return np.frombuffer(bytes(self.l1[addr:addr + n * np.dtype(dtype).itemsize]), dtype=dtype).copy()


def run_case(lib, rng, C, H, W, K, pad, signed, shift, cmin, cmax, big=False):
    in_dt = np.int8 if signed else np.uint8
    out_dt = "int8" if cmin < 0 else "uint8"
    x = rng.integers(np.iinfo(in_dt).min, np.iinfo(in_dt).max + 1, size=(1, C, H, W)).astype(in_dt)
    w = rng.integers(-128, 128, size=(K, C, 3, 3)).astype(np.int8)
    if big:  # force int32 wrap-around in multiply/add
        scale = rng.integers(-2**31, 2**31, size=K, dtype=np.int64).astype(np.int32)
        bias = rng.integers(-2**31, 2**31, size=K, dtype=np.int64).astype(np.int32)
    else:
        scale = rng.integers(1, 2**14, size=K).astype(np.int32)
        bias = rng.integers(-2**20, 2**20, size=K).astype(np.int32)
    ref = tvm_reference(x, w, scale, bias, shift, cmin, cmax, pad, out_dt)

    G = (K + 3) // 4
    packed = np.zeros(G * C * 9 * 4, dtype=np.int8)
    lib.conv_acc_pack_weights(packed.ctypes.data, np.ascontiguousarray(w).ctypes.data, C, K)
    OH, OW = ref.shape[2], ref.shape[3]
    # place tensors in L1 (odd offsets for byte tensors on purpose)
    src = 1
    wgt = (src + C * H * W + 3) & ~3
    sc = wgt + packed.size
    bi = sc + 4 * K
    dst = bi + 4 * K + 1
    assert dst + K * OH * OW <= L1_SIZE, "case does not fit in L1"
    m = Model(lib)
    m.put(src, x)
    m.put(wgt, packed)
    m.put(sc, scale)
    m.put(bi, bias)
    for off, v in ((SRC, src), (WGT, wgt), (DST, dst), (SCALE, sc), (BIAS, bi),
                   (DIM_HW, H | (W << 16)), (DIM_CK, C | (K << 16)),
                   (PAD, pad[0] | pad[1] << 1 | pad[2] << 2 | pad[3] << 3),
                   (SHIFT, shift), (CLIP_MIN, cmin), (CLIP_MAX, cmax), (FLAGS, int(signed))):
        m.wr(off, v)
    m.wr(CTRL, 1)
    st = m.rd(STATUS)
    assert st & 2 and not st & 4, f"STATUS={st:#x}"
    got = m.get(dst, K * OH * OW, out_dt).reshape(1, K, OH, OW)
    if not np.array_equal(got, ref):
        idx = np.argwhere(got != ref)[0]
        raise AssertionError(f"mismatch at {tuple(idx)}: model {got[tuple(idx)]} tvm {ref[tuple(idx)]} "
                             f"({int((got != ref).sum())} of {ref.size} differ)")
    exp_cycles = lib.conv_acc_model_cycles(OH, OW, C, K)
    assert m.rd(CYCLES) == exp_cycles
    return OH, OW, exp_cycles


def test_registers(lib):
    m = Model(lib)
    assert m.rd(ID) == 0xCA0C0001
    m.wr(CYCLES, 123)
    assert m.rd(CYCLES) == 0, "CYCLES must be read-only"
    # invalid config (C=0) -> DONE|ERR immediately
    m.wr(CTRL, 0b11)  # START + IRQ_EN
    assert m.rd(STATUS) == 0b110, f"{m.rd(STATUS):#x}"
    assert lib.conv_acc_model_irq(ctypes.byref(m.regs)) == 1
    assert m.rd(CTRL) == 0b10, "START must read 0"
    m.wr(STATUS, 0b010)  # W1C DONE
    assert m.rd(STATUS) == 0b100 and lib.conv_acc_model_irq(ctypes.byref(m.regs)) == 0
    m.wr(STATUS, 0b100)
    assert m.rd(STATUS) == 0
    # misaligned weights -> ERR
    m.wr(DIM_HW, 3 | 3 << 16); m.wr(DIM_CK, 1 | 1 << 16); m.wr(WGT, 2)
    m.wr(CTRL, 1)
    assert m.rd(STATUS) & 0b100


def main():
    rng = np.random.default_rng(2027)
    with tempfile.TemporaryDirectory() as tmp:
        lib = build_lib(tmp)
        test_registers(lib)
        print("registers: OK")
        cases = [
            # C, H, W, K, (pt,pb,pl,pr), signed, shift, cmin, cmax, big
            (1, 3, 3, 1, (0, 0, 0, 0), False, 0, 0, 255, False),       # single output pixel
            (3, 8, 8, 4, (1, 1, 1, 1), False, 12, 0, 255, False),      # "same" padding, ReLU+uint8
            (5, 7, 6, 6, (1, 1, 1, 1), False, 10, 0, 255, False),      # K not multiple of 4
            (4, 9, 5, 7, (1, 0, 0, 1), True, 9, -128, 127, False),     # asymmetric pad, int8 in/out
            (2, 6, 6, 3, (0, 1, 1, 0), True, 0, -128, 127, False),     # shift 0
            (8, 10, 10, 8, (1, 1, 1, 1), False, 31, 0, 255, True),     # int32 wrap + max shift
            (16, 12, 12, 16, (1, 1, 1, 1), False, 14, 0, 255, False),  # tutorial-sized layer
        ]
        for i, c in enumerate(cases):
            OH, OW, cyc = run_case(lib, rng, *c)
            print(f"case {i}: C={c[0]} H={c[1]} W={c[2]} K={c[3]} pad={c[4]} -> {OH}x{OW}, {cyc} cycles: OK")
        for i in range(20):  # random cases
            C, K = int(rng.integers(1, 9)), int(rng.integers(1, 13))
            H, W = int(rng.integers(1, 12)), int(rng.integers(1, 12))
            pad = tuple(int(v) for v in rng.integers(0, 2, size=4))
            if H + pad[0] + pad[1] < 3 or W + pad[2] + pad[3] < 3:
                continue
            signed = bool(rng.integers(0, 2))
            cmin, cmax = (-128, 127) if rng.integers(0, 2) else (0, 255)
            run_case(lib, rng, C, H, W, K, pad, signed, int(rng.integers(0, 32)), cmin, cmax,
                     big=bool(rng.integers(0, 2)))
        print("random cases: OK")
    print("✅ conv_acc C model == TVM reference (bit exact)")


if __name__ == "__main__":
    sys.exit(main())
