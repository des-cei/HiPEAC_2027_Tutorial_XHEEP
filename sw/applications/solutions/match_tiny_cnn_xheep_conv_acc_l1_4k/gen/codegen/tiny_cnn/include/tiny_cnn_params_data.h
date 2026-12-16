#ifndef __MATCH_tiny_cnn_PARAMS_DATA_H__
#define __MATCH_tiny_cnn_PARAMS_DATA_H__

#include <match/types.h>
#include <nodes/tiny_cnn/main_0_data.h>
#include <nodes/tiny_cnn/main_1_data.h>
#include <nodes/tiny_cnn/main_2_data.h>

#define __MATCH_tiny_cnn_PARAM_ON_CHIP__ __attribute__((aligned(4)))

extern __MATCH_tiny_cnn_PARAM_ON_CHIP__ int8_t main_0_conv2d_arg_1_data_[72];
extern __MATCH_tiny_cnn_PARAM_ON_CHIP__ int main_0_multiply_arg_1_data_[8];
extern __MATCH_tiny_cnn_PARAM_ON_CHIP__ int main_0_add_arg_1_data_[8];
extern __MATCH_tiny_cnn_PARAM_ON_CHIP__ int8_t main_1_conv2d_arg_1_data_[1152];
extern __MATCH_tiny_cnn_PARAM_ON_CHIP__ int main_1_multiply_arg_1_data_[16];
extern __MATCH_tiny_cnn_PARAM_ON_CHIP__ int main_1_add_arg_1_data_[16];
extern __MATCH_tiny_cnn_PARAM_ON_CHIP__ int8_t main_2_conv2d_arg_1_data_[2304];
extern __MATCH_tiny_cnn_PARAM_ON_CHIP__ int main_2_multiply_arg_1_data_[16];
extern __MATCH_tiny_cnn_PARAM_ON_CHIP__ int main_2_add_arg_1_data_[16];
extern __MATCH_tiny_cnn_PARAM_ON_CHIP__ int8_t p12_data_[2560];
extern __MATCH_tiny_cnn_PARAM_ON_CHIP__ int p13_data_[10];

#endif