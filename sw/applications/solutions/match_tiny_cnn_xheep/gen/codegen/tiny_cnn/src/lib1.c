// tvm target: c -keys=riscv_cpu,cpu -device=riscv_cpu
#define TVM_EXPORTS
#include "tvm/runtime/c_runtime_api.h"
#include "tvm/runtime/c_backend_api.h"
#include <math.h>
#include <stdbool.h>
#ifdef __cplusplus
extern "C"
#endif
TVM_DLL int32_t tvmgen_tiny_cnn_fused_layout_transform(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle);
#ifdef __cplusplus
extern "C"
#endif
TVM_DLL int32_t tvmgen_tiny_cnn_fused_layout_transform_nn_batch_flatten(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle);
#ifdef __cplusplus
extern "C"
#endif
TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle);
#ifdef __cplusplus
extern "C"
#endif
TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle);
#ifdef __cplusplus
extern "C"
#endif
TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle);
#ifdef __cplusplus
extern "C"
#endif
TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle);
#ifdef __cplusplus
extern "C"
#endif
TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_max_pool2d(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle);
#ifdef __cplusplus
extern "C"
#endif
TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_max_pool2d_1(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle);
#ifdef __cplusplus
extern "C"
#endif
TVM_DLL int32_t tvmgen_tiny_cnn_fused_layout_transform(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle) {
  int32_t p0_code = arg_type_ids[0];
  int32_t T_layout_trans_code = arg_type_ids[1];
  void* p0 = (((TVMValue*)args)[0].v_handle);
  void* T_layout_trans = (((TVMValue*)args)[1].v_handle);
  void* p0_1 = (((DLTensor*)p0)[0].data);
  void* tvmgen_tiny_cnn_fused_layout_transform_p0_shape = (((DLTensor*)p0)[0].shape);
  void* tvmgen_tiny_cnn_fused_layout_transform_p0_strides = (((DLTensor*)p0)[0].strides);
  int32_t dev_id = (((DLTensor*)p0)[0].device.device_id);
  void* T_layout_trans_1 = (((DLTensor*)T_layout_trans)[0].data);
  void* tvmgen_tiny_cnn_fused_layout_transform_T_layout_trans_shape = (((DLTensor*)T_layout_trans)[0].shape);
  void* tvmgen_tiny_cnn_fused_layout_transform_T_layout_trans_strides = (((DLTensor*)T_layout_trans)[0].strides);
  if (!(tvmgen_tiny_cnn_fused_layout_transform_p0_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_layout_transform_T_layout_trans_strides == NULL)) {
  }
  for (int32_t ax0_ax1_fused_ax2_fused = 0; ax0_ax1_fused_ax2_fused < 16; ++ax0_ax1_fused_ax2_fused) {
    for (int32_t ax3 = 0; ax3 < 16; ++ax3) {
      int32_t cse_var_1 = ((ax0_ax1_fused_ax2_fused * 16) + ax3);
      ((uint8_t*)T_layout_trans_1)[cse_var_1] = ((uint8_t*)p0_1)[cse_var_1];
    }
  }
  return 0;
}

#ifdef __cplusplus
extern "C"
#endif
TVM_DLL int32_t tvmgen_tiny_cnn_fused_layout_transform_nn_batch_flatten(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle) {
  int32_t p0_code = arg_type_ids[0];
  int32_t tensor_code = arg_type_ids[1];
  void* p0 = (((TVMValue*)args)[0].v_handle);
  void* tensor = (((TVMValue*)args)[1].v_handle);
  void* p0_1 = (((DLTensor*)p0)[0].data);
  void* tvmgen_tiny_cnn_fused_layout_transform_nn_batch_flatten_p0_shape = (((DLTensor*)p0)[0].shape);
  void* tvmgen_tiny_cnn_fused_layout_transform_nn_batch_flatten_p0_strides = (((DLTensor*)p0)[0].strides);
  int32_t dev_id = (((DLTensor*)p0)[0].device.device_id);
  void* tensor_1 = (((DLTensor*)tensor)[0].data);
  void* tvmgen_tiny_cnn_fused_layout_transform_nn_batch_flatten_tensor_shape = (((DLTensor*)tensor)[0].shape);
  void* tvmgen_tiny_cnn_fused_layout_transform_nn_batch_flatten_tensor_strides = (((DLTensor*)tensor)[0].strides);
  if (!(tvmgen_tiny_cnn_fused_layout_transform_nn_batch_flatten_p0_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_layout_transform_nn_batch_flatten_tensor_strides == NULL)) {
  }
  for (int32_t ax1_outer = 0; ax1_outer < 16; ++ax1_outer) {
    for (int32_t ax1_inner = 0; ax1_inner < 16; ++ax1_inner) {
      ((uint8_t*)tensor_1)[((ax1_outer * 16) + ax1_inner)] = ((uint8_t*)p0_1)[((((ax1_outer >> 2) * 64) + (ax1_inner * 4)) + (ax1_outer & 3))];
    }
  }
  return 0;
}

