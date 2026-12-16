// Bit-exact C reference model of conv_acc. Follows the hardware loop order and arithmetic
// (int32 wrap-around, arithmetic shift) so that RTL, model and TVM agree bit for bit.
#include "conv_acc_model.h"

#define L1_MASK (CONV_ACC_L1_SIZE - 1u)

static inline uint8_t l1_rd8(const uint8_t *l1, uint32_t a) { return l1[a & L1_MASK]; }

static inline uint32_t l1_rd32(const uint8_t *l1, uint32_t a) {
    // little endian, word aligned (checked before the run)
    return (uint32_t)l1_rd8(l1, a) | ((uint32_t)l1_rd8(l1, a + 1) << 8) |
           ((uint32_t)l1_rd8(l1, a + 2) << 16) | ((uint32_t)l1_rd8(l1, a + 3) << 24);
}

// Arithmetic shift right of an int32 bit pattern (implementation-independent).
static inline uint32_t asr32(uint32_t v, uint32_t sh) {
    if (sh == 0) return v;
    uint32_t r = v >> sh;
    if (v & 0x80000000u) r |= ~(0xFFFFFFFFu >> sh);
    return r;
}

uint32_t conv_acc_model_cycles(uint32_t oh, uint32_t ow, uint32_t c, uint32_t k) {
    uint32_t g = (k + CONV_ACC_NUM_PE - 1) / CONV_ACC_NUM_PE;
    return oh * ow * g * (9u * c + CONV_ACC_NUM_PE) + CONV_ACC_T_START + CONV_ACC_T_END;
}

uint32_t conv_acc_model_run(conv_acc_regs_t *r, uint8_t *l1) {
    const uint32_t H = r->dim_hw & 0xFFFFu, W = r->dim_hw >> 16;
    const uint32_t C = r->dim_ck & 0xFFFFu, K = r->dim_ck >> 16;
    const uint32_t pt = (r->pad >> 0) & 1u, pb = (r->pad >> 1) & 1u;
    const uint32_t pl = (r->pad >> 2) & 1u, pr = (r->pad >> 3) & 1u;
    const int32_t OH = (int32_t)(H + pt + pb) - 2, OW = (int32_t)(W + pl + pr) - 2;
    const uint32_t shift = r->shift & 31u;
    const int32_t cmin = (int32_t)r->clip_min, cmax = (int32_t)r->clip_max;
    const int in_signed = (r->flags & CONV_ACC_FLAGS_IN_SIGNED) != 0;
    const uint32_t G = (K + CONV_ACC_NUM_PE - 1) / CONV_ACC_NUM_PE;

    // START clears the status of the previous run
    r->status &= ~(CONV_ACC_STATUS_BUSY | CONV_ACC_STATUS_DONE | CONV_ACC_STATUS_ERR);
    if (C == 0 || K == 0 || OH <= 0 || OW <= 0 || ((r->wgt | r->scale | r->bias) & 3u)) {
        r->status |= CONV_ACC_STATUS_DONE | CONV_ACC_STATUS_ERR;
        r->cycles = CONV_ACC_T_START + CONV_ACC_T_END;
        return r->cycles;
    }

    for (int32_t oy = 0; oy < OH; oy++) {
        for (int32_t ox = 0; ox < OW; ox++) {
            for (uint32_t g = 0; g < G; g++) {
                uint32_t acc[CONV_ACC_NUM_PE] = {0};
                // MAC phase: c, fy, fx
                for (uint32_t c = 0; c < C; c++) {
                    for (uint32_t fy = 0; fy < 3; fy++) {
                        for (uint32_t fx = 0; fx < 3; fx++) {
                            int32_t iy = oy + (int32_t)fy - (int32_t)pt;
                            int32_t ix = ox + (int32_t)fx - (int32_t)pl;
                            int32_t a = 0;
                            if (iy >= 0 && iy < (int32_t)H && ix >= 0 && ix < (int32_t)W) {
                                uint8_t b = l1_rd8(l1, r->src + (c * H + (uint32_t)iy) * W + (uint32_t)ix);
                                a = in_signed ? (int32_t)(int8_t)b : (int32_t)b;
                            }
                            uint32_t wword = l1_rd32(l1, r->wgt + (((g * C + c) * 3 + fy) * 3 + fx) * 4);
                            for (uint32_t j = 0; j < CONV_ACC_NUM_PE; j++) {
                                int32_t w = (int32_t)(int8_t)(wword >> (8 * j));
                                acc[j] += (uint32_t)(a * w);  // |a*w| <= 2^15: no overflow
                            }
                        }
                    }
                }
                // Requant + write phase, one lane per cycle
                for (uint32_t j = 0; j < CONV_ACC_NUM_PE; j++) {
                    uint32_t k = g * CONV_ACC_NUM_PE + j;
                    if (k >= K) continue;
                    uint32_t t = acc[j] * l1_rd32(l1, r->scale + 4 * k);  // wraps mod 2^32
                    t += l1_rd32(l1, r->bias + 4 * k);
                    int32_t s = (int32_t)asr32(t, shift);
                    if (s < cmin) s = cmin;
                    if (s > cmax) s = cmax;
                    l1[(r->dst + (k * (uint32_t)OH + (uint32_t)oy) * (uint32_t)OW + (uint32_t)ox) & L1_MASK] =
                        (uint8_t)s;
                }
            }
        }
    }
    r->status |= CONV_ACC_STATUS_DONE;
    r->cycles = conv_acc_model_cycles((uint32_t)OH, (uint32_t)OW, C, K);
    return r->cycles;
}

