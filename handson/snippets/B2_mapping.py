        # the PEs unroll the K loop: each computes one output channel
        return [("K", CONV_ACC_PE)]