#ifdef __cplusplus
extern "C"
#endif
TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle) {
  int32_t p0_code = arg_type_ids[0];
  int32_t p1_code = arg_type_ids[1];
  int32_t p2_code = arg_type_ids[2];
  int32_t p3_code = arg_type_ids[3];
  int32_t T_cast_code = arg_type_ids[4];
  void* p0 = (((TVMValue*)args)[0].v_handle);
  void* p1 = (((TVMValue*)args)[1].v_handle);
  void* p2 = (((TVMValue*)args)[2].v_handle);
  void* p3 = (((TVMValue*)args)[3].v_handle);
  void* T_cast = (((TVMValue*)args)[4].v_handle);
  void* p0_1 = (((DLTensor*)p0)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_p0_shape = (((DLTensor*)p0)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_p0_strides = (((DLTensor*)p0)[0].strides);
  int32_t dev_id = (((DLTensor*)p0)[0].device.device_id);
  void* p1_1 = (((DLTensor*)p1)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_p1_shape = (((DLTensor*)p1)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_p1_strides = (((DLTensor*)p1)[0].strides);
  void* p2_1 = (((DLTensor*)p2)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_p2_shape = (((DLTensor*)p2)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_p2_strides = (((DLTensor*)p2)[0].strides);
  void* p3_1 = (((DLTensor*)p3)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_p3_shape = (((DLTensor*)p3)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_p3_strides = (((DLTensor*)p3)[0].strides);
  void* T_cast_1 = (((DLTensor*)T_cast)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_T_cast_shape = (((DLTensor*)T_cast)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_T_cast_strides = (((DLTensor*)T_cast)[0].strides);
  if (!(tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_p0_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_p1_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_p2_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_p3_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_T_cast_strides == NULL)) {
  }
  uint8_t data_pad[324];
  for (int32_t i0_i1_fused_i2_fused = 0; i0_i1_fused_i2_fused < 18; ++i0_i1_fused_i2_fused) {
    for (int32_t i3 = 0; i3 < 18; ++i3) {
      data_pad[((i0_i1_fused_i2_fused * 18) + i3)] = (((((1 <= i0_i1_fused_i2_fused) && (i0_i1_fused_i2_fused < 17)) && (1 <= i3)) && (i3 < 17)) ? ((uint8_t*)p0_1)[(((i0_i1_fused_i2_fused * 16) + i3) - 17)] : (uint8_t)0);
    }
  }
  for (int32_t ax0_ax1_fused_ax2_fused = 0; ax0_ax1_fused_ax2_fused < 32; ++ax0_ax1_fused_ax2_fused) {
    int32_t conv2d_NCHWc_global[64];
    for (int32_t oc_block_c_init = 0; oc_block_c_init < 4; ++oc_block_c_init) {
      conv2d_NCHWc_global[oc_block_c_init] = 0;
    }
    for (int32_t oc_block_c_init_1 = 0; oc_block_c_init_1 < 4; ++oc_block_c_init_1) {
      conv2d_NCHWc_global[(oc_block_c_init_1 + 4)] = 0;
    }
    for (int32_t oc_block_c_init_2 = 0; oc_block_c_init_2 < 4; ++oc_block_c_init_2) {
      conv2d_NCHWc_global[(oc_block_c_init_2 + 8)] = 0;
    }
    for (int32_t oc_block_c_init_3 = 0; oc_block_c_init_3 < 4; ++oc_block_c_init_3) {
      conv2d_NCHWc_global[(oc_block_c_init_3 + 12)] = 0;
    }
    for (int32_t oc_block_c_init_4 = 0; oc_block_c_init_4 < 4; ++oc_block_c_init_4) {
      conv2d_NCHWc_global[(oc_block_c_init_4 + 16)] = 0;
    }
    for (int32_t oc_block_c_init_5 = 0; oc_block_c_init_5 < 4; ++oc_block_c_init_5) {
      conv2d_NCHWc_global[(oc_block_c_init_5 + 20)] = 0;
    }
    for (int32_t oc_block_c_init_6 = 0; oc_block_c_init_6 < 4; ++oc_block_c_init_6) {
      conv2d_NCHWc_global[(oc_block_c_init_6 + 24)] = 0;
    }
    for (int32_t oc_block_c_init_7 = 0; oc_block_c_init_7 < 4; ++oc_block_c_init_7) {
      conv2d_NCHWc_global[(oc_block_c_init_7 + 28)] = 0;
    }
    for (int32_t oc_block_c_init_8 = 0; oc_block_c_init_8 < 4; ++oc_block_c_init_8) {
      conv2d_NCHWc_global[(oc_block_c_init_8 + 32)] = 0;
    }
    for (int32_t oc_block_c_init_9 = 0; oc_block_c_init_9 < 4; ++oc_block_c_init_9) {
      conv2d_NCHWc_global[(oc_block_c_init_9 + 36)] = 0;
    }
    for (int32_t oc_block_c_init_10 = 0; oc_block_c_init_10 < 4; ++oc_block_c_init_10) {
      conv2d_NCHWc_global[(oc_block_c_init_10 + 40)] = 0;
    }
    for (int32_t oc_block_c_init_11 = 0; oc_block_c_init_11 < 4; ++oc_block_c_init_11) {
      conv2d_NCHWc_global[(oc_block_c_init_11 + 44)] = 0;
    }
    for (int32_t oc_block_c_init_12 = 0; oc_block_c_init_12 < 4; ++oc_block_c_init_12) {
      conv2d_NCHWc_global[(oc_block_c_init_12 + 48)] = 0;
    }
    for (int32_t oc_block_c_init_13 = 0; oc_block_c_init_13 < 4; ++oc_block_c_init_13) {
      conv2d_NCHWc_global[(oc_block_c_init_13 + 52)] = 0;
    }
    for (int32_t oc_block_c_init_14 = 0; oc_block_c_init_14 < 4; ++oc_block_c_init_14) {
      conv2d_NCHWc_global[(oc_block_c_init_14 + 56)] = 0;
    }
    for (int32_t oc_block_c_init_15 = 0; oc_block_c_init_15 < 4; ++oc_block_c_init_15) {
      conv2d_NCHWc_global[(oc_block_c_init_15 + 60)] = 0;
    }
    for (int32_t kh = 0; kh < 3; ++kh) {
      for (int32_t kw = 0; kw < 3; ++kw) {
        for (int32_t oc_block_c = 0; oc_block_c < 4; ++oc_block_c) {
          conv2d_NCHWc_global[oc_block_c] = (conv2d_NCHWc_global[oc_block_c] + (((int32_t)data_pad[(((kh * 18) + ((ax0_ax1_fused_ax2_fused & 15) * 18)) + kw)]) * ((int32_t)((int8_t*)p1_1)[(((((ax0_ax1_fused_ax2_fused >> 4) * 36) + (kh * 12)) + (kw * 4)) + oc_block_c)])));
        }
        for (int32_t oc_block_c_1 = 0; oc_block_c_1 < 4; ++oc_block_c_1) {
          int32_t cse_var_1 = (oc_block_c_1 + 4);
          conv2d_NCHWc_global[cse_var_1] = (conv2d_NCHWc_global[cse_var_1] + (((int32_t)data_pad[((((kh * 18) + ((ax0_ax1_fused_ax2_fused & 15) * 18)) + kw) + 1)]) * ((int32_t)((int8_t*)p1_1)[(((((ax0_ax1_fused_ax2_fused >> 4) * 36) + (kh * 12)) + (kw * 4)) + oc_block_c_1)])));
        }
        for (int32_t oc_block_c_2 = 0; oc_block_c_2 < 4; ++oc_block_c_2) {
          int32_t cse_var_2 = (oc_block_c_2 + 8);
          conv2d_NCHWc_global[cse_var_2] = (conv2d_NCHWc_global[cse_var_2] + (((int32_t)data_pad[((((kh * 18) + ((ax0_ax1_fused_ax2_fused & 15) * 18)) + kw) + 2)]) * ((int32_t)((int8_t*)p1_1)[(((((ax0_ax1_fused_ax2_fused >> 4) * 36) + (kh * 12)) + (kw * 4)) + oc_block_c_2)])));
        }
        for (int32_t oc_block_c_3 = 0; oc_block_c_3 < 4; ++oc_block_c_3) {
          int32_t cse_var_3 = (oc_block_c_3 + 12);
          conv2d_NCHWc_global[cse_var_3] = (conv2d_NCHWc_global[cse_var_3] + (((int32_t)data_pad[((((kh * 18) + ((ax0_ax1_fused_ax2_fused & 15) * 18)) + kw) + 3)]) * ((int32_t)((int8_t*)p1_1)[(((((ax0_ax1_fused_ax2_fused >> 4) * 36) + (kh * 12)) + (kw * 4)) + oc_block_c_3)])));
        }
        for (int32_t oc_block_c_4 = 0; oc_block_c_4 < 4; ++oc_block_c_4) {
          int32_t cse_var_4 = (oc_block_c_4 + 16);
          conv2d_NCHWc_global[cse_var_4] = (conv2d_NCHWc_global[cse_var_4] + (((int32_t)data_pad[((((kh * 18) + ((ax0_ax1_fused_ax2_fused & 15) * 18)) + kw) + 4)]) * ((int32_t)((int8_t*)p1_1)[(((((ax0_ax1_fused_ax2_fused >> 4) * 36) + (kh * 12)) + (kw * 4)) + oc_block_c_4)])));
        }
        for (int32_t oc_block_c_5 = 0; oc_block_c_5 < 4; ++oc_block_c_5) {
          int32_t cse_var_5 = (oc_block_c_5 + 20);
          conv2d_NCHWc_global[cse_var_5] = (conv2d_NCHWc_global[cse_var_5] + (((int32_t)data_pad[((((kh * 18) + ((ax0_ax1_fused_ax2_fused & 15) * 18)) + kw) + 5)]) * ((int32_t)((int8_t*)p1_1)[(((((ax0_ax1_fused_ax2_fused >> 4) * 36) + (kh * 12)) + (kw * 4)) + oc_block_c_5)])));
        }
        for (int32_t oc_block_c_6 = 0; oc_block_c_6 < 4; ++oc_block_c_6) {
          int32_t cse_var_6 = (oc_block_c_6 + 24);
          conv2d_NCHWc_global[cse_var_6] = (conv2d_NCHWc_global[cse_var_6] + (((int32_t)data_pad[((((kh * 18) + ((ax0_ax1_fused_ax2_fused & 15) * 18)) + kw) + 6)]) * ((int32_t)((int8_t*)p1_1)[(((((ax0_ax1_fused_ax2_fused >> 4) * 36) + (kh * 12)) + (kw * 4)) + oc_block_c_6)])));
        }
        for (int32_t oc_block_c_7 = 0; oc_block_c_7 < 4; ++oc_block_c_7) {
          int32_t cse_var_7 = (oc_block_c_7 + 28);
          conv2d_NCHWc_global[cse_var_7] = (conv2d_NCHWc_global[cse_var_7] + (((int32_t)data_pad[((((kh * 18) + ((ax0_ax1_fused_ax2_fused & 15) * 18)) + kw) + 7)]) * ((int32_t)((int8_t*)p1_1)[(((((ax0_ax1_fused_ax2_fused >> 4) * 36) + (kh * 12)) + (kw * 4)) + oc_block_c_7)])));
        }
        for (int32_t oc_block_c_8 = 0; oc_block_c_8 < 4; ++oc_block_c_8) {
          int32_t cse_var_8 = (oc_block_c_8 + 32);
          conv2d_NCHWc_global[cse_var_8] = (conv2d_NCHWc_global[cse_var_8] + (((int32_t)data_pad[((((kh * 18) + ((ax0_ax1_fused_ax2_fused & 15) * 18)) + kw) + 8)]) * ((int32_t)((int8_t*)p1_1)[(((((ax0_ax1_fused_ax2_fused >> 4) * 36) + (kh * 12)) + (kw * 4)) + oc_block_c_8)])));
        }
        for (int32_t oc_block_c_9 = 0; oc_block_c_9 < 4; ++oc_block_c_9) {
          int32_t cse_var_9 = (oc_block_c_9 + 36);
          conv2d_NCHWc_global[cse_var_9] = (conv2d_NCHWc_global[cse_var_9] + (((int32_t)data_pad[((((kh * 18) + ((ax0_ax1_fused_ax2_fused & 15) * 18)) + kw) + 9)]) * ((int32_t)((int8_t*)p1_1)[(((((ax0_ax1_fused_ax2_fused >> 4) * 36) + (kh * 12)) + (kw * 4)) + oc_block_c_9)])));
        }
        for (int32_t oc_block_c_10 = 0; oc_block_c_10 < 4; ++oc_block_c_10) {
          int32_t cse_var_10 = (oc_block_c_10 + 40);
          conv2d_NCHWc_global[cse_var_10] = (conv2d_NCHWc_global[cse_var_10] + (((int32_t)data_pad[((((kh * 18) + ((ax0_ax1_fused_ax2_fused & 15) * 18)) + kw) + 10)]) * ((int32_t)((int8_t*)p1_1)[(((((ax0_ax1_fused_ax2_fused >> 4) * 36) + (kh * 12)) + (kw * 4)) + oc_block_c_10)])));
        }
        for (int32_t oc_block_c_11 = 0; oc_block_c_11 < 4; ++oc_block_c_11) {
          int32_t cse_var_11 = (oc_block_c_11 + 44);
          conv2d_NCHWc_global[cse_var_11] = (conv2d_NCHWc_global[cse_var_11] + (((int32_t)data_pad[((((kh * 18) + ((ax0_ax1_fused_ax2_fused & 15) * 18)) + kw) + 11)]) * ((int32_t)((int8_t*)p1_1)[(((((ax0_ax1_fused_ax2_fused >> 4) * 36) + (kh * 12)) + (kw * 4)) + oc_block_c_11)])));
        }
        for (int32_t oc_block_c_12 = 0; oc_block_c_12 < 4; ++oc_block_c_12) {
          int32_t cse_var_12 = (oc_block_c_12 + 48);
          conv2d_NCHWc_global[cse_var_12] = (conv2d_NCHWc_global[cse_var_12] + (((int32_t)data_pad[((((kh * 18) + ((ax0_ax1_fused_ax2_fused & 15) * 18)) + kw) + 12)]) * ((int32_t)((int8_t*)p1_1)[(((((ax0_ax1_fused_ax2_fused >> 4) * 36) + (kh * 12)) + (kw * 4)) + oc_block_c_12)])));
        }
        for (int32_t oc_block_c_13 = 0; oc_block_c_13 < 4; ++oc_block_c_13) {
          int32_t cse_var_13 = (oc_block_c_13 + 52);
          conv2d_NCHWc_global[cse_var_13] = (conv2d_NCHWc_global[cse_var_13] + (((int32_t)data_pad[((((kh * 18) + ((ax0_ax1_fused_ax2_fused & 15) * 18)) + kw) + 13)]) * ((int32_t)((int8_t*)p1_1)[(((((ax0_ax1_fused_ax2_fused >> 4) * 36) + (kh * 12)) + (kw * 4)) + oc_block_c_13)])));
        }
        for (int32_t oc_block_c_14 = 0; oc_block_c_14 < 4; ++oc_block_c_14) {
          int32_t cse_var_14 = (oc_block_c_14 + 56);
          conv2d_NCHWc_global[cse_var_14] = (conv2d_NCHWc_global[cse_var_14] + (((int32_t)data_pad[((((kh * 18) + ((ax0_ax1_fused_ax2_fused & 15) * 18)) + kw) + 14)]) * ((int32_t)((int8_t*)p1_1)[(((((ax0_ax1_fused_ax2_fused >> 4) * 36) + (kh * 12)) + (kw * 4)) + oc_block_c_14)])));
        }
        for (int32_t oc_block_c_15 = 0; oc_block_c_15 < 4; ++oc_block_c_15) {
          int32_t cse_var_15 = (oc_block_c_15 + 60);
          conv2d_NCHWc_global[cse_var_15] = (conv2d_NCHWc_global[cse_var_15] + (((int32_t)data_pad[((((kh * 18) + ((ax0_ax1_fused_ax2_fused & 15) * 18)) + kw) + 15)]) * ((int32_t)((int8_t*)p1_1)[(((((ax0_ax1_fused_ax2_fused >> 4) * 36) + (kh * 12)) + (kw * 4)) + oc_block_c_15)])));
        }
      }
    }
    for (int32_t ax3_inner = 0; ax3_inner < 16; ++ax3_inner) {
      for (int32_t ax4 = 0; ax4 < 4; ++ax4) {
        int32_t cse_var_17 = (ax3_inner * 4);
        int32_t cse_var_16 = (((ax0_ax1_fused_ax2_fused >> 4) * 4) + ax4);
        int32_t v_ = ((conv2d_NCHWc_global[(cse_var_17 + ax4)] * ((int32_t*)p2_1)[cse_var_16]) + ((int32_t*)p3_1)[cse_var_16]) >> 16;
        int32_t v__1 = (v_) < (255) ? (v_) : (255);
        ((uint8_t*)T_cast_1)[(((ax0_ax1_fused_ax2_fused * 64) + cse_var_17) + ax4)] = ((uint8_t)((v__1) > (0) ? (v__1) : (0)));
      }
    }
  }
  return 0;
}

#ifdef __cplusplus
extern "C"
#endif
TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle) {
  int32_t p0_code = arg_type_ids[0];
  int32_t p1_code = arg_type_ids[1];
  int32_t p2_code = arg_type_ids[2];
  int32_t p3_code = arg_type_ids[3];
  int32_t T_cast_code = arg_type_ids[4];
  void* p0 = (((TVMValue*)args)[0].v_handle);
  void* p1 = (((TVMValue*)args)[1].v_handle);
  void* p2 = (((TVMValue*)args)[2].v_handle);
  void* p3 = (((TVMValue*)args)[3].v_handle);
  void* T_cast = (((TVMValue*)args)[4].v_handle);
  void* p0_1 = (((DLTensor*)p0)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1_p0_shape = (((DLTensor*)p0)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1_p0_strides = (((DLTensor*)p0)[0].strides);
  int32_t dev_id = (((DLTensor*)p0)[0].device.device_id);
  void* p1_1 = (((DLTensor*)p1)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1_p1_shape = (((DLTensor*)p1)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1_p1_strides = (((DLTensor*)p1)[0].strides);
  void* p2_1 = (((DLTensor*)p2)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1_p2_shape = (((DLTensor*)p2)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1_p2_strides = (((DLTensor*)p2)[0].strides);
  void* p3_1 = (((DLTensor*)p3)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1_p3_shape = (((DLTensor*)p3)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1_p3_strides = (((DLTensor*)p3)[0].strides);
  void* T_cast_1 = (((DLTensor*)T_cast)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1_T_cast_shape = (((DLTensor*)T_cast)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1_T_cast_strides = (((DLTensor*)T_cast)[0].strides);
  if (!(tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1_p0_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1_p1_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1_p2_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1_p3_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1_T_cast_strides == NULL)) {
  }
  void* data_pad = TVMBackendAllocWorkspace(1, dev_id, (uint64_t)2592, 1, 8);
  if (data_pad == NULL) {
    return -1;
  }
  for (int32_t i0_i1_fused_i2_fused = 0; i0_i1_fused_i2_fused < 36; ++i0_i1_fused_i2_fused) {
    for (int32_t i3 = 0; i3 < 18; ++i3) {
      for (int32_t i4 = 0; i4 < 4; ++i4) {
        int32_t cse_var_2 = (i0_i1_fused_i2_fused % 18);
        int32_t cse_var_1 = (i3 * 4);
        ((uint8_t*)data_pad)[(((i0_i1_fused_i2_fused * 72) + cse_var_1) + i4)] = (((((1 <= cse_var_2) && (cse_var_2 < 17)) && (1 <= i3)) && (i3 < 17)) ? ((uint8_t*)p0_1)[((((((i0_i1_fused_i2_fused / 18) * 1024) + (cse_var_2 * 64)) + cse_var_1) + i4) - 68)] : (uint8_t)0);
      }
    }
  }
  for (int32_t ax0_ax1_fused_ax2_fused = 0; ax0_ax1_fused_ax2_fused < 64; ++ax0_ax1_fused_ax2_fused) {
    int32_t conv2d_NCHWc_global[64];
    for (int32_t oc_block_c_init = 0; oc_block_c_init < 4; ++oc_block_c_init) {
      conv2d_NCHWc_global[oc_block_c_init] = 0;
    }
    for (int32_t oc_block_c_init_1 = 0; oc_block_c_init_1 < 4; ++oc_block_c_init_1) {
      conv2d_NCHWc_global[(oc_block_c_init_1 + 4)] = 0;
    }
    for (int32_t oc_block_c_init_2 = 0; oc_block_c_init_2 < 4; ++oc_block_c_init_2) {
      conv2d_NCHWc_global[(oc_block_c_init_2 + 8)] = 0;
    }
    for (int32_t oc_block_c_init_3 = 0; oc_block_c_init_3 < 4; ++oc_block_c_init_3) {
      conv2d_NCHWc_global[(oc_block_c_init_3 + 12)] = 0;
    }
    for (int32_t oc_block_c_init_4 = 0; oc_block_c_init_4 < 4; ++oc_block_c_init_4) {
      conv2d_NCHWc_global[(oc_block_c_init_4 + 16)] = 0;
    }
    for (int32_t oc_block_c_init_5 = 0; oc_block_c_init_5 < 4; ++oc_block_c_init_5) {
      conv2d_NCHWc_global[(oc_block_c_init_5 + 20)] = 0;
    }
    for (int32_t oc_block_c_init_6 = 0; oc_block_c_init_6 < 4; ++oc_block_c_init_6) {
      conv2d_NCHWc_global[(oc_block_c_init_6 + 24)] = 0;
    }
    for (int32_t oc_block_c_init_7 = 0; oc_block_c_init_7 < 4; ++oc_block_c_init_7) {
      conv2d_NCHWc_global[(oc_block_c_init_7 + 28)] = 0;
    }
    for (int32_t oc_block_c_init_8 = 0; oc_block_c_init_8 < 4; ++oc_block_c_init_8) {
      conv2d_NCHWc_global[(oc_block_c_init_8 + 32)] = 0;
    }
    for (int32_t oc_block_c_init_9 = 0; oc_block_c_init_9 < 4; ++oc_block_c_init_9) {
      conv2d_NCHWc_global[(oc_block_c_init_9 + 36)] = 0;
    }
    for (int32_t oc_block_c_init_10 = 0; oc_block_c_init_10 < 4; ++oc_block_c_init_10) {
      conv2d_NCHWc_global[(oc_block_c_init_10 + 40)] = 0;
    }
    for (int32_t oc_block_c_init_11 = 0; oc_block_c_init_11 < 4; ++oc_block_c_init_11) {
      conv2d_NCHWc_global[(oc_block_c_init_11 + 44)] = 0;
    }
    for (int32_t oc_block_c_init_12 = 0; oc_block_c_init_12 < 4; ++oc_block_c_init_12) {
      conv2d_NCHWc_global[(oc_block_c_init_12 + 48)] = 0;
    }
    for (int32_t oc_block_c_init_13 = 0; oc_block_c_init_13 < 4; ++oc_block_c_init_13) {
      conv2d_NCHWc_global[(oc_block_c_init_13 + 52)] = 0;
    }
    for (int32_t oc_block_c_init_14 = 0; oc_block_c_init_14 < 4; ++oc_block_c_init_14) {
      conv2d_NCHWc_global[(oc_block_c_init_14 + 56)] = 0;
    }
    for (int32_t oc_block_c_init_15 = 0; oc_block_c_init_15 < 4; ++oc_block_c_init_15) {
      conv2d_NCHWc_global[(oc_block_c_init_15 + 60)] = 0;
    }
    for (int32_t ic_outer = 0; ic_outer < 2; ++ic_outer) {
      for (int32_t kh = 0; kh < 3; ++kh) {
        for (int32_t kw = 0; kw < 3; ++kw) {
          for (int32_t ic_inner = 0; ic_inner < 4; ++ic_inner) {
            for (int32_t oc_block_c = 0; oc_block_c < 4; ++oc_block_c) {
              conv2d_NCHWc_global[oc_block_c] = (conv2d_NCHWc_global[oc_block_c] + (((int32_t)((uint8_t*)data_pad)[(((((ic_outer * 1296) + (kh * 72)) + ((ax0_ax1_fused_ax2_fused & 15) * 72)) + (kw * 4)) + ic_inner)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 4) * 288) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c)])));
            }
            for (int32_t oc_block_c_1 = 0; oc_block_c_1 < 4; ++oc_block_c_1) {
              int32_t cse_var_3 = (oc_block_c_1 + 4);
              conv2d_NCHWc_global[cse_var_3] = (conv2d_NCHWc_global[cse_var_3] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 1296) + (kh * 72)) + ((ax0_ax1_fused_ax2_fused & 15) * 72)) + (kw * 4)) + ic_inner) + 4)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 4) * 288) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_1)])));
            }
            for (int32_t oc_block_c_2 = 0; oc_block_c_2 < 4; ++oc_block_c_2) {
              int32_t cse_var_4 = (oc_block_c_2 + 8);
              conv2d_NCHWc_global[cse_var_4] = (conv2d_NCHWc_global[cse_var_4] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 1296) + (kh * 72)) + ((ax0_ax1_fused_ax2_fused & 15) * 72)) + (kw * 4)) + ic_inner) + 8)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 4) * 288) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_2)])));
            }
            for (int32_t oc_block_c_3 = 0; oc_block_c_3 < 4; ++oc_block_c_3) {
              int32_t cse_var_5 = (oc_block_c_3 + 12);
              conv2d_NCHWc_global[cse_var_5] = (conv2d_NCHWc_global[cse_var_5] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 1296) + (kh * 72)) + ((ax0_ax1_fused_ax2_fused & 15) * 72)) + (kw * 4)) + ic_inner) + 12)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 4) * 288) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_3)])));
            }
            for (int32_t oc_block_c_4 = 0; oc_block_c_4 < 4; ++oc_block_c_4) {
              int32_t cse_var_6 = (oc_block_c_4 + 16);
              conv2d_NCHWc_global[cse_var_6] = (conv2d_NCHWc_global[cse_var_6] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 1296) + (kh * 72)) + ((ax0_ax1_fused_ax2_fused & 15) * 72)) + (kw * 4)) + ic_inner) + 16)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 4) * 288) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_4)])));
            }
            for (int32_t oc_block_c_5 = 0; oc_block_c_5 < 4; ++oc_block_c_5) {
              int32_t cse_var_7 = (oc_block_c_5 + 20);
              conv2d_NCHWc_global[cse_var_7] = (conv2d_NCHWc_global[cse_var_7] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 1296) + (kh * 72)) + ((ax0_ax1_fused_ax2_fused & 15) * 72)) + (kw * 4)) + ic_inner) + 20)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 4) * 288) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_5)])));
            }
            for (int32_t oc_block_c_6 = 0; oc_block_c_6 < 4; ++oc_block_c_6) {
              int32_t cse_var_8 = (oc_block_c_6 + 24);
              conv2d_NCHWc_global[cse_var_8] = (conv2d_NCHWc_global[cse_var_8] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 1296) + (kh * 72)) + ((ax0_ax1_fused_ax2_fused & 15) * 72)) + (kw * 4)) + ic_inner) + 24)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 4) * 288) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_6)])));
            }
            for (int32_t oc_block_c_7 = 0; oc_block_c_7 < 4; ++oc_block_c_7) {
              int32_t cse_var_9 = (oc_block_c_7 + 28);
              conv2d_NCHWc_global[cse_var_9] = (conv2d_NCHWc_global[cse_var_9] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 1296) + (kh * 72)) + ((ax0_ax1_fused_ax2_fused & 15) * 72)) + (kw * 4)) + ic_inner) + 28)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 4) * 288) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_7)])));
            }
            for (int32_t oc_block_c_8 = 0; oc_block_c_8 < 4; ++oc_block_c_8) {
              int32_t cse_var_10 = (oc_block_c_8 + 32);
              conv2d_NCHWc_global[cse_var_10] = (conv2d_NCHWc_global[cse_var_10] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 1296) + (kh * 72)) + ((ax0_ax1_fused_ax2_fused & 15) * 72)) + (kw * 4)) + ic_inner) + 32)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 4) * 288) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_8)])));
            }
            for (int32_t oc_block_c_9 = 0; oc_block_c_9 < 4; ++oc_block_c_9) {
              int32_t cse_var_11 = (oc_block_c_9 + 36);
              conv2d_NCHWc_global[cse_var_11] = (conv2d_NCHWc_global[cse_var_11] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 1296) + (kh * 72)) + ((ax0_ax1_fused_ax2_fused & 15) * 72)) + (kw * 4)) + ic_inner) + 36)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 4) * 288) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_9)])));
            }
            for (int32_t oc_block_c_10 = 0; oc_block_c_10 < 4; ++oc_block_c_10) {
              int32_t cse_var_12 = (oc_block_c_10 + 40);
              conv2d_NCHWc_global[cse_var_12] = (conv2d_NCHWc_global[cse_var_12] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 1296) + (kh * 72)) + ((ax0_ax1_fused_ax2_fused & 15) * 72)) + (kw * 4)) + ic_inner) + 40)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 4) * 288) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_10)])));
            }
            for (int32_t oc_block_c_11 = 0; oc_block_c_11 < 4; ++oc_block_c_11) {
              int32_t cse_var_13 = (oc_block_c_11 + 44);
              conv2d_NCHWc_global[cse_var_13] = (conv2d_NCHWc_global[cse_var_13] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 1296) + (kh * 72)) + ((ax0_ax1_fused_ax2_fused & 15) * 72)) + (kw * 4)) + ic_inner) + 44)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 4) * 288) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_11)])));
            }
            for (int32_t oc_block_c_12 = 0; oc_block_c_12 < 4; ++oc_block_c_12) {
              int32_t cse_var_14 = (oc_block_c_12 + 48);
              conv2d_NCHWc_global[cse_var_14] = (conv2d_NCHWc_global[cse_var_14] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 1296) + (kh * 72)) + ((ax0_ax1_fused_ax2_fused & 15) * 72)) + (kw * 4)) + ic_inner) + 48)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 4) * 288) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_12)])));
            }
            for (int32_t oc_block_c_13 = 0; oc_block_c_13 < 4; ++oc_block_c_13) {
              int32_t cse_var_15 = (oc_block_c_13 + 52);
              conv2d_NCHWc_global[cse_var_15] = (conv2d_NCHWc_global[cse_var_15] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 1296) + (kh * 72)) + ((ax0_ax1_fused_ax2_fused & 15) * 72)) + (kw * 4)) + ic_inner) + 52)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 4) * 288) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_13)])));
            }
            for (int32_t oc_block_c_14 = 0; oc_block_c_14 < 4; ++oc_block_c_14) {
              int32_t cse_var_16 = (oc_block_c_14 + 56);
              conv2d_NCHWc_global[cse_var_16] = (conv2d_NCHWc_global[cse_var_16] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 1296) + (kh * 72)) + ((ax0_ax1_fused_ax2_fused & 15) * 72)) + (kw * 4)) + ic_inner) + 56)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 4) * 288) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_14)])));
            }
            for (int32_t oc_block_c_15 = 0; oc_block_c_15 < 4; ++oc_block_c_15) {
              int32_t cse_var_17 = (oc_block_c_15 + 60);
              conv2d_NCHWc_global[cse_var_17] = (conv2d_NCHWc_global[cse_var_17] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 1296) + (kh * 72)) + ((ax0_ax1_fused_ax2_fused & 15) * 72)) + (kw * 4)) + ic_inner) + 60)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 4) * 288) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_15)])));
            }
          }
        }
      }
    }
    for (int32_t ax3_inner = 0; ax3_inner < 16; ++ax3_inner) {
      for (int32_t ax4 = 0; ax4 < 4; ++ax4) {
        int32_t cse_var_19 = (ax3_inner * 4);
        int32_t cse_var_18 = (((ax0_ax1_fused_ax2_fused >> 4) * 4) + ax4);
        int32_t v_ = ((conv2d_NCHWc_global[(cse_var_19 + ax4)] * ((int32_t*)p2_1)[cse_var_18]) + ((int32_t*)p3_1)[cse_var_18]) >> 16;
        int32_t v__1 = (v_) < (255) ? (v_) : (255);
        ((uint8_t*)T_cast_1)[(((ax0_ax1_fused_ax2_fused * 64) + cse_var_19) + ax4)] = ((uint8_t)((v__1) > (0) ? (v__1) : (0)));
      }
    }
  }
  if (TVMBackendFreeWorkspace(1, dev_id, data_pad) != 0) {
    return -1;
  }
  return 0;
}

