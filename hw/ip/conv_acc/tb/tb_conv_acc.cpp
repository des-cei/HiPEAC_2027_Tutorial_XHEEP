// Standalone Verilator testbench for conv_acc: RTL vs the bit-exact C model.
//
// Every bus access the testbench makes to the RTL is mirrored into the C model
// (model/conv_acc_model.c). After each run the testbench compares, word by word, the whole
// 32 KiB L1 (outputs and no stray writes), STATUS, CYCLES and the interrupt line.
//
// Plusargs: +cases=<n random cases> (default 200)  +seed=<n>  +trace (waveform.fst)
#include <cinttypes>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include "Vconv_acc.h"
#include "verilated.h"
#include "verilated_fst_c.h"

#include "conv_acc_model.h"

static const uint32_t L1_BASE = CONV_ACC_L1_OFFSET;
static const uint32_t L1_SIZE = CONV_ACC_L1_SIZE;

static Vconv_acc *dut;
static VerilatedFstC *trace;
static uint64_t cycle;
static conv_acc_regs_t mregs;      // C model registers
static uint8_t ml1[L1_SIZE];       // C model L1
static int failures;

// ------------------------------------------------------------------------------- utilities
static uint64_t rng_state = 0x2027C0FFEEULL;
static uint32_t rnd() {
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 7;
    rng_state ^= rng_state << 17;
    return (uint32_t)(rng_state >> 16);
}
static uint32_t rnd_range(uint32_t lo, uint32_t hi) { return lo + rnd() % (hi - lo + 1); }

#define FAIL(...)                                  \
    do {                                           \
        printf("  FAIL @cycle %" PRIu64 ": ", cycle); \
        printf(__VA_ARGS__);                       \
        printf("\n");                              \
        failures++;                                \
    } while (0)

static void tick() {
    dut->clk_i = 1;
    dut->eval();
    if (trace) trace->dump(10 * cycle + 5);
    dut->clk_i = 0;
    dut->eval();
    if (trace) trace->dump(10 * cycle + 10);
    cycle++;
}

// One OBI transaction (X-HEEP flavour): gnt in the same cycle, rvalid/rdata one cycle later.
// Transactions issued back to back are pipelined (one per cycle).
static uint32_t bus(bool we, uint32_t addr, uint32_t wdata = 0, uint8_t be = 0xF) {
    dut->req_i = 1;
    dut->we_i = we;
    dut->be_i = be;
    dut->addr_i = addr;
    dut->wdata_i = wdata;
    dut->eval();
    if (!dut->gnt_o) FAIL("no gnt for addr 0x%08x", addr);
    tick();
    dut->req_i = 0;
    dut->eval();
    if (!dut->rvalid_o) FAIL("no rvalid for addr 0x%08x", addr);
    return dut->rdata_o;
}

static void idle(int n = 1) {
    dut->req_i = 0;
    for (int i = 0; i < n; i++) {
        tick();
        if (dut->rvalid_o) FAIL("rvalid without request");
    }
}

// register access mirrored into the model
static void reg_wr(uint32_t off, uint32_t v) {
    bus(true, off, v);
    conv_acc_model_write(&mregs, ml1, off, v);
}
static uint32_t reg_rd(uint32_t off) { return bus(false, off); }

// L1 write mirrored into the model; byte, half-word and word accesses mixed at random
static void l1_write(uint32_t addr, const uint8_t *data, uint32_t n) {
    uint32_t i = 0;
    while (i < n) {
        uint32_t a = addr + i;
        uint32_t mode = rnd() % 3;
        uint32_t len = 1;
        if (mode == 2 && (a & 3) == 0 && n - i >= 4) len = 4;
        else if (mode >= 1 && (a & 1) == 0 && n - i >= 2) len = 2;
        uint32_t wdata = 0;
        uint8_t be = 0;
        for (uint32_t b = 0; b < len; b++) {
            uint32_t lane = (a + b) & 3;
            wdata |= (uint32_t)data[i + b] << (8 * lane);
            be |= 1u << lane;
            ml1[(a + b) % L1_SIZE] = data[i + b];
        }
        bus(true, L1_BASE + (a & ~3u), wdata, be);
        i += len;
    }
}

