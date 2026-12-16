// Bit-exact C reference model of conv_acc (see hw/ip/conv_acc/doc/spec.md).
// It works on a byte array that stands for the accelerator's private L1 SRAM and on the
// same register values the hardware sees, so it is the golden reference for the RTL.
#ifndef CONV_ACC_MODEL_H
#define CONV_ACC_MODEL_H

#include <stdint.h>

#include "conv_acc_regs.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint32_t ctrl, status;
    uint32_t src, wgt, dst, scale, bias;
    uint32_t dim_hw, dim_ck, pad, shift;
    uint32_t clip_min, clip_max;  // int32 bit patterns
    uint32_t flags, cycles;
} conv_acc_regs_t;

// Register write/read with the hardware side effects (START runs the model to completion,
// STATUS bits are write-1-to-clear). `l1` must point to CONV_ACC_L1_SIZE bytes.
void conv_acc_model_write(conv_acc_regs_t *r, uint8_t *l1, uint32_t offset, uint32_t value);
uint32_t conv_acc_model_read(const conv_acc_regs_t *r, uint32_t offset);

// Run one convolution with the current register values; returns the cycle count the
// hardware reports in CYCLES. Sets STATUS.DONE (and ERR for an invalid configuration).
uint32_t conv_acc_model_run(conv_acc_regs_t *r, uint8_t *l1);

// Interrupt line value.
int conv_acc_model_irq(const conv_acc_regs_t *r);

// Expected cycles of a valid run (the formula in spec §4).
uint32_t conv_acc_model_cycles(uint32_t oh, uint32_t ow, uint32_t c, uint32_t k);

// Helper: repack OIHW int8 weights [K][C][3][3] into the packed G*C*3*3*4 layout.
// `dst` must hold ceil(K/4)*C*9*4 bytes; unused lanes are zeroed.
void conv_acc_pack_weights(int8_t *dst, const int8_t *oihw, uint32_t c, uint32_t k);

#ifdef __cplusplus
}
#endif

#endif  // CONV_ACC_MODEL_H
