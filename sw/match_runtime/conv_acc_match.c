// MATCH hooks for conv_acc (see conv_acc_match.h).
//
// sw/match_runtime is shared by every MATCH app; this file only has content in apps compiled for
// the xheep_conv_acc target (MATCH generates xheep_conv_acc.h there).
#if __has_include(<xheep_conv_acc.h>)

#include "conv_acc_match.h"

#include <stdio.h>
#include <string.h>

#include <xheep_conv_acc.h>

#include "conv_acc_driver.h"
#include "csr.h"
#include "dma_sdk.h"
#include "hart.h"
#include "timer_sdk.h"

// MATCH defines CONV_ACC_L1 (the level index of conv_acc's L1) from ConvAcc.module_memories()
// (task B2). Without it no layer can be offloaded and the hooks below are never called; keep the
// app building so the model still runs on the CPU.
#ifndef CONV_ACC_L1
#pragma message("conv_acc has no CONV_ACC_L1 memory (task B2): every layer runs on the CPU")
#define CONV_ACC_L1 0
#endif

// Tile of dimension d of tensor t at memory level m (MATCH keeps [mem][dim] per tensor)
#define TILE(t, m, d) ((t)->tiles[(m) * (t)->num_dims + (d)])

// conv node tensors, in the order of the pattern: input, weights, scale (multiply), bias (add), output
enum { T_IN = 0, T_W = 1, T_SCALE = 2, T_BIAS = 3 };

// conv_acc runs of this program, printed by xheep_match_report() at the end
#define LOG_MAX 64
static struct {
    uint16_t c, h, w, k;
    uint8_t pad;
    uint32_t cycles;
} run_log[LOG_MAX];
static int n_runs, n_errors;
// where the time goes (for the cost model, match_target/conv_acc/cost_model.py)
static struct {
    uint32_t dma_txns, dma_units, dma_cycles;  // DMA transactions, data units moved, cycles
    uint32_t cpu_bytes, cpu_cycles;            // tiny transfers copied by the CPU
    uint32_t run_cycles;                       // compute_tile + wait (configure, start, irq)
    uint32_t t_start;
} stats;

void conv_acc_match_init(void) {
    dma_sdk_init();
    if (conv_acc_irq_init() != 0) printf("[conv_acc] PLIC init failed\n");
    if (CONV_ACC_REG(CONV_ACC_ID) != CONV_ACC_ID_VALUE) printf("[conv_acc] not found (bad ID)\n");
}

void *conv_acc_match_l1_base(MatchCtx *ctx) {
    (void)ctx;
    return (void *)CONV_ACC_L1_BASE;
}

// One X-HEEP DMA transaction (channel 0, blocking): `rows` rows of `len` bytes, row starts
// `src_stride` / `dst_stride` bytes apart (rows == 1: plain 1D copy). Registers are programmed
// directly, in the order of X-HEEP's example_dma_2d, to keep the per-transfer cost low.
static void dma_rows(uint8_t *dst, const uint8_t *src, uint32_t len, uint32_t rows, uint32_t src_stride,
                     uint32_t dst_stride) {
    const int word = ((((uintptr_t)dst | (uintptr_t)src | len) & 3u) == 0) &&
                     (rows == 1 || ((src_stride | dst_stride) & 3u) == 0);
    const uint32_t es = word ? 4 : 1;
    const dma_data_type_t ty = word ? DMA_DATA_TYPE_WORD : DMA_DATA_TYPE_BYTE;
    volatile dma *d = dma_peri(0);
    d->INTERRUPT_EN = 0;  // the CPU has nothing else to do: poll, cheaper than wfi + irq handler
    d->SRC_PTR = (uint32_t)src;
    d->DST_PTR = (uint32_t)dst;
    d->DIM_CONFIG = rows > 1;
    d->MODE = DMA_TRANS_MODE_SINGLE;
    d->SRC_DATA_TYPE = ty;
    d->DST_DATA_TYPE = ty;
    d->SIGN_EXT = 0;
    d->SRC_PTR_INC_D1 = es;
    d->DST_PTR_INC_D1 = es;
    // D2 increment: from the last element of a row to the first of the next one
    d->SRC_PTR_INC_D2 = rows > 1 ? src_stride - (len - es) : 0;
    d->DST_PTR_INC_D2 = rows > 1 ? dst_stride - (len - es) : 0;
    d->PAD_TOP = 0;
    d->PAD_BOTTOM = 0;
    d->PAD_LEFT = 0;
    d->PAD_RIGHT = 0;
    d->SIZE_D2 = rows;
    d->SIZE_D1 = len / es;  // starts the transfer
    while (!(d->STATUS & (1u << DMA_STATUS_READY_BIT))) {
    }
}

