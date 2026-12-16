// Bare-metal driver for conv_acc (see conv_acc_driver.h).
#include "conv_acc_driver.h"

#include "core_v_mini_mcu.h"
#include "csr.h"
#include "hart.h"
#include "rv_plic.h"

static volatile uint32_t conv_acc_irq_status;  // STATUS seen by the handler, 0 = not yet

void conv_acc_configure(const conv_acc_cfg_t *cfg) {
    CONV_ACC_REG(CONV_ACC_SRC) = cfg->src;
    CONV_ACC_REG(CONV_ACC_WGT) = cfg->wgt;
    CONV_ACC_REG(CONV_ACC_DST) = cfg->dst;
    CONV_ACC_REG(CONV_ACC_SCALE) = cfg->scale;
    CONV_ACC_REG(CONV_ACC_BIAS) = cfg->bias;
    CONV_ACC_REG(CONV_ACC_DIM_HW) = (uint32_t)cfg->h | ((uint32_t)cfg->w << 16);
    CONV_ACC_REG(CONV_ACC_DIM_CK) = (uint32_t)cfg->c | ((uint32_t)cfg->k << 16);
    CONV_ACC_REG(CONV_ACC_PAD) = cfg->pad;
    CONV_ACC_REG(CONV_ACC_SHIFT) = cfg->shift;
    CONV_ACC_REG(CONV_ACC_CLIP_MIN) = (uint32_t)cfg->clip_min;
    CONV_ACC_REG(CONV_ACC_CLIP_MAX) = (uint32_t)cfg->clip_max;
    CONV_ACC_REG(CONV_ACC_FLAGS) = cfg->in_signed ? CONV_ACC_FLAGS_IN_SIGNED : 0;
}

void conv_acc_start(int irq) {
    conv_acc_irq_status = 0;
    CONV_ACC_REG(CONV_ACC_CTRL) = CONV_ACC_CTRL_START | (irq ? CONV_ACC_CTRL_IRQ_EN : 0);
}

uint32_t conv_acc_wait_poll(void) {
    uint32_t st;
    while (!((st = CONV_ACC_REG(CONV_ACC_STATUS)) & CONV_ACC_STATUS_DONE)) {
    }
    CONV_ACC_REG(CONV_ACC_STATUS) = CONV_ACC_STATUS_DONE | CONV_ACC_STATUS_ERR;  // W1C
    return st;
}

static void conv_acc_irq_handler(uint32_t id) {
    (void)id;
    uint32_t st = CONV_ACC_REG(CONV_ACC_STATUS);
    // the interrupt is level-sensitive: clear DONE (and ERR) to release it
    CONV_ACC_REG(CONV_ACC_STATUS) = CONV_ACC_STATUS_DONE | CONV_ACC_STATUS_ERR;
    conv_acc_irq_status = st | CONV_ACC_STATUS_DONE;
}

int conv_acc_irq_init(void) {
    if (plic_Init() != kPlicOk) return -1;
    if (plic_irq_set_priority(EXT_INTR_0, 1) != kPlicOk) return -1;
    if (plic_irq_set_enabled(EXT_INTR_0, kPlicToggleEnabled) != kPlicOk) return -1;
    plic_assign_external_irq_handler(EXT_INTR_0, (void *)&conv_acc_irq_handler);
    CSR_SET_BITS(CSR_REG_MIE, (1 << 11));  // mie.meie: machine external interrupts
    CSR_SET_BITS(CSR_REG_MSTATUS, 0x8);    // mstatus.mie
    return 0;
}

uint32_t conv_acc_wait_irq(void) {
    while (conv_acc_irq_status == 0) {
        // no lost wake-up: check the flag with interrupts masked, wfi still wakes on a pending irq
        CSR_CLEAR_BITS(CSR_REG_MSTATUS, 0x8);
        if (conv_acc_irq_status == 0) wait_for_interrupt();
        CSR_SET_BITS(CSR_REG_MSTATUS, 0x8);
    }
    return conv_acc_irq_status;
}
