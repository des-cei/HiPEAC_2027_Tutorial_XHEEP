// tvm target: c -keys=riscv_cpu,cpu -device=riscv_cpu
#define TVM_EXPORTS
#include "tvm/runtime/c_runtime_api.h"
#include "tvm/runtime/c_backend_api.h"
#include <math.h>
#include <stdbool.h>
#ifdef __cplusplus
extern "C"
#endif
TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_batch_flatten(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle);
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
TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_batch_flatten(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle) {
  int32_t p0_code = arg_type_ids[0];
  int32_t tensor_code = arg_type_ids[1];
  void* p0 = (((TVMValue*)args)[0].v_handle);
  void* tensor = (((TVMValue*)args)[1].v_handle);
  void* p0_1 = (((DLTensor*)p0)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_batch_flatten_p0_shape = (((DLTensor*)p0)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_batch_flatten_p0_strides = (((DLTensor*)p0)[0].strides);
  int32_t dev_id = (((DLTensor*)p0)[0].device.device_id);
  void* tensor_1 = (((DLTensor*)tensor)[0].data);
  void* tvmgen_tiny_cnn_fused_nn_batch_flatten_tensor_shape = (((DLTensor*)tensor)[0].shape);
  void* tvmgen_tiny_cnn_fused_nn_batch_flatten_tensor_strides = (((DLTensor*)tensor)[0].strides);
  if (!(tvmgen_tiny_cnn_fused_nn_batch_flatten_p0_strides == NULL)) {
  }
  if (!(tvmgen_tiny_cnn_fused_nn_batch_flatten_tensor_strides == NULL)) {
  }
  for (int32_t ax1_outer = 0; ax1_outer < 16; ++ax1_outer) {
    for (int32_t ax1_inner = 0; ax1_inner < 16; ++ax1_inner) {
      int32_t cse_var_1 = ((ax1_outer * 16) + ax1_inner);
      ((uint8_t*)tensor_1)[cse_var_1] = ((uint8_t*)p0_1)[cse_var_1];
    }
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
  for (int32_t ax0_ax1_fused = 0; ax0_ax1_fused < 16; ++ax0_ax1_fused) {
    for (int32_t ax2 = 0; ax2 < 8; ++ax2) {
      for (int32_t ax3 = 0; ax3 < 8; ++ax3) {
        ((uint8_t*)pool_max_1)[(((ax0_ax1_fused * 64) + (ax2 * 8)) + ax3)] = (uint8_t)0;
        for (int32_t rv0 = 0; rv0 < 2; ++rv0) {
          for (int32_t rv1 = 0; rv1 < 2; ++rv1) {
            int32_t cse_var_1 = (((ax0_ax1_fused * 64) + (ax2 * 8)) + ax3);
            uint8_t v_ = ((uint8_t*)pool_max_1)[cse_var_1];
            uint8_t v__1 = ((uint8_t*)p0_1)[(((((ax0_ax1_fused * 256) + (ax2 * 32)) + (rv0 * 16)) + (ax3 * 2)) + rv1)];
            ((uint8_t*)pool_max_1)[cse_var_1] = ((v_) > (v__1) ? (v_) : (v__1));
          }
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
  for (int32_t ax0_ax1_fused = 0; ax0_ax1_fused < 16; ++ax0_ax1_fused) {
    for (int32_t ax2 = 0; ax2 < 4; ++ax2) {
      for (int32_t ax3 = 0; ax3 < 4; ++ax3) {
        ((uint8_t*)pool_max_1)[(((ax0_ax1_fused * 16) + (ax2 * 4)) + ax3)] = (uint8_t)0;
        for (int32_t rv0 = 0; rv0 < 2; ++rv0) {
          for (int32_t rv1 = 0; rv1 < 2; ++rv1) {
            int32_t cse_var_1 = (((ax0_ax1_fused * 16) + (ax2 * 4)) + ax3);
            uint8_t v_ = ((uint8_t*)pool_max_1)[cse_var_1];
            uint8_t v__1 = ((uint8_t*)p0_1)[(((((ax0_ax1_fused * 64) + (ax2 * 16)) + (rv0 * 8)) + (ax3 * 2)) + rv1)];
            ((uint8_t*)pool_max_1)[cse_var_1] = ((v_) > (v__1) ? (v_) : (v__1));
          }
        }
      }
    }
  }
  return 0;
}

