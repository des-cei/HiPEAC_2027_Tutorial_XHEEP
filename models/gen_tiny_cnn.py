#!/usr/bin/env python3
"""Generate the tutorial's tiny integerized int8 CNN (ONNX) plus golden input/output.

Format = MATCH's integerized ONNX (same as third_party/match/examples/targets/carfield/model):
opset 10, uint8 activations, int8 weights, and per conv layer
    Conv -> Cast(int32, named FAKE_CAST_TVM_OUT_DTYPE) -> Mul(scale) -> Add(bias)
         -> Div(2^SHIFT) -> Floor -> Clip(0,255) -> Cast(uint8)
MATCH folds the fake cast into conv2d(out_dtype=int32) and rewrites Div+Floor into right_shift,
which is exactly what conv_acc computes (hw/ip/conv_acc/doc/spec.md).

Network (default --hw 16):
    in  uint8 [1,1,H,W]
    conv1 3x3 pad1  1->8   + requant/ReLU
    conv2 3x3 pad1  8->16  + requant/ReLU, maxpool 2x2
    conv3 3x3 pad1 16->16  + requant/ReLU, maxpool 2x2
    flatten, MatMul(int8) -> Cast(int32) -> Add(bias)   -> out int32 [1,10]

Weights are synthetic (seeded), scales are calibrated so activations use the uint8 range: the
tutorial is about the compiler/SoC flow, not accuracy.

Golden output = independent NumPy integer reference; it is cross-checked against TVM running the
ONNX file (--check-tvm, needs `source scripts/match_env.sh`).
"""
import argparse
import os
import sys

import numpy as np
import onnx
from onnx import TensorProto, helper, numpy_helper

SHIFT = 16
SEED = 2027
LAYERS = [  # (name, cin, cout, maxpool after)
    ("conv1", 1, 8, False),
    ("conv2", 8, 16, True),
    ("conv3", 16, 16, True),
]
NUM_CLASSES = 10


# ---------------------------------------------------------------- integer reference (NumPy)
def conv3x3_int32(x, w):
    """x uint8 [C,H,W], w int8 [K,C,3,3], pad 1, stride 1 -> int32 [K,H,W]."""
    C, H, W = x.shape
    xp = np.zeros((C, H + 2, W + 2), dtype=np.int64)
    xp[:, 1:-1, 1:-1] = x
    out = np.zeros((w.shape[0], H, W), dtype=np.int64)
    for fy in range(3):
        for fx in range(3):
            patch = xp[:, fy:fy + H, fx:fx + W]  # [C,H,W]
            out += np.einsum("kc,chw->khw", w[:, :, fy, fx].astype(np.int64), patch)
    return wrap32(out)


def wrap32(v):
    return ((np.asarray(v, dtype=np.int64) + 2**31) % 2**32 - 2**31).astype(np.int64)


def requant(acc, scale, bias):
    """int32 chain: *scale +bias, floor(/2^SHIFT), clip 0..255 (int32 wrap like TVM)."""
    t = wrap32(acc * scale[:, None, None])
    t = wrap32(t + bias[:, None, None])
    t = np.floor_divide(t, 2**SHIFT)
    return np.clip(t, 0, 255).astype(np.uint8)


