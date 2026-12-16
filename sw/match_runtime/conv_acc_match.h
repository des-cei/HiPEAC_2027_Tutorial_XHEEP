// MATCH hooks for the conv_acc execution module (names set in match_target/conv_acc/module.py
// and target.py). Built on the bare-metal driver sw/external/lib/drivers/conv_acc.
//
// For every offloaded layer the code MATCH generates does, per tile:
//   conv_acc_match_transfer(LOAD) for input, weights, scale, bias   XHEEP_L2 -> CONV_ACC_L1 (DMA)
//   conv_acc_match_compute_tile()                                   program + start conv_acc
//   conv_acc_match_wait()                                           sleep until the done irq
//   conv_acc_match_transfer(STORE) for the output                   CONV_ACC_L1 -> XHEEP_L2 (DMA)
#ifndef CONV_ACC_MATCH_H
#define CONV_ACC_MATCH_H

#include <stdint.h>

#include <match/ctx.h>

// MatchTarget.init_funcs: DMA SDK + conv_acc interrupt (PLIC).
void conv_acc_match_init(void);

// MemoryApis.init_memory["CONV_ACC_L1"]: base address of conv_acc's private L1 in the SoC map.
void *conv_acc_match_l1_base(MatchCtx *ctx);

// MemoryApis.mem_transfer: copy one tile between the host memory and L1 (blocking).
// Returns the number of bytes moved.
int conv_acc_match_transfer(MatchCtx *ctx, MatchTensor *tensor, void *ext_pt, void *int_pt,
                            int match_transfer_type, int ext_mem, int int_mem);

// ComputationalApis.compute_tile: program conv_acc with the tiles now in L1 and start it.
void conv_acc_match_compute_tile(MatchCtx *ctx);

// SyncApis.wait_tile_computation: wait for the done interrupt.
void conv_acc_match_wait(MatchCtx *ctx);

#endif  // CONV_ACC_MATCH_H