void conv_acc_model_write(conv_acc_regs_t *r, uint8_t *l1, uint32_t offset, uint32_t v) {
    switch (offset) {
        case CONV_ACC_CTRL:
            r->ctrl = v & CONV_ACC_CTRL_IRQ_EN;
            if ((v & CONV_ACC_CTRL_START) && !(r->status & CONV_ACC_STATUS_BUSY)) conv_acc_model_run(r, l1);
            break;
        case CONV_ACC_STATUS: r->status &= ~(v & (CONV_ACC_STATUS_DONE | CONV_ACC_STATUS_ERR)); break;
        case CONV_ACC_SRC: r->src = v; break;
        case CONV_ACC_WGT: r->wgt = v; break;
        case CONV_ACC_DST: r->dst = v; break;
        case CONV_ACC_SCALE: r->scale = v; break;
        case CONV_ACC_BIAS: r->bias = v; break;
        case CONV_ACC_DIM_HW: r->dim_hw = v; break;
        case CONV_ACC_DIM_CK: r->dim_ck = v; break;
        case CONV_ACC_PAD: r->pad = v & 0xFu; break;
        case CONV_ACC_SHIFT: r->shift = v & 31u; break;
        case CONV_ACC_CLIP_MIN: r->clip_min = v; break;
        case CONV_ACC_CLIP_MAX: r->clip_max = v; break;
        case CONV_ACC_FLAGS: r->flags = v & CONV_ACC_FLAGS_IN_SIGNED; break;
        default: break;  // CYCLES, ID: read-only
    }
}

uint32_t conv_acc_model_read(const conv_acc_regs_t *r, uint32_t offset) {
    switch (offset) {
        case CONV_ACC_CTRL: return r->ctrl;
        case CONV_ACC_STATUS: return r->status;
        case CONV_ACC_SRC: return r->src;
        case CONV_ACC_WGT: return r->wgt;
        case CONV_ACC_DST: return r->dst;
        case CONV_ACC_SCALE: return r->scale;
        case CONV_ACC_BIAS: return r->bias;
        case CONV_ACC_DIM_HW: return r->dim_hw;
        case CONV_ACC_DIM_CK: return r->dim_ck;
        case CONV_ACC_PAD: return r->pad;
        case CONV_ACC_SHIFT: return r->shift;
        case CONV_ACC_CLIP_MIN: return r->clip_min;
        case CONV_ACC_CLIP_MAX: return r->clip_max;
        case CONV_ACC_FLAGS: return r->flags;
        case CONV_ACC_CYCLES: return r->cycles;
        case CONV_ACC_ID: return CONV_ACC_ID_VALUE;
        default: return 0;
    }
}

int conv_acc_model_irq(const conv_acc_regs_t *r) {
    return (r->status & CONV_ACC_STATUS_DONE) && (r->ctrl & CONV_ACC_CTRL_IRQ_EN);
}

void conv_acc_pack_weights(int8_t *dst, const int8_t *oihw, uint32_t c, uint32_t k) {
    uint32_t g_n = (k + CONV_ACC_NUM_PE - 1) / CONV_ACC_NUM_PE;
    for (uint32_t g = 0; g < g_n; g++)
        for (uint32_t ci = 0; ci < c; ci++)
            for (uint32_t f = 0; f < 9; f++)
                for (uint32_t j = 0; j < CONV_ACC_NUM_PE; j++) {
                    uint32_t ko = g * CONV_ACC_NUM_PE + j;
                    dst[((g * c + ci) * 9 + f) * 4 + j] = (ko < k) ? oihw[(ko * c + ci) * 9 + f] : 0;
                }
}
