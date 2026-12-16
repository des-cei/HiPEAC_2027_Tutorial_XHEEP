// MATCH runtime hooks for X-HEEP: the C functions the xheep MatchTarget names in
// match_target/xheep/target.py (init, timestamps). Implemented with the X-HEEP SDK.
#ifndef XHEEP_MATCH_H
#define XHEEP_MATCH_H

#include <stdint.h>

// Called at the start of main() (MatchTarget.init_funcs).
void xheep_match_init(void);

// Cycle counter used for MATCH's per-layer profiling (start/end_get_timestamp_api).
uint32_t xheep_match_cycles(void);

// Compares the model output with the golden output and exits with a non-zero value on a
// mismatch (MatchModel handle_out_fn). Generated per app by match_target/compile.py.
void xheep_match_check_output(int *out, int n, int status);

// Extra report printed after the output check (weak, empty by default; conv_acc_match.c
// prints the accelerator runs).
void xheep_match_report(void);

#endif  // XHEEP_MATCH_H
