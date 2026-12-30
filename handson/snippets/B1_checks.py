    # conv_acc's own limits (conv_acc card §B0)
    if [int(v) for v in a.kernel_size] != [3, 3]:
        return False
    if [int(v) for v in a.strides] != [1, 1] or [int(v) for v in a.dilation] != [1, 1]:
        return False
    if any(int(p) not in (0, 1) for p in a.padding):
        return False
    if k % CONV_ACC_PE != 0:
        return False