static void l1_write32(uint32_t addr, const int32_t *v, uint32_t n) {
    l1_write(addr, reinterpret_cast<const uint8_t *>(v), 4 * n);  // little endian host
}

// Compare the whole L1 with the model; report the first differences.
static bool compare_l1(const char *what, uint32_t dst, uint32_t k, uint32_t oh, uint32_t ow) {
    int diffs = 0;
    for (uint32_t w = 0; w < L1_SIZE / 4; w++) {
        uint32_t got = bus(false, L1_BASE + 4 * w);
        uint32_t exp = 0;
        for (int b = 0; b < 4; b++) exp |= (uint32_t)ml1[4 * w + b] << (8 * b);
        if (got != exp) {
            for (int b = 0; b < 4 && diffs < 6; b++) {
                uint32_t a = 4 * w + b;
                uint8_t gb = got >> (8 * b), eb = exp >> (8 * b);
                if (gb == eb) continue;
                diffs++;
                if (a >= dst && a < dst + k * oh * ow) {
                    uint32_t o = a - dst;
                    FAIL("%s: L1[0x%04x] = 0x%02x, model 0x%02x (output k=%u oy=%u ox=%u)", what, a, gb, eb,
                         o / (oh * ow), (o / ow) % oh, o % ow);
                } else {
                    FAIL("%s: L1[0x%04x] = 0x%02x, model 0x%02x (outside the output tensor)", what, a, gb, eb);
                }
            }
            if (diffs >= 6) return false;
        }
    }
    return diffs == 0;
}

// Wait for DONE by polling STATUS; returns cycles from the START write.
static uint64_t wait_done(uint64_t t0, uint64_t timeout = 20000000) {
    while (cycle - t0 < timeout) {
        if (reg_rd(CONV_ACC_STATUS) & CONV_ACC_STATUS_DONE) return cycle - t0;
    }
    FAIL("timeout waiting for DONE");
    return 0;
}

// ------------------------------------------------------------------------------- one conv
struct Case {
    uint32_t c, h, w, k, pad;  // pad bits: top, bottom, left, right
    bool in_signed;
    uint32_t shift;
    int32_t cmin, cmax;
    bool big;  // full-range scale/bias: forces int32 wrap-around
    bool irq;
};