static void copy_rows(uint8_t *dst, const uint8_t *src, uint32_t len, uint32_t rows, uint32_t src_stride,
                      uint32_t dst_stride) {
    uint32_t t0 = timer_get_cycles();
    if (len * rows < 16) {  // a DMA transaction costs more than this
        for (uint32_t r = 0; r < rows; r++)
            for (uint32_t i = 0; i < len; i++) dst[r * dst_stride + i] = src[r * src_stride + i];
        stats.cpu_bytes += len * rows;
        stats.cpu_cycles += timer_get_cycles() - t0;
    } else {
        dma_rows(dst, src, len, rows, src_stride, dst_stride);
        stats.dma_txns++;
        stats.dma_units += (len * rows) / ((((uintptr_t)dst | (uintptr_t)src | len | src_stride | dst_stride) & 3u) ? 1 : 4);
        stats.dma_cycles += timer_get_cycles() - t0;
    }
}

int conv_acc_match_transfer(MatchCtx *ctx, MatchTensor *t, void *ext_pt, void *int_pt, int type,
                            int ext_mem, int int_mem) {
    (void)ctx;
    const int nd = t->num_dims, eb = t->bits / 8;
    // L1 holds the tile densely; in the host memory each dim has its full size.
    // Only the real data of a tile is copied (tile size excludes the zero padding conv_acc adds).
    int cnt[8], ext_stride[8], int_stride[8];
    int es = eb, is = eb;
    for (int d = nd - 1; d >= 0; d--) {
        cnt[d] = TILE(t, int_mem, d).size;
        ext_stride[d] = es;
        int_stride[d] = is;
        es *= TILE(t, ext_mem, d).dim->size;
        is *= cnt[d];
    }
    // inner dims contiguous in both memories form one row of `len` bytes
    int inner = nd - 1;
    uint32_t len = (uint32_t)cnt[inner] * eb;
    while (inner > 0 && cnt[inner] == TILE(t, ext_mem, inner).dim->size) {
        inner--;
        len *= cnt[inner];
    }
    // the next dim out gives the rows of a 2D DMA transaction; dims [0, outer) are iterated
    int outer = inner > 0 ? inner - 1 : 0;
    uint32_t rows = inner > 0 ? (uint32_t)cnt[inner - 1] : 1;
    uint32_t e_row = inner > 0 ? ext_stride[inner - 1] : 0, i_row = inner > 0 ? int_stride[inner - 1] : 0;
    int idx[8] = {0};
    uint32_t total = 0;
    for (;;) {
        uint32_t eo = 0, io = 0;
        for (int d = 0; d < outer; d++) {
            eo += idx[d] * ext_stride[d];
            io += idx[d] * int_stride[d];
        }
        uint8_t *e = (uint8_t *)ext_pt + eo, *i = (uint8_t *)int_pt + io;
        if (type == MATCH_SW_LOAD_TENSOR)
            copy_rows(i, e, len, rows, e_row, i_row);
        else
            copy_rows(e, i, len, rows, i_row, e_row);
        total += len * rows;
        int d = outer - 1;
        while (d >= 0 && ++idx[d] == cnt[d]) idx[d--] = 0;
        if (d < 0) break;
    }
    return (int)total;
}

static int pad_before(MatchTensorTile *tile) { return tile->curr_idx < 0 ? -tile->curr_idx : 0; }
static int pad_after(MatchTensorTile *tile) {
    int r = tile->dim->size - (tile->dim->curr_max_size + tile->curr_idx);
    return r < 0 ? -r : 0;
}

