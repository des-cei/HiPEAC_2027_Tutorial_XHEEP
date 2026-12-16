// conv_acc SoC integration test (bare metal, heepmatch).
//
// For each case: generate tensors in an L2 image of the accelerator's L1, move them into
// conv_acc's L1 (X-HEEP DMA and/or CPU stores), start conv_acc, run the bit-exact C model
// (model/, linked from hw/ip/conv_acc/model) on the CPU meanwhile, wait (polling or PLIC
// interrupt), DMA the output back and compare output bytes and CYCLES with the model.
// Exit value 0 = all cases pass.
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "conv_acc_driver.h"
#include "conv_acc_model.h"
#include "dma_sdk.h"
#include "timer_sdk.h"

// L2 image of conv_acc's L1: the C model works on it, and it is the DMA source
static uint8_t ml1[CONV_ACC_L1_SIZE] __attribute__((aligned(4)));
static uint8_t out_hw[8192] __attribute__((aligned(4)));
static conv_acc_regs_t mregs;

static uint32_t rng = 0x2027u;
static uint32_t rnd(void) {
    rng ^= rng << 13;
    rng ^= rng >> 17;
    rng ^= rng << 5;
    return rng;
}

typedef enum { MOVE_DMA = 0, MOVE_CPU_BYTES = 1, MOVE_MIXED = 2 } move_t;

typedef struct {
    uint16_t c, h, w, k;
    uint8_t pad, in_signed, shift, big;
    int32_t cmin, cmax;
    move_t move;
    uint8_t irq;
} test_case_t;

static void dma_words_to_l1(uint32_t lo, uint32_t hi) {  // ml1[lo,hi) -> L1, word aligned
    dma_copy((uint32_t)CONV_ACC_L1_PTR(lo), (uint32_t)&ml1[lo], (hi - lo) / 4, 0, DMA_DATA_TYPE_WORD,
             DMA_DATA_TYPE_WORD, 0);
}

static void cpu_bytes_to_l1(uint32_t lo, uint32_t hi) {
    volatile uint8_t *l1 = (volatile uint8_t *)CONV_ACC_L1_BASE;
    for (uint32_t a = lo; a < hi; a++) l1[a] = ml1[a];
}

static void cpu_words_to_l1(uint32_t lo, uint32_t hi) {
    volatile uint32_t *l1 = (volatile uint32_t *)CONV_ACC_L1_BASE;
    for (uint32_t a = lo; a < hi; a += 4) l1[a / 4] = *(uint32_t *)&ml1[a];
}

static void model_wr(uint32_t off, uint32_t v) { conv_acc_model_write(&mregs, ml1, off, v); }