static bool run_case(const char *name, const Case &cs, bool verbose) {
    int fails0 = failures;
    uint32_t pt = cs.pad & 1, pb = (cs.pad >> 1) & 1, pl = (cs.pad >> 2) & 1, pr = (cs.pad >> 3) & 1;
    int32_t oh = (int32_t)(cs.h + pt + pb) - 2, ow = (int32_t)(cs.w + pl + pr) - 2;
    uint32_t g = (cs.k + 3) / 4;
    bool valid = cs.c > 0 && cs.k > 0 && oh > 0 && ow > 0;
    uint32_t in_n = cs.c * cs.h * cs.w, wgt_n = g * cs.c * 36, out_n = valid ? cs.k * oh * ow : 0;

    // layout: odd offsets for byte tensors, word-aligned weights/scale/bias
    uint32_t src = rnd_range(0, 3);
    uint32_t wgt = (src + in_n + 3) & ~3u;
    uint32_t sc = wgt + wgt_n;
    uint32_t bi = sc + 4 * cs.k;
    uint32_t dst = bi + 4 * cs.k + rnd_range(0, 3);
    if (dst + out_n > L1_SIZE) return true;  // does not fit: skip

    std::vector<uint8_t> x(in_n);
    for (auto &v : x) v = rnd();
    std::vector<int8_t> w_oihw(cs.k * cs.c * 9), packed(wgt_n);
    for (auto &v : w_oihw) v = (int8_t)rnd();
    conv_acc_pack_weights(packed.data(), w_oihw.data(), cs.c, cs.k);
    std::vector<int32_t> scale(cs.k), bias(cs.k);
    for (uint32_t i = 0; i < cs.k; i++) {
        scale[i] = cs.big ? (int32_t)rnd() ^ (int32_t)(rnd() << 16) : (int32_t)rnd_range(1, 1 << 14);
        bias[i] = cs.big ? (int32_t)rnd() ^ (int32_t)(rnd() << 16) : (int32_t)rnd_range(0, 1 << 21) - (1 << 20);
    }

    l1_write(src, x.data(), in_n);
    l1_write(wgt, reinterpret_cast<uint8_t *>(packed.data()), wgt_n);
    l1_write32(sc, scale.data(), cs.k);
    l1_write32(bi, bias.data(), cs.k);

    reg_wr(CONV_ACC_SRC, src);
    reg_wr(CONV_ACC_WGT, wgt);
    reg_wr(CONV_ACC_DST, dst);
    reg_wr(CONV_ACC_SCALE, sc);
    reg_wr(CONV_ACC_BIAS, bi);
    reg_wr(CONV_ACC_DIM_HW, cs.h | (cs.w << 16));
    reg_wr(CONV_ACC_DIM_CK, cs.c | (cs.k << 16));
    reg_wr(CONV_ACC_PAD, cs.pad);
    reg_wr(CONV_ACC_SHIFT, cs.shift);
    reg_wr(CONV_ACC_CLIP_MIN, (uint32_t)cs.cmin);
    reg_wr(CONV_ACC_CLIP_MAX, (uint32_t)cs.cmax);
    reg_wr(CONV_ACC_FLAGS, cs.in_signed ? CONV_ACC_FLAGS_IN_SIGNED : 0);

    uint64_t t0 = cycle;
    reg_wr(CONV_ACC_CTRL, CONV_ACC_CTRL_START | (cs.irq ? CONV_ACC_CTRL_IRQ_EN : 0));
    if (valid && !(reg_rd(CONV_ACC_STATUS) & CONV_ACC_STATUS_BUSY)) FAIL("%s: BUSY not set after START", name);
    if (dut->irq_o) FAIL("%s: irq high while busy", name);
    uint64_t lat = wait_done(t0);

    uint32_t st = reg_rd(CONV_ACC_STATUS), exp_st = conv_acc_model_read(&mregs, CONV_ACC_STATUS);
    if (st != exp_st) FAIL("%s: STATUS 0x%x, model 0x%x", name, st, exp_st);
    uint32_t cyc = reg_rd(CONV_ACC_CYCLES), exp_cyc = conv_acc_model_read(&mregs, CONV_ACC_CYCLES);
    if (cyc != exp_cyc) FAIL("%s: CYCLES %u, model %u", name, cyc, exp_cyc);
    if ((bool)dut->irq_o != cs.irq) FAIL("%s: irq_o=%d, expected %d", name, dut->irq_o, cs.irq);
    compare_l1(name, dst, cs.k, valid ? oh : 0, valid ? ow : 0);

    reg_wr(CONV_ACC_STATUS, CONV_ACC_STATUS_DONE | CONV_ACC_STATUS_ERR);  // W1C
    if (reg_rd(CONV_ACC_STATUS) != 0) FAIL("%s: STATUS not cleared by W1C", name);
    if (dut->irq_o) FAIL("%s: irq still high after clearing DONE", name);

    bool ok = failures == fails0;
    if (verbose || !ok)
        printf("%s %-10s C=%-2u H=%-2u W=%-2u K=%-2u pad=%x %s shift=%-2u clip=[%d,%d]%s -> %dx%d, CYCLES %u (START->DONE seen %" PRIu64 ")\n",
               ok ? "OK  " : "FAIL", name, cs.c, cs.h, cs.w, cs.k, cs.pad, cs.in_signed ? "s8" : "u8", cs.shift,
               cs.cmin, cs.cmax, cs.big ? " big" : "", oh, ow, cyc, lat);
    return ok;
}

