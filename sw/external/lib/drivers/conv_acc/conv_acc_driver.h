// Bare-metal driver for conv_acc (hw/ip/conv_acc/doc/spec.md) on the heepmatch SoC.
#ifndef CONV_ACC_DRIVER_H
#define CONV_ACC_DRIVER_H

#include <stdint.h>

#include "conv_acc_regs.h"
#include "heepmatch.h"

#ifdef __cplusplus
extern "C" {
#endif

// Address of the accelerator's private L1 (MATCH "L1" memory) in the SoC memory map
#define CONV_ACC_L1_BASE (CONV_ACC_START_ADDRESS + CONV_ACC_L1_OFFSET)
#define CONV_ACC_L1_PTR(off) ((void *)(CONV_ACC_L1_BASE + (off)))
#define CONV_ACC_REG(off) (*(volatile uint32_t *)(CONV_ACC_START_ADDRESS + CONV_ACC_REGS_OFFSET + (off)))

typedef struct {
    uint32_t src, wgt, dst, scale, bias;  // byte offsets inside L1
    uint16_t h, w, c, k;                  // input H, W (without padding), channels C, K
    uint8_t pad;                          // CONV_ACC_PAD_* bits
    uint8_t shift;
    int32_t clip_min, clip_max;
    uint8_t in_signed;
} conv_acc_cfg_t;

// Write all configuration registers (accelerator must be idle).
void conv_acc_configure(const conv_acc_cfg_t *cfg);

// Start a run; with irq != 0 the done interrupt (PLIC EXT_INTR_0) is enabled.
void conv_acc_start(int irq);

// Busy-wait for DONE (polling STATUS), clear it, return the STATUS value seen (DONE/ERR bits).
uint32_t conv_acc_wait_poll(void);

// Interrupt mode: conv_acc_irq_init() once, then conv_acc_start(1) and conv_acc_wait_irq(),
// which sleeps (wfi) until the interrupt handler has seen DONE. Returns STATUS like wait_poll.
int conv_acc_irq_init(void);
uint32_t conv_acc_wait_irq(void);

// Cycles of the last run (CYCLES register).
static inline uint32_t conv_acc_cycles(void) { return CONV_ACC_REG(CONV_ACC_CYCLES); }

#ifdef __cplusplus
}
#endif

#endif  // CONV_ACC_DRIVER_H