static int run_case(int idx, const test_case_t *t) {
    int pt = t->pad & 1, pb = (t->pad >> 1) & 1, pl = (t->pad >> 2) & 1, pr = (t->pad >> 3) & 1;
    uint32_t oh = t->h + pt + pb - 2, ow = t->w + pl + pr - 2, g = (t->k + 3) / 4;
    uint32_t in_n = (uint32_t)t->c * t->h * t->w, wgt_n = g * t->c * 36, out_n = t->k * oh * ow;

    conv_acc_cfg_t cfg = {0};
    cfg.src = 4 * (rnd() % 4) + (t->move == MOVE_CPU_BYTES ? rnd() % 4 : 0);
    cfg.wgt = (cfg.src + in_n + 3) & ~3u;
    cfg.scale = cfg.wgt + wgt_n;
    cfg.bias = cfg.scale + 4 * t->k;
    cfg.dst = ((cfg.bias + 4 * t->k + 3) & ~3u) + rnd() % 4;
    cfg.h = t->h, cfg.w = t->w, cfg.c = t->c, cfg.k = t->k;
    cfg.pad = t->pad, cfg.shift = t->shift, cfg.clip_min = t->cmin, cfg.clip_max = t->cmax;
    cfg.in_signed = t->in_signed;
    uint32_t in_end = cfg.bias + 4 * t->k;
    if (cfg.dst + out_n > CONV_ACC_L1_SIZE || out_n > sizeof(out_hw) - 8) {
        printf("case %d: does not fit\n", idx);
        return 1;
    }

    // tensors into the L2 image
    for (uint32_t i = 0; i < in_n; i++) ml1[cfg.src + i] = (uint8_t)rnd();
    static int8_t w_oihw[16 * 16 * 9];
    for (uint32_t i = 0; i < (uint32_t)t->k * t->c * 9; i++) w_oihw[i] = (int8_t)rnd();
    conv_acc_pack_weights((int8_t *)&ml1[cfg.wgt], w_oihw, t->c, t->k);
    for (uint32_t i = 0; i < t->k; i++) {
        int32_t s = t->big ? (int32_t)rnd() : (int32_t)(1 + rnd() % (1u << 14));
        int32_t b = t->big ? (int32_t)rnd() : (int32_t)(rnd() % (1u << 21)) - (1 << 20);
        memcpy(&ml1[cfg.scale + 4 * i], &s, 4);
        memcpy(&ml1[cfg.bias + 4 * i], &b, 4);
    }

    uint32_t t0 = timer_get_cycles();
    // L2 -> L1
    uint32_t lo = cfg.src & ~3u, hi = (in_end + 3) & ~3u;
    if (t->move == MOVE_DMA) {
        dma_words_to_l1(lo, hi);
    } else if (t->move == MOVE_CPU_BYTES) {
        cpu_bytes_to_l1(cfg.src, in_end);
    } else {  // input + weights by DMA, scale/bias by CPU word stores
        dma_words_to_l1(lo, cfg.scale);
        cpu_words_to_l1(cfg.scale, hi);
    }
    uint32_t t_in = timer_get_cycles();

    conv_acc_configure(&cfg);
    conv_acc_start(t->irq);
    uint32_t t_start = timer_get_cycles();

    // meanwhile, the C model on the CPU
    model_wr(CONV_ACC_SRC, cfg.src);
    model_wr(CONV_ACC_WGT, cfg.wgt);
    model_wr(CONV_ACC_DST, cfg.dst);
    model_wr(CONV_ACC_SCALE, cfg.scale);
    model_wr(CONV_ACC_BIAS, cfg.bias);
    model_wr(CONV_ACC_DIM_HW, cfg.h | ((uint32_t)cfg.w << 16));
    model_wr(CONV_ACC_DIM_CK, cfg.c | ((uint32_t)cfg.k << 16));
    model_wr(CONV_ACC_PAD, cfg.pad);
    model_wr(CONV_ACC_SHIFT, cfg.shift);
    model_wr(CONV_ACC_CLIP_MIN, (uint32_t)cfg.clip_min);
    model_wr(CONV_ACC_CLIP_MAX, (uint32_t)cfg.clip_max);
    model_wr(CONV_ACC_FLAGS, cfg.in_signed);
    model_wr(CONV_ACC_CTRL, CONV_ACC_CTRL_START);

    uint32_t st = t->irq ? conv_acc_wait_irq() : conv_acc_wait_poll();
    uint32_t t_done = timer_get_cycles();
    uint32_t hw_cycles = conv_acc_cycles();

    // L1 -> L2 (aligned superset of the output tensor)
    uint32_t olo = cfg.dst & ~3u, ohi = (cfg.dst + out_n + 3) & ~3u;
    dma_copy((uint32_t)out_hw, (uint32_t)CONV_ACC_L1_PTR(olo), (ohi - olo) / 4, 0, DMA_DATA_TYPE_WORD,
             DMA_DATA_TYPE_WORD, 0);
    uint32_t t_out = timer_get_cycles();

    int errors = 0;
    for (uint32_t i = 0; i < out_n; i++) {
        uint8_t got = out_hw[cfg.dst - olo + i], exp = ml1[cfg.dst + i];
        if (got != exp) {
            if (errors < 3)
                printf("  out[%u] (k=%u oy=%u ox=%u) = %d, model %d\n", i, i / (oh * ow), (i / ow) % oh, i % ow,
                       got, exp);
            errors++;
        }
    }
    if (st & CONV_ACC_STATUS_ERR) {
        printf("  STATUS.ERR set (0x%x)\n", st);
        errors++;
    }
    if (hw_cycles != mregs.cycles) {
        printf("  CYCLES %u, model %u\n", hw_cycles, mregs.cycles);
        errors++;
    }
    printf("%s case %d: C=%u %ux%u K=%u pad=%x %s %s %s | acc %u cyc | L2->L1 %u, start->done %u, L1->L2 %u\n",
           errors ? "FAIL" : "OK  ", idx, t->c, t->h, t->w, t->k, t->pad, t->in_signed ? "s8" : "u8",
           t->move == MOVE_DMA ? "dma" : t->move == MOVE_CPU_BYTES ? "cpu8" : "mix", t->irq ? "irq " : "poll",
           hw_cycles, t_in - t0, t_done - t_start, t_out - t_done);
    return errors != 0;
}