// ------------------------------------------------------------------------------- directed tests
static void test_registers() {
    int f0 = failures;
    if (reg_rd(CONV_ACC_ID) != CONV_ACC_ID_VALUE) FAIL("ID = 0x%08x", reg_rd(CONV_ACC_ID));
    const uint32_t offs[] = {CONV_ACC_SRC, CONV_ACC_WGT, CONV_ACC_DST, CONV_ACC_SCALE, CONV_ACC_BIAS,
                             CONV_ACC_DIM_HW, CONV_ACC_DIM_CK, CONV_ACC_PAD, CONV_ACC_SHIFT,
                             CONV_ACC_CLIP_MIN, CONV_ACC_CLIP_MAX, CONV_ACC_FLAGS, CONV_ACC_CYCLES, CONV_ACC_ID};
    for (uint32_t off : offs) reg_wr(off, rnd() ^ (rnd() << 16));
    reg_wr(CONV_ACC_CTRL, CONV_ACC_CTRL_IRQ_EN);  // no START
    for (uint32_t off = 0; off <= 0x44; off += 4) {
        uint32_t got = reg_rd(off), exp = conv_acc_model_read(&mregs, off);
        if (got != exp) FAIL("register 0x%02x reads 0x%08x, model 0x%08x", off, got, exp);
    }
    if (reg_rd(0xFFC) != 0) FAIL("unmapped register 0xFFC not 0");
    reg_wr(CONV_ACC_CTRL, 0);
    printf("%s registers: readback, masks, read-only CYCLES/ID, unmapped offsets\n", failures == f0 ? "OK  " : "FAIL");
}

// Bus access to L1 while busy: reads return 0 and set ERR, writes are dropped,
// configuration writes are ignored.
static void test_busy_lockout() {
    int f0 = failures;
    Case cs = {4, 8, 8, 8, 0xF, false, 12, 0, 255, false, false};
    // set up a normal run first (reuses run_case data placement by running it once)
    run_case("prep", cs, false);
    uint32_t src = conv_acc_model_read(&mregs, CONV_ACC_SRC);
    reg_wr(CONV_ACC_CTRL, CONV_ACC_CTRL_START);
    idle(3);
    if (bus(false, L1_BASE + 0x40) != 0) FAIL("L1 read while busy did not return 0");
    bus(true, L1_BASE + 0x40, 0xDEADBEEF);                 // must be dropped (model not updated)
    bus(true, CONV_ACC_SRC, src + 0x100);                  // config write ignored while busy
    if (!(reg_rd(CONV_ACC_STATUS) & CONV_ACC_STATUS_ERR)) FAIL("ERR not set by L1 access while busy");
    bus(true, CONV_ACC_CTRL, CONV_ACC_CTRL_START);         // START while busy ignored
    uint64_t t0 = cycle;
    wait_done(t0);
    if (reg_rd(CONV_ACC_SRC) != src) FAIL("SRC changed by a write while busy");
    uint32_t st = reg_rd(CONV_ACC_STATUS);
    if (st != (CONV_ACC_STATUS_DONE | CONV_ACC_STATUS_ERR)) FAIL("STATUS 0x%x, expected DONE|ERR", st);
    uint32_t cyc = reg_rd(CONV_ACC_CYCLES);
    if (cyc != conv_acc_model_read(&mregs, CONV_ACC_CYCLES)) FAIL("CYCLES %u vs model %u", cyc, conv_acc_model_read(&mregs, CONV_ACC_CYCLES));
    compare_l1("lockout", 0, 0, 0, 0);
    reg_wr(CONV_ACC_STATUS, CONV_ACC_STATUS_DONE | CONV_ACC_STATUS_ERR);
    printf("%s busy lockout: L1 reads 0 + ERR, L1/config writes dropped, START ignored\n", failures == f0 ? "OK  " : "FAIL");
}

