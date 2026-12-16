// MATCH runtime hooks for X-HEEP (see xheep_match.h).
#include "xheep_match.h"

#include "timer_sdk.h"

void xheep_match_init(void) {
    // rv_timer counting clock cycles, used by MATCH's per-layer profiling
    timer_cycles_init();
    timer_start();
}

uint32_t xheep_match_cycles(void) { return timer_get_cycles(); }

__attribute__((weak)) void xheep_match_report(void) {}