void conv_acc_match_compute_tile(MatchCtx *ctx) {
    stats.t_start = timer_get_cycles();
    MatchTensor *ts = ctx->tensors->tensors;
    MatchTensor *in = &ts[T_IN], *out = &ts[ctx->tensors->num_tensors - 1];
    const int l1 = CONV_ACC_L1;
    MatchRightShiftAttrs *rs = ctx->ops->get_op(ctx->ops, "right_shift")->attrs;
    MatchClipAttrs *clip = ctx->ops->get_op(ctx->ops, "clip")->attrs;

    conv_acc_cfg_t cfg = {0};
    uint32_t base = (uint32_t)CONV_ACC_L1_BASE;
    // ->pt is the current tile inside the L1 buffer: a tensor loaded once for several runs
    // (MATCH does this with scale and bias) has its pointer moved per run, not reloaded
    cfg.src = (uint32_t)in->pt - base;
    cfg.wgt = (uint32_t)ts[T_W].pt - base;
    cfg.scale = (uint32_t)ts[T_SCALE].pt - base;
    cfg.bias = (uint32_t)ts[T_BIAS].pt - base;
    cfg.dst = (uint32_t)out->pt - base;
    cfg.c = TILE(in, l1, 1).size;
    cfg.h = TILE(in, l1, 2).size;
    cfg.w = TILE(in, l1, 3).size;
    cfg.k = TILE(out, l1, 1).size;
    cfg.pad = (pad_before(&TILE(in, l1, 2)) ? CONV_ACC_PAD_TOP : 0) |
              (pad_after(&TILE(in, l1, 2)) ? CONV_ACC_PAD_BOTTOM : 0) |
              (pad_before(&TILE(in, l1, 3)) ? CONV_ACC_PAD_LEFT : 0) |
              (pad_after(&TILE(in, l1, 3)) ? CONV_ACC_PAD_RIGHT : 0);
    cfg.shift = rs->right_shift;
    cfg.clip_min = clip->clip_min;
    cfg.clip_max = clip->clip_max;
    cfg.in_signed = ctx->pattern_name == conv2d_s8;

    if (n_runs < LOG_MAX) {
        run_log[n_runs].c = cfg.c;
        run_log[n_runs].h = cfg.h;
        run_log[n_runs].w = cfg.w;
        run_log[n_runs].k = cfg.k;
        run_log[n_runs].pad = cfg.pad;
    }
    conv_acc_configure(&cfg);
    conv_acc_start(1);
}

void conv_acc_match_wait(MatchCtx *ctx) {
    (void)ctx;
    uint32_t st = conv_acc_wait_irq();
    if (st & CONV_ACC_STATUS_ERR) n_errors++;
    if (n_runs < LOG_MAX) run_log[n_runs].cycles = conv_acc_cycles();
    n_runs++;
    stats.run_cycles += timer_get_cycles() - stats.t_start;
}

// strong definition of the weak hook in xheep_match.c, called after the output check
void xheep_match_report(void) {
    uint32_t sum = 0;
    for (int r = 0; r < n_runs && r < LOG_MAX; r++) {
        printf("[conv_acc] run %d: C=%u %ux%u K=%u pad=%x cycles=%u\n", r, run_log[r].c, run_log[r].h,
               run_log[r].w, run_log[r].k, run_log[r].pad, (unsigned)run_log[r].cycles);
        sum += run_log[r].cycles;
    }
    printf("[conv_acc] %d runs, %u accelerator cycles, %d errors\n", n_runs, (unsigned)sum, n_errors);
    printf("[conv_acc] runs incl. configure+start+irq: %u cycles (%u over the accelerator)\n",
           (unsigned)stats.run_cycles, (unsigned)(stats.run_cycles - sum));
    printf("[conv_acc] DMA: %u transactions, %u data units, %u cycles; CPU copies: %u bytes, %u cycles\n",
           (unsigned)stats.dma_txns, (unsigned)stats.dma_units, (unsigned)stats.dma_cycles, (unsigned)stats.cpu_bytes,
           (unsigned)stats.cpu_cycles);
}

#endif  // __has_include(<xheep_conv_acc.h>)