int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    dut = new Vconv_acc;
    const char *arg;
    int n_random = 200;
    if (*(arg = Verilated::commandArgsPlusMatch("cases="))) n_random = atoi(arg + 7);
    if (*(arg = Verilated::commandArgsPlusMatch("seed="))) rng_state ^= strtoull(arg + 6, nullptr, 0) * 0x9E3779B97F4A7C15ULL;
    if (*Verilated::commandArgsPlusMatch("trace")) {
        Verilated::traceEverOn(true);
        trace = new VerilatedFstC;
        dut->trace(trace, 99);
        trace->open("waveform.fst");
    }

    // reset
    dut->clk_i = 0;
    dut->rst_ni = 0;
    dut->req_i = 0;
    dut->eval();
    idle(4);
    dut->rst_ni = 1;
    idle(2);

    // identical random initial L1 in RTL and model
    memset(&mregs, 0, sizeof(mregs));
    for (uint32_t w = 0; w < L1_SIZE / 4; w++) {
        uint32_t v = rnd() ^ (rnd() << 16);
        bus(true, L1_BASE + 4 * w, v);
        for (int b = 0; b < 4; b++) ml1[4 * w + b] = v >> (8 * b);
    }

    test_registers();

    // directed convolutions (same shapes as the C model's TVM test + the tiny_cnn layers)
    const struct { const char *name; Case cs; } directed[] = {
        {"1px", {1, 3, 3, 1, 0x0, false, 0, 0, 255, false, true}},
        {"same", {3, 8, 8, 4, 0xF, false, 12, 0, 255, false, false}},
        {"k6", {5, 7, 6, 6, 0xF, false, 10, 0, 255, false, true}},
        {"asym-s8", {4, 9, 5, 7, 0x9, true, 9, -128, 127, false, false}},
        {"shift0", {2, 6, 6, 3, 0x6, true, 0, -128, 127, false, false}},
        {"wrap", {8, 10, 10, 8, 0xF, false, 31, 0, 255, true, false}},
        {"invalid", {0, 4, 4, 4, 0xF, false, 0, 0, 255, false, true}},
        {"tiny-c1", {1, 16, 16, 8, 0xF, false, 16, 0, 255, false, false}},
        {"tiny-c2", {8, 16, 16, 16, 0xF, false, 16, 0, 255, false, true}},
        {"tiny-c3", {16, 8, 8, 16, 0xF, false, 16, 0, 255, false, false}},
    };
    for (const auto &d : directed) run_case(d.name, d.cs, true);

    test_busy_lockout();

    int ok_random = 0, run_random = 0;
    for (int i = 0; i < n_random; i++) {
        Case cs;
        cs.c = rnd_range(1, 8);
        cs.k = rnd_range(1, 12);
        cs.h = rnd_range(1, 12);
        cs.w = rnd_range(1, 12);
        cs.pad = rnd() & 0xF;
        cs.in_signed = rnd() & 1;
        cs.shift = rnd_range(0, 31);
        bool s8 = rnd() & 1;
        cs.cmin = s8 ? -128 : 0;
        cs.cmax = s8 ? 127 : 255;
        cs.big = rnd() & 1;
        cs.irq = rnd() & 1;
        char nm[16];
        snprintf(nm, sizeof nm, "rnd%d", i);
        run_random++;
        if (run_case(nm, cs, false)) ok_random++;
    }
    printf("%s random: %d/%d cases\n", ok_random == run_random ? "OK  " : "FAIL", ok_random, run_random);

    if (trace) trace->close();
    delete dut;
    if (failures) {
        printf("❌ conv_acc RTL != C model: %d failure(s), %" PRIu64 " cycles simulated\n", failures, cycle);
        return 1;
    }
    printf("✅ conv_acc RTL == C model (bit exact, cycle exact): %zu directed + %d random cases, %" PRIu64 " cycles simulated\n",
           sizeof(directed) / sizeof(directed[0]), run_random, cycle);
    return 0;
}