#ifdef __cplusplus
extern "C"
#endif
TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle) {
  int32_t p0_code = arg_type_ids[0];
  int32_t p1_code = arg_type_ids[1];
  int32_t p2_code = arg_type_ids[2];
  int32_t p3_code = arg_type_ids[3];
  int32_t T_cast_code = arg_type_ids[4];
  void* p0 = (((TVMValue*)args)[0].v_handle);
  void* p1 = (((TVMValue*)args)[1].v_handle);
  void* p2 = (((TVMValue*)args)[2].v_handle);
  void* p3 = (((TVMValue*)args)[3].v_handle);
  void* T_cast = (((TVMValue*)args)[4].v_handle);
  void* p0_1 = (((DLTensor*)p0)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2_p0_shape = (((DLTensor*)p0)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2_p0_strides = (((DLTensor*)p0)[0].strides);
  int32_t dev_id = (((DLTensor*)p0)[0].device.device_id);
  void* p1_1 = (((DLTensor*)p1)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2_p1_shape = (((DLTensor*)p1)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2_p1_strides = (((DLTensor*)p1)[0].strides);
  void* p2_1 = (((DLTensor*)p2)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2_p2_shape = (((DLTensor*)p2)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2_p2_strides = (((DLTensor*)p2)[0].strides);
  void* p3_1 = (((DLTensor*)p3)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2_p3_shape = (((DLTensor*)p3)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2_p3_strides = (((DLTensor*)p3)[0].strides);
  void* T_cast_1 = (((DLTensor*)T_cast)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2_T_cast_shape = (((DLTensor*)T_cast)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2_T_cast_strides = (((DLTensor*)T_cast)[0].strides);
  if (!(tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2_p0_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2_p1_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2_p2_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2_p3_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2_T_cast_strides == NULL)) {
  }
  void* data_pad = TVMBackendAllocWorkspace(1, dev_id, (uint64_t)1600, 1, 8);
  if (data_pad == NULL) {
    return -1;
  }
  for (int32_t i0_i1_fused_i2_fused = 0; i0_i1_fused_i2_fused < 40; ++i0_i1_fused_i2_fused) {
    for (int32_t i3 = 0; i3 < 10; ++i3) {
      for (int32_t i4 = 0; i4 < 4; ++i4) {
        int32_t cse_var_2 = (i0_i1_fused_i2_fused % 10);
        int32_t cse_var_1 = (i3 * 4);
        ((uint8_t*)data_pad)[(((i0_i1_fused_i2_fused * 40) + cse_var_1) + i4)] = (((((1 <= cse_var_2) && (cse_var_2 < 9)) && (1 <= i3)) && (i3 < 9)) ? ((uint8_t*)p0_1)[((((((i0_i1_fused_i2_fused / 10) * 256) + (cse_var_2 * 32)) + cse_var_1) + i4) - 36)] : (uint8_t)0);
      }
    }
  }
  for (int32_t ax0_ax1_fused_ax2_fused = 0; ax0_ax1_fused_ax2_fused < 32; ++ax0_ax1_fused_ax2_fused) {
    int32_t conv2d_NCHWc_global[32];
    for (int32_t oc_block_c_init = 0; oc_block_c_init < 4; ++oc_block_c_init) {
      conv2d_NCHWc_global[oc_block_c_init] = 0;
    }
    for (int32_t oc_block_c_init_1 = 0; oc_block_c_init_1 < 4; ++oc_block_c_init_1) {
      conv2d_NCHWc_global[(oc_block_c_init_1 + 4)] = 0;
    }
    for (int32_t oc_block_c_init_2 = 0; oc_block_c_init_2 < 4; ++oc_block_c_init_2) {
      conv2d_NCHWc_global[(oc_block_c_init_2 + 8)] = 0;
    }
    for (int32_t oc_block_c_init_3 = 0; oc_block_c_init_3 < 4; ++oc_block_c_init_3) {
      conv2d_NCHWc_global[(oc_block_c_init_3 + 12)] = 0;
    }
    for (int32_t oc_block_c_init_4 = 0; oc_block_c_init_4 < 4; ++oc_block_c_init_4) {
      conv2d_NCHWc_global[(oc_block_c_init_4 + 16)] = 0;
    }
    for (int32_t oc_block_c_init_5 = 0; oc_block_c_init_5 < 4; ++oc_block_c_init_5) {
      conv2d_NCHWc_global[(oc_block_c_init_5 + 20)] = 0;
    }
    for (int32_t oc_block_c_init_6 = 0; oc_block_c_init_6 < 4; ++oc_block_c_init_6) {
      conv2d_NCHWc_global[(oc_block_c_init_6 + 24)] = 0;
    }
    for (int32_t oc_block_c_init_7 = 0; oc_block_c_init_7 < 4; ++oc_block_c_init_7) {
      conv2d_NCHWc_global[(oc_block_c_init_7 + 28)] = 0;
    }
    for (int32_t ic_outer = 0; ic_outer < 4; ++ic_outer) {
      for (int32_t kh = 0; kh < 3; ++kh) {
        for (int32_t kw = 0; kw < 3; ++kw) {
          for (int32_t ic_inner = 0; ic_inner < 4; ++ic_inner) {
            for (int32_t oc_block_c = 0; oc_block_c < 4; ++oc_block_c) {
              conv2d_NCHWc_global[oc_block_c] = (conv2d_NCHWc_global[oc_block_c] + (((int32_t)((uint8_t*)data_pad)[(((((ic_outer * 400) + (kh * 40)) + ((ax0_ax1_fused_ax2_fused & 7) * 40)) + (kw * 4)) + ic_inner)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 3) * 576) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c)])));
            }
            for (int32_t oc_block_c_1 = 0; oc_block_c_1 < 4; ++oc_block_c_1) {
              int32_t cse_var_3 = (oc_block_c_1 + 4);
              conv2d_NCHWc_global[cse_var_3] = (conv2d_NCHWc_global[cse_var_3] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 400) + (kh * 40)) + ((ax0_ax1_fused_ax2_fused & 7) * 40)) + (kw * 4)) + ic_inner) + 4)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 3) * 576) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_1)])));
            }
            for (int32_t oc_block_c_2 = 0; oc_block_c_2 < 4; ++oc_block_c_2) {
              int32_t cse_var_4 = (oc_block_c_2 + 8);
              conv2d_NCHWc_global[cse_var_4] = (conv2d_NCHWc_global[cse_var_4] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 400) + (kh * 40)) + ((ax0_ax1_fused_ax2_fused & 7) * 40)) + (kw * 4)) + ic_inner) + 8)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 3) * 576) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_2)])));
            }
            for (int32_t oc_block_c_3 = 0; oc_block_c_3 < 4; ++oc_block_c_3) {
              int32_t cse_var_5 = (oc_block_c_3 + 12);
              conv2d_NCHWc_global[cse_var_5] = (conv2d_NCHWc_global[cse_var_5] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 400) + (kh * 40)) + ((ax0_ax1_fused_ax2_fused & 7) * 40)) + (kw * 4)) + ic_inner) + 12)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 3) * 576) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_3)])));
            }
            for (int32_t oc_block_c_4 = 0; oc_block_c_4 < 4; ++oc_block_c_4) {
              int32_t cse_var_6 = (oc_block_c_4 + 16);
              conv2d_NCHWc_global[cse_var_6] = (conv2d_NCHWc_global[cse_var_6] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 400) + (kh * 40)) + ((ax0_ax1_fused_ax2_fused & 7) * 40)) + (kw * 4)) + ic_inner) + 16)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 3) * 576) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_4)])));
            }
            for (int32_t oc_block_c_5 = 0; oc_block_c_5 < 4; ++oc_block_c_5) {
              int32_t cse_var_7 = (oc_block_c_5 + 20);
              conv2d_NCHWc_global[cse_var_7] = (conv2d_NCHWc_global[cse_var_7] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 400) + (kh * 40)) + ((ax0_ax1_fused_ax2_fused & 7) * 40)) + (kw * 4)) + ic_inner) + 20)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 3) * 576) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_5)])));
            }
            for (int32_t oc_block_c_6 = 0; oc_block_c_6 < 4; ++oc_block_c_6) {
              int32_t cse_var_8 = (oc_block_c_6 + 24);
              conv2d_NCHWc_global[cse_var_8] = (conv2d_NCHWc_global[cse_var_8] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 400) + (kh * 40)) + ((ax0_ax1_fused_ax2_fused & 7) * 40)) + (kw * 4)) + ic_inner) + 24)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 3) * 576) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_6)])));
            }
            for (int32_t oc_block_c_7 = 0; oc_block_c_7 < 4; ++oc_block_c_7) {
              int32_t cse_var_9 = (oc_block_c_7 + 28);
              conv2d_NCHWc_global[cse_var_9] = (conv2d_NCHWc_global[cse_var_9] + (((int32_t)((uint8_t*)data_pad)[((((((ic_outer * 400) + (kh * 40)) + ((ax0_ax1_fused_ax2_fused & 7) * 40)) + (kw * 4)) + ic_inner) + 28)]) * ((int32_t)((int8_t*)p1_1)[(((((((ax0_ax1_fused_ax2_fused >> 3) * 576) + (ic_outer * 144)) + (kh * 48)) + (kw * 16)) + (ic_inner * 4)) + oc_block_c_7)])));
            }
          }
        }
      }
    }
    for (int32_t ax3_inner = 0; ax3_inner < 8; ++ax3_inner) {
      for (int32_t ax4 = 0; ax4 < 4; ++ax4) {
        int32_t cse_var_11 = (ax3_inner * 4);
        int32_t cse_var_10 = (((ax0_ax1_fused_ax2_fused >> 3) * 4) + ax4);
        int32_t v_ = ((conv2d_NCHWc_global[(cse_var_11 + ax4)] * ((int32_t*)p2_1)[cse_var_10]) + ((int32_t*)p3_1)[cse_var_10]) >> 16;
        int32_t v__1 = (v_) < (255) ? (v_) : (255);
        ((uint8_t*)T_cast_1)[(((ax0_ax1_fused_ax2_fused * 32) + cse_var_11) + ax4)] = ((uint8_t)((v__1) > (0) ? (v__1) : (0)));
      }
    }
  }
  if (TVMBackendFreeWorkspace(1, dev_id, data_pad) != 0) {
    return -1;
  }
  return 0;
}

