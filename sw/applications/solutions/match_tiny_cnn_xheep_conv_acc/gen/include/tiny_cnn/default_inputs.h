#ifndef __MATCH_tiny_cnn_DEFAULT_INPUTS_H__
#define __MATCH_tiny_cnn_DEFAULT_INPUTS_H__

#include <match/types.h>
#include <tiny_cnn/runtime.h>
#include <xheep_match.h>
#include <conv_acc_match.h>

#if defined(__tiny_cnn_GRAPH_input_UNUSED__)
extern const uint8_t * input_default;
#endif
extern const uint8_t  input_default[256];

#endif