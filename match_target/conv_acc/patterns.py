"""Which Relay subgraphs conv_acc can run (task B1).

conv_acc computes, per output channel k and pixel (oy, ox):
    out = clip((conv3x3(in, w)[k] * scale[k] + bias[k]) >> shift, clip_min, clip_max)  -> 8 bit
with stride 1, padding 0 or 1 per side, int8 weights and uint8 or int8 input (hw/ip/conv_acc/doc/spec.md).

After MATCH's requant rewrite an integerized ONNX conv layer looks like
    nn.conv2d -> [cast int32] -> multiply(scale) -> add(bias) -> right_shift(n) -> clip -> cast(8 bit)
"""
from match.partition.partitioning_pattern import PartitioningPattern
from match.partition.utils import add_checks_get_first_op
from tvm.relay.dataflow_pattern import is_constant, is_op, wildcard

CONV_ACC_PE = 4  # output channels computed in parallel (weights are packed in groups of 4)


def conv_requant_pattern():
    conv = is_op("nn.conv2d")(wildcard(), is_constant())
    conv = is_op("cast")(conv) | conv
    scale = is_op("multiply")(conv, is_constant())
    bias = is_op("add")(scale, is_constant())
    shift = is_op("right_shift")(bias, is_constant())
    clip = is_op("clip")(shift)
    return is_op("cast")(clip)


def _shape(expr):
    return [int(d) for d in expr.checked_type.shape]


def conv_acc_supports(node):
    """additional_checks: node is the last op of the match (the final cast)."""
    conv = add_checks_get_first_op(node, "nn.conv2d")
    a = conv.attrs  # Conv2DAttrs of the conv: kernel_size, strides, dilation, padding, groups, layouts
    inp, wgt = conv.args
    k = _shape(wgt)[0]  # output channels (weights are OIHW)
    # Given: checks conv_acc shares with any NCHW int8 conv
    if int(a.groups) != 1 or a.data_layout != "NCHW" or a.kernel_layout != "OIHW":
        return False
    if inp.checked_type.dtype not in ("uint8", "int8") or wgt.checked_type.dtype != "int8":
        return False
    if _shape(inp)[0] != 1:
        return False

    # TODO(B1): reject the conv layers conv_acc cannot run (lab guide §B1, conv_acc card §B0).
    # Return False unless all of these hold:
    #   - the kernel is 3x3
    #   - stride 1 and no dilation, in both directions
    #   - padding 0 or 1 on each side
    #   - k is a multiple of CONV_ACC_PE (the PEs compute 4 output channels at a time)
    # Hints: the attributes are lists of TVM integers: compare [int(v) for v in a.kernel_size].
    #        a.padding has 4 values (top, left, bottom, right). print(a) shows them all.
    # Shape (not the answer):
    #   if <condition on a.something>:
    #       return False

    if node.attrs.dtype not in ("uint8", "int8"):
        return False
    # scale and bias: one int32 per output channel
    mul = add_checks_get_first_op(node, "multiply")
    add = add_checks_get_first_op(node, "add")
    for c in (mul.args[1], add.args[1]):
        if c.checked_type.dtype != "int32" or int(c.data.numpy().size) != k:
            return False
    shift = int(add_checks_get_first_op(node, "right_shift").args[1].data.numpy())
    return 0 <= shift <= 31


def _input_dtype(node):
    return add_checks_get_first_op(node, "nn.conv2d").args[0].checked_type.dtype


def conv_acc_patterns():
    # one pattern per input type: the C hook sets FLAGS.IN_SIGNED from the pattern name
    return [
        PartitioningPattern(name="conv2d_u8", pattern=conv_requant_pattern,
                            additional_checks=lambda n: conv_acc_supports(n) and _input_dtype(n) == "uint8"),
        PartitioningPattern(name="conv2d_s8", pattern=conv_requant_pattern,
                            additional_checks=lambda n: conv_acc_supports(n) and _input_dtype(n) == "int8"),
    ]