#ifdef __cplusplus
extern "C"
#endif
TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle) {
  int32_t p0_code = arg_type_ids[0];
  int32_t p1_code = arg_type_ids[1];
  int32_t p2_code = arg_type_ids[2];
  int32_t T_add_code = arg_type_ids[3];
  void* p0 = (((TVMValue*)args)[0].v_handle);
  void* p1 = (((TVMValue*)args)[1].v_handle);
  void* p2 = (((TVMValue*)args)[2].v_handle);
  void* T_add = (((TVMValue*)args)[3].v_handle);
  void* p0_1 = (((DLTensor*)p0)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add_p0_shape = (((DLTensor*)p0)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add_p0_strides = (((DLTensor*)p0)[0].strides);
  int32_t dev_id = (((DLTensor*)p0)[0].device.device_id);
  void* p1_1 = (((DLTensor*)p1)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add_p1_shape = (((DLTensor*)p1)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add_p1_strides = (((DLTensor*)p1)[0].strides);
  void* p2_1 = (((DLTensor*)p2)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add_p2_shape = (((DLTensor*)p2)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add_p2_strides = (((DLTensor*)p2)[0].strides);
  void* T_add_1 = (((DLTensor*)T_add)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add_T_add_shape = (((DLTensor*)T_add)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add_T_add_strides = (((DLTensor*)T_add)[0].strides);
  if (!(tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add_p0_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add_p1_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add_p2_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add_T_add_strides == NULL)) {
  }
  for (int32_t ax1_outer_ax0_outer_fused = 0; ax1_outer_ax0_outer_fused < 2; ++ax1_outer_ax0_outer_fused) {
    int32_t compute_global[5];
    for (int32_t x_c_init = 0; x_c_init < 5; ++x_c_init) {
      compute_global[x_c_init] = 0;
    }
    for (int32_t k_outer = 0; k_outer < 256; ++k_outer) {
      for (int32_t x_c = 0; x_c < 5; ++x_c) {
        compute_global[x_c] = (compute_global[x_c] + (((int32_t)((uint8_t*)p0_1)[k_outer]) * ((int32_t)((int8_t*)p1_1)[(((ax1_outer_ax0_outer_fused * 1280) + (k_outer * 5)) + x_c)])));
      }
    }
    for (int32_t ax1_inner_inner = 0; ax1_inner_inner < 5; ++ax1_inner_inner) {
      int32_t cse_var_1 = ((ax1_outer_ax0_outer_fused * 5) + ax1_inner_inner);
      ((int32_t*)T_add_1)[cse_var_1] = (compute_global[ax1_inner_inner] + ((int32_t*)p2_1)[cse_var_1]);
    }
  }
  return 0;
}

#ifdef __cplusplus
extern "C"
#endif
TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_max_pool2d(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle) {
  int32_t p0_code = arg_type_ids[0];
  int32_t pool_max_code = arg_type_ids[1];
  void* p0 = (((TVMValue*)args)[0].v_handle);
  void* pool_max = (((TVMValue*)args)[1].v_handle);
  void* p0_1 = (((DLTensor*)p0)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_max_pool2d_p0_shape = (((DLTensor*)p0)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_max_pool2d_p0_strides = (((DLTensor*)p0)[0].strides);
  int32_t dev_id = (((DLTensor*)p0)[0].device.device_id);
  void* pool_max_1 = (((DLTensor*)pool_max)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_max_pool2d_pool_max_shape = (((DLTensor*)pool_max)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_max_pool2d_pool_max_strides = (((DLTensor*)pool_max)[0].strides);
  if (!(tvmgen_tiny_cnn_fused_nn_max_pool2d_p0_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_nn_max_pool2d_pool_max_strides == NULL)) {
  }
  for (int32_t ax0_ax1_fused_ax2_fused = 0; ax0_ax1_fused_ax2_fused < 32; ++ax0_ax1_fused_ax2_fused) {
    for (int32_t ax3 = 0; ax3 < 8; ++ax3) {
      for (int32_t ax4_init = 0; ax4_init < 4; ++ax4_init) {
        ((uint8_t*)pool_max_1)[(((ax0_ax1_fused_ax2_fused * 32) + (ax3 * 4)) + ax4_init)] = (uint8_t)0;
      }
      for (int32_t rv0_rv1_fused = 0; rv0_rv1_fused < 4; ++rv0_rv1_fused) {
        for (int32_t ax4 = 0; ax4 < 4; ++ax4) {
          int32_t cse_var_1 = (((ax0_ax1_fused_ax2_fused * 32) + (ax3 * 4)) + ax4);
          uint8_t v_ = ((uint8_t*)pool_max_1)[cse_var_1];
          uint8_t v__1 = ((uint8_t*)p0_1)[(((((ax0_ax1_fused_ax2_fused * 128) + ((rv0_rv1_fused >> 1) * 64)) + (ax3 * 8)) + ((rv0_rv1_fused & 1) * 4)) + ax4)];
          ((uint8_t*)pool_max_1)[cse_var_1] = ((v_) > (v__1) ? (v_) : (v__1));
        }
      }
    }
  }
  return 0;
}

#ifdef __cplusplus
extern "C"
#endif
TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_max_pool2d_1(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle) {
  int32_t p0_code = arg_type_ids[0];
  int32_t pool_max_code = arg_type_ids[1];
  void* p0 = (((TVMValue*)args)[0].v_handle);
  void* pool_max = (((TVMValue*)args)[1].v_handle);
  void* p0_1 = (((DLTensor*)p0)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_max_pool2d_1_p0_shape = (((DLTensor*)p0)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_max_pool2d_1_p0_strides = (((DLTensor*)p0)[0].strides);
  int32_t dev_id = (((DLTensor*)p0)[0].device.device_id);
  void* pool_max_1 = (((DLTensor*)pool_max)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_max_pool2d_1_pool_max_shape = (((DLTensor*)pool_max)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_max_pool2d_1_pool_max_strides = (((DLTensor*)pool_max)[0].strides);
  if (!(tvmgen_tiny_cnn_fused_nn_max_pool2d_1_p0_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_nn_max_pool2d_1_pool_max_strides == NULL)) {
  }
  for (int32_t ax0_ax1_fused_ax2_fused = 0; ax0_ax1_fused_ax2_fused < 16; ++ax0_ax1_fused_ax2_fused) {
    for (int32_t ax3 = 0; ax3 < 4; ++ax3) {
      for (int32_t ax4_init = 0; ax4_init < 4; ++ax4_init) {
        ((uint8_t*)pool_max_1)[(((ax0_ax1_fused_ax2_fused * 16) + (ax3 * 4)) + ax4_init)] = (uint8_t)0;
      }
      for (int32_t rv0_rv1_fused = 0; rv0_rv1_fused < 4; ++rv0_rv1_fused) {
        for (int32_t ax4 = 0; ax4 < 4; ++ax4) {
          int32_t cse_var_1 = (((ax0_ax1_fused_ax2_fused * 16) + (ax3 * 4)) + ax4);
          uint8_t v_ = ((uint8_t*)pool_max_1)[cse_var_1];
          uint8_t v__1 = ((uint8_t*)p0_1)[(((((ax0_ax1_fused_ax2_fused * 64) + ((rv0_rv1_fused >> 1) * 32)) + (ax3 * 8)) + ((rv0_rv1_fused & 1) * 4)) + ax4)];
          ((uint8_t*)pool_max_1)[cse_var_1] = ((v_) > (v__1) ? (v_) : (v__1));
        }
      }
    }
  }
  return 0;
}