// L1 access while busy: reads return 0 and set ERR (spec §1)
static int test_busy_lockout(void) {
    conv_acc_cfg_t cfg = {0, 0, 4096, 0, 0, 16, 16, 8, 8, 0xF, 10, 0, 255, 0};
    volatile uint32_t *l1 = (volatile uint32_t *)CONV_ACC_L1_BASE;
    l1[2048] = 0x12345678;  // somewhere inside the output region (overwritten by the run)
    conv_acc_configure(&cfg);
    conv_acc_start(0);
    uint32_t v = l1[100];
    uint32_t st_busy = CONV_ACC_REG(CONV_ACC_STATUS);
    uint32_t st = conv_acc_wait_poll();
    int bad = (v != 0) || !(st_busy & CONV_ACC_STATUS_BUSY) || !(st & CONV_ACC_STATUS_ERR);
    printf("%s busy lockout: L1 read while busy = 0x%x, STATUS busy 0x%x, final 0x%x\n", bad ? "FAIL" : "OK  ", v,
           st_busy, st);
    return bad;
}

int main(void) {
    const test_case_t cases[] = {
        {1, 3, 3, 1, 0x0, 0, 0, 0, 0, 255, MOVE_DMA, 0},
        {3, 8, 8, 4, 0xF, 0, 12, 0, 0, 255, MOVE_DMA, 1},
        {5, 7, 6, 6, 0xF, 0, 10, 0, 0, 255, MOVE_MIXED, 0},
        {4, 9, 5, 7, 0x9, 1, 9, 0, -128, 127, MOVE_CPU_BYTES, 1},
        {8, 10, 10, 8, 0xF, 0, 31, 1, 0, 255, MOVE_MIXED, 1},
        {1, 16, 16, 8, 0xF, 0, 16, 0, 0, 255, MOVE_DMA, 0},   // tiny_cnn conv1
        {16, 8, 8, 16, 0xF, 0, 16, 0, 0, 255, MOVE_DMA, 1},   // tiny_cnn conv3
    };
    int fails = 0;

    uint32_t id = CONV_ACC_REG(CONV_ACC_ID);
    printf("conv_acc at 0x%08x, L1 at 0x%08x, ID 0x%08x\n", (unsigned)CONV_ACC_START_ADDRESS,
           (unsigned)CONV_ACC_L1_BASE, (unsigned)id);
    if (id != CONV_ACC_ID_VALUE) {
        printf("FAIL: wrong ID\n");
        return 1;
    }
    timer_cycles_init();
    timer_start();
    dma_sdk_init();
    if (conv_acc_irq_init() != 0) {
        printf("FAIL: PLIC init\n");
        return 1;
    }

    for (unsigned i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) fails += run_case(i, &cases[i]);
    fails += test_busy_lockout();

    if (fails) {
        printf("conv_acc SoC test: %d FAILED\n", fails);
        return 1;
    }
    printf("conv_acc SoC test: PASS (%u cases + busy lockout)\n", (unsigned)(sizeof(cases) / sizeof(cases[0])));
    return 0;
}
