        # DMA cycles to move one tile of each operand between XHEEP_L2 and CONV_ACC_L1
        cost = {}
        for op in self.operands:  # "I" input, "W" weights, "O" output
            dims = self.layer.operand_dimensionality_order[op]  # this operand's dims, outermost first
            levels = self.size_per_mem_level[op]  # size of each dim per memory level: [L1, L2]
            tile = [levels[d][0] for d in dims]   # the tile in CONV_ACC_L1
            full = [levels[d][-1] for d in dims]  # the whole tensor in XHEEP_L2
            cost[op] = dma_cycles(tile, full, self.precision[op] // 8)
        return cost