def maxpool2(x):
    C, H, W = x.shape
    return x[:, :H // 2 * 2, :W // 2 * 2].reshape(C, H // 2, 2, W // 2, 2).max(axis=(2, 4))


def reference(x, params, collect=None):
    a = x[0]
    for name, _, _, pool in LAYERS:
        acc = conv3x3_int32(a, params[name + "_w"])
        if collect is not None:
            collect.setdefault(name, []).append(acc)
        a = requant(acc, params[name + "_scale"], params[name + "_bias"]) if name + "_scale" in params else None
        if a is None:
            return None
        if pool:
            a = maxpool2(a)
    flat = a.reshape(-1).astype(np.int64)
    out = wrap32(flat @ params["fc_w"].astype(np.int64))
    return wrap32(out + params["fc_bias"]).astype(np.int32)[None, :]


# ---------------------------------------------------------------- parameters
def make_input(rng, hw, n=1):
    """Smooth synthetic 'images' (blobs + gradient + noise), uint8."""
    yy, xx = np.mgrid[0:hw, 0:hw] / hw
    imgs = []
    for _ in range(n):
        img = 60 * (xx * rng.uniform(-1, 1) + yy * rng.uniform(-1, 1))
        for _ in range(3):
            cy, cx, r = rng.uniform(0, 1, 2).tolist() + [rng.uniform(0.1, 0.3)]
            img += rng.uniform(80, 200) * np.exp(-((yy - cy) ** 2 + (xx - cx) ** 2) / (2 * r * r))
        img += rng.normal(0, 8, img.shape)
        imgs.append(np.clip(img, 0, 255).astype(np.uint8)[None, None])
    return np.concatenate(imgs)


def make_params(hw):
    rng = np.random.default_rng(SEED)
    params = {}
    for name, cin, cout, _ in LAYERS:
        params[name + "_w"] = rng.integers(-64, 65, size=(cout, cin, 3, 3)).astype(np.int8)
    calib = make_input(rng, hw, n=16)
    # calibrate layer by layer: scale so that the 99th percentile of positive acc maps to ~180
    for name, _, cout, _ in LAYERS:
        accs = {}
        for i in range(calib.shape[0]):
            reference(calib[i:i + 1], params, collect=accs)
        acc = np.stack([a for a in accs[name]])  # [N,K,H,W]
        p = np.percentile(np.abs(acc).transpose(1, 0, 2, 3).reshape(cout, -1), 99, axis=1)
        p = np.maximum(p, 1)
        scale = np.maximum(1, np.round(180 * 2**SHIFT / p)).astype(np.int64)
        bias_acc = rng.uniform(-0.2, 0.3, size=cout) * p
        bias = np.round(bias_acc * scale).astype(np.int64)
        assert np.abs(acc.max() * scale.max()) + np.abs(bias).max() < 2**31, f"{name}: int32 overflow"
        params[name + "_scale"] = scale.astype(np.int32)
        params[name + "_bias"] = bias.astype(np.int32)
    feat = LAYERS[-1][2] * (hw // 4) ** 2
    params["fc_w"] = rng.integers(-64, 65, size=(feat, NUM_CLASSES)).astype(np.int8)
    params["fc_bias"] = rng.integers(-2000, 2000, size=NUM_CLASSES).astype(np.int32)
    return params, rng


# ---------------------------------------------------------------- ONNX
def build_onnx(params, hw):
    nodes, inits = [], []
    cnt = [0]

    def nm(base):
        cnt[0] += 1
        return f"{base}_{cnt[0]}"

    def const(base, arr):
        # Constants as Constant nodes, like the PyTorch exports MATCH is tested with
        out = nm(base)
        nodes.append(helper.make_node("Constant", [], [out], value=numpy_helper.from_array(np.asarray(arr), out)))
        return out

    x = "input"
    for name, cin, cout, pool in LAYERS:
        w = params[name + "_w"]
        inits.append(numpy_helper.from_array(w, name + ".weight"))
        y = nm(name)
        nodes.append(helper.make_node("Conv", [x, name + ".weight"], [y], name=name, kernel_shape=[3, 3],
                                      pads=[1, 1, 1, 1], strides=[1, 1], dilations=[1, 1], group=1))
        c = nm("acc")
        nodes.append(helper.make_node("Cast", [y], [c], to=TensorProto.INT32, name="FAKE_CAST_TVM_OUT_DTYPE"))
        m = nm("mul")
        nodes.append(helper.make_node("Mul", [c, const("scale", params[name + "_scale"].reshape(1, cout, 1, 1))], [m]))
        a = nm("add")
        nodes.append(helper.make_node("Add", [m, const("bias", params[name + "_bias"].reshape(1, cout, 1, 1))], [a]))
        d = nm("div")
        nodes.append(helper.make_node("Div", [a, const("div", np.array(2**SHIFT, dtype=np.int32))], [d]))
        f = nm("floor")
        nodes.append(helper.make_node("Floor", [d], [f]))
        cl = nm("clip")
        nodes.append(helper.make_node("Clip", [f], [cl], min=0.0, max=255.0))
        x = nm("act")
        nodes.append(helper.make_node("Cast", [cl], [x], to=TensorProto.UINT8))
        if pool:
            p = nm("pool")
            nodes.append(helper.make_node("MaxPool", [x], [p], kernel_shape=[2, 2], strides=[2, 2], pads=[0, 0, 0, 0]))
            x = p
    fl = nm("flatten")
    nodes.append(helper.make_node("Flatten", [x], [fl], axis=1))
    inits.append(numpy_helper.from_array(params["fc_w"], "fc.weight"))
    mm = nm("fc")
    nodes.append(helper.make_node("MatMul", [fl, "fc.weight"], [mm], name="fc"))
    mc = nm("fc_acc")
    nodes.append(helper.make_node("Cast", [mm], [mc], to=TensorProto.INT32, name="FAKE_CAST_TVM_OUT_DTYPE"))
    nodes.append(helper.make_node("Add", [mc, const("fc_bias", params["fc_bias"].reshape(1, NUM_CLASSES))], ["output"]))

    graph = helper.make_graph(
        nodes, "tiny_cnn",
        [helper.make_tensor_value_info("input", TensorProto.UINT8, [1, 1, hw, hw])],
        [helper.make_tensor_value_info("output", TensorProto.INT32, [1, NUM_CLASSES])],
        initializer=inits)
    model = helper.make_model(graph, producer_name="heepmatch-tutorial", opset_imports=[helper.make_opsetid("", 10)])
    model.ir_version = 6
    return model


def tvm_run(onnx_path, x):
    import tvm
    from tvm import relay
    model = onnx.load(onnx_path)
    mod, params = relay.frontend.from_onnx(model, shape={"input": x.shape}, dtype={"input": "uint8"})
    # Same fix MATCH applies when partitioning: fold Cast(FAKE_CAST_TVM_OUT_DTYPE) into the
    # conv2d/dense out_dtype (int32 accumulation instead of uint8 overflow).
    from match.transform.cast import MatchRemoveFakeOutDtypeCasts
    mod = relay.transform.InferType()(MatchRemoveFakeOutDtypeCasts()(mod))
    # unoptimized interpreter: ops exactly as imported
    f = relay.create_executor("debug", mod=mod, target="llvm").evaluate()
    return f(x, **params).numpy()


def write_txt(path, arr, header):
    with open(path, "w") as fh:
        fh.write(f"# {header} {tuple(arr.shape)} {arr.dtype}\n")
        for v in arr.reshape(-1):
            fh.write(f"{int(v)}\n")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--hw", type=int, default=16, help="input height = width (multiple of 4)")
    ap.add_argument("--out", default=os.path.dirname(os.path.abspath(__file__)))
    ap.add_argument("--name", default="tiny_cnn")
    ap.add_argument("--check-tvm", action="store_true", help="cross-check golden output with TVM")
    args = ap.parse_args()
    assert args.hw % 4 == 0

    params, rng = make_params(args.hw)
    x = make_input(np.random.default_rng(SEED + 1), args.hw)
    golden = reference(x, params)

    model = build_onnx(params, args.hw)
    onnx.checker.check_model(model)
    base = os.path.join(args.out, args.name)
    onnx.save(model, base + ".onnx")
    write_txt(base + "_input.txt", x, "Input data")  # MATCH get_default_inputs format
    write_txt(base + "_golden_output.txt", golden, "Golden output")

    n_w = sum(v.size * v.itemsize for k, v in params.items())
    macs = 0
    hw = args.hw
    for name, cin, cout, pool in LAYERS:
        macs += hw * hw * cin * cout * 9
        if pool:
            hw //= 2
    macs += params["fc_w"].size
    print(f"wrote {base}.onnx: {n_w} B of parameters, {macs} MACs")
    print(f"golden output: {golden.reshape(-1).tolist()}  (argmax {int(golden.argmax())})")

    if args.check_tvm:
        got = tvm_run(base + ".onnx", x)
        if not np.array_equal(got, golden):
            print(f"❌ TVM output differs from the NumPy reference:\n  tvm    {got.reshape(-1).tolist()}")
            return 1
        print("✅ TVM(ONNX) output == NumPy integer reference (bit exact)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
