// conv_acc register map (see hw/ip/conv_acc/doc/spec.md). Shared by the C model,
// the bare-metal driver and the MATCH runtime hooks.
#ifndef CONV_ACC_REGS_H
#define CONV_ACC_REGS_H

// Offsets inside the conv_acc slave
#define CONV_ACC_REGS_OFFSET 0x00000000u
#define CONV_ACC_L1_OFFSET   0x00010000u
#define CONV_ACC_L1_SIZE     (32u * 1024u)

// Register offsets (bytes)
#define CONV_ACC_CTRL     0x00u
#define CONV_ACC_STATUS   0x04u
#define CONV_ACC_SRC      0x08u
#define CONV_ACC_WGT      0x0Cu
#define CONV_ACC_DST      0x10u
#define CONV_ACC_SCALE    0x14u
#define CONV_ACC_BIAS     0x18u
#define CONV_ACC_DIM_HW   0x1Cu
#define CONV_ACC_DIM_CK   0x20u
#define CONV_ACC_PAD      0x24u
#define CONV_ACC_SHIFT    0x28u
#define CONV_ACC_CLIP_MIN 0x2Cu
#define CONV_ACC_CLIP_MAX 0x30u
#define CONV_ACC_FLAGS    0x34u
#define CONV_ACC_CYCLES   0x38u
#define CONV_ACC_ID       0x3Cu

// Bit fields
#define CONV_ACC_CTRL_START      (1u << 0)
#define CONV_ACC_CTRL_IRQ_EN     (1u << 1)
#define CONV_ACC_STATUS_BUSY     (1u << 0)
#define CONV_ACC_STATUS_DONE     (1u << 1)
#define CONV_ACC_STATUS_ERR      (1u << 2)
#define CONV_ACC_PAD_TOP         (1u << 0)
#define CONV_ACC_PAD_BOTTOM      (1u << 1)
#define CONV_ACC_PAD_LEFT        (1u << 2)
#define CONV_ACC_PAD_RIGHT       (1u << 3)
#define CONV_ACC_FLAGS_IN_SIGNED (1u << 0)

#define CONV_ACC_ID_VALUE 0xCA0C0001u

// Datapath parameters
#define CONV_ACC_NUM_PE   4u
#define CONV_ACC_KSIZE    3u
// Fixed per-run overheads in cycles: SETUP (1 cycle, config check + counter init) and
// FINISH (1 cycle, sets DONE). Must match rtl/conv_acc.sv; checked by tb/tb_conv_acc.cpp.
#define CONV_ACC_T_START  1u
#define CONV_ACC_T_END    1u

#endif  // CONV_ACC_REGS_H
