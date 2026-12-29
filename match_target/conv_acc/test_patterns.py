#!/usr/bin/env python3
"""Which conv layers the conv_acc patterns accept (python3 -m match_target.conv_acc.test_patterns).

Builds one requantized conv layer per case in Relay, partitions it with the conv_acc patterns,
and checks the layer is offloaded exactly when conv_acc can run it.
"""
import sys

import numpy as np
import tvm
from tvm import relay
from tvm.relay.dataflow_pattern import rewrite  # noqa: F401  (keeps tvm.relay.dataflow_pattern loaded)

from .patterns import conv_acc_patterns


def conv_layer(c=8, k=8, hw=8, kernel=3, stride=1, pad=1, groups=1, in_dtype="uint8", out_dtype="uint8",
               shift=16, per_channel=True):
    x = relay.var("x", shape=(1, c, hw, hw), dtype=in_dtype)
    w = relay.const(np.ones((k, c // groups, kernel, kernel), dtype="int8"))
    y = relay.nn.conv2d(x, w, strides=(stride, stride), padding=(pad, pad), groups=groups,
                        kernel_size=(kernel, kernel), channels=k, out_dtype="int32")
    y = relay.cast(y, "int32")
    n = k if per_channel else 1
    y = relay.multiply(y, relay.const(np.ones((1, n, 1, 1), dtype="int32")))
    y = relay.add(y, relay.const(np.zeros((1, n, 1, 1), dtype="int32")))
    y = relay.right_shift(y, relay.const(shift, dtype="int32"))
    lo, hi = (0, 255) if out_dtype == "uint8" else (-128, 127)
    y = relay.cast(relay.clip(y, lo, hi), out_dtype)
    mod = tvm.IRModule.from_expr(relay.Function([x], y))
    return relay.transform.InferType()(mod)


def offloaded_pattern(mod):
    """Name of the conv_acc pattern that matches the whole layer, or None."""
    body = mod["main"].body
    for pt in conv_acc_patterns():
        if pt.pattern().match(body) and pt.additional_checks(body):
            return pt.name
    return None


# What to look at when a case fails; printed by `make check-B1`
TOO_STRICT = "conv_acc can run this layer but it stays on the CPU: one of your checks rejects too much"
CASES = [
    # (description, kwargs, expected pattern, hint if it fails)
    ("tiny_cnn conv2: 8->16, uint8", dict(c=8, k=16), "conv2d_u8", TOO_STRICT),
    ("int8 input", dict(in_dtype="int8"), "conv2d_s8", TOO_STRICT),
    ("int8 output", dict(out_dtype="int8"), "conv2d_u8", TOO_STRICT),
    ("no padding", dict(pad=0), "conv2d_u8", TOO_STRICT + " (padding 0 is allowed)"),
    ("5x5 kernel", dict(kernel=5, pad=2), None, "conv_acc only has a 3x3 kernel: check a.kernel_size"),
    ("1x1 kernel", dict(kernel=1, pad=0), None, "conv_acc only has a 3x3 kernel: check a.kernel_size"),
    ("stride 2", dict(stride=2), None, "conv_acc only does stride 1: check a.strides (and a.dilation)"),
    ("padding 2", dict(pad=2), None, "padding must be 0 or 1 on every side: check every value of a.padding"),
    ("K=6 (not a multiple of 4)", dict(k=6), None,
     "K (output channels, weight shape[0]) must be a multiple of CONV_ACC_PE"),
    ("depthwise (groups=C)", dict(c=8, k=8, groups=8), None, "conv_acc needs groups == 1"),
    ("per-tensor scale", dict(per_channel=False), None, "scale and bias must have one value per output channel"),
]


def main():
    fails = 0
    for desc, kw, expected, hint in CASES:
        got = offloaded_pattern(conv_layer(**kw))
        ok = got == expected
        fails += not ok
        print(f"{'OK  ' if ok else 'FAIL'} {desc:32s} -> {got or 'CPU'}" + ("" if ok else f" (expected {expected or 'CPU'})"))
        if not ok:
            print(f"     hint: {hint}")
    print("conv_acc pattern checks:", "PASS" if not fails else f"{fails} FAILED")
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
