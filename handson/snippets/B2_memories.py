        # conv_acc's private SRAM: its only memory level (XHEEP_L2 above it belongs to the host)
        return [MemoryInst(name="CONV_ACC_L1", k_bytes=self.l1_kb, sw_controlled=True)]
