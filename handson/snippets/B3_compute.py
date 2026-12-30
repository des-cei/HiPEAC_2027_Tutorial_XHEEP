        # one conv_acc run on the tiles in L1: the card's formula + the CPU's launch cost
        k, oy, ox = self.tile("O", "K"), self.tile("O", "OY"), self.tile("O", "OX")
        c = self.tile("W", "C")
        accel = oy * ox * ceil(k / CONV_ACC_PE) * (9 * c + 4) + CONV_ACC_T_FIXED
        return CONV_ACC_LAUNCH_CYCLES + accel
