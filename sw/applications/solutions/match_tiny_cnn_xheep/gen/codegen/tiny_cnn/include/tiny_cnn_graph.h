#ifndef __MATCH_tiny_cnn_RUN_GRAPH_H__
#define __MATCH_tiny_cnn_RUN_GRAPH_H__

#define nan 0.0

#include <match/types.h>

#define __MATCH_MEM_SIZE__ 8736

// Run a single node or all the graph
#define __tiny_cnn_GRAPH_RUN_ALL_NODES__ 1
#define __tiny_cnn_GRAPH_RUN_ONLY_NODE_ID__ -1

    #include <xheep_match.h>
#include <tvm/runtime/c_runtime_api.h>
#include <tiny_cnn_params_data.h>

// static memory allocation if no alloc/free functions are provided
extern __MATCH_tiny_cnn_PARAM_ON_CHIP__ uint8_t match_static_malloc_mem[__MATCH_MEM_SIZE__];

/* 
 * TVM node function signature
 * void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle
 */

/* 
 * MATCH node function signature
 * type* inp_A, ..., type* inp_Z, type* out_A, ..., type* out_N
 */

#define __tiny_cnn_GRAPH_input_FROM_EXTERNAL_MEM__ 0
#define __tiny_cnn_GRAPH_tiny_cnn_out_0_FROM_EXTERNAL_MEM__ 0

#define __tiny_cnn_GRAPH_INPUTS_OUTPUTS_EXT_MEM__ 0

// Profiling Flags
#define __tiny_cnn_GRAPH_PROFILE__ 1
#define __tiny_cnn_FALLBACK_GRAPH_PROFILE__ 1

// Debugging flags
#define __tiny_cnn_GRAPH_DEBUG__ 0
#define __tiny_cnn_FALLBACK_GRAPH_DEBUG__ 0
//gap measuriments flags
//#define USE_GPIO
#if __tiny_cnn_GRAPH_DEBUG__
            #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
        #define __tiny_cnn_GRAPH_tiny_cnn_node_1_CHECKSUM__ 17818
        #define __tiny_cnn_GRAPH_tiny_cnn_node_1_BYTES__ 256
            #endif
            #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
        #define __tiny_cnn_GRAPH_tiny_cnn_node_5_CHECKSUM__ 90017
        #define __tiny_cnn_GRAPH_tiny_cnn_node_5_BYTES__ 2048
            #endif
            #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
        #define __tiny_cnn_GRAPH_tiny_cnn_node_9_CHECKSUM__ 153925
        #define __tiny_cnn_GRAPH_tiny_cnn_node_9_BYTES__ 4096
            #endif
            #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
        #define __tiny_cnn_GRAPH_tiny_cnn_node_10_CHECKSUM__ 58096
        #define __tiny_cnn_GRAPH_tiny_cnn_node_10_BYTES__ 1024
            #endif
            #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
        #define __tiny_cnn_GRAPH_tiny_cnn_node_14_CHECKSUM__ 36588
        #define __tiny_cnn_GRAPH_tiny_cnn_node_14_BYTES__ 1024
            #endif
            #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
        #define __tiny_cnn_GRAPH_tiny_cnn_node_15_CHECKSUM__ 14324
        #define __tiny_cnn_GRAPH_tiny_cnn_node_15_BYTES__ 256
            #endif
            #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
        #define __tiny_cnn_GRAPH_tiny_cnn_node_16_CHECKSUM__ 14324
        #define __tiny_cnn_GRAPH_tiny_cnn_node_16_BYTES__ 256
            #endif
            #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
        #define __tiny_cnn_GRAPH_tiny_cnn_node_19_CHECKSUM__ 6299
        #define __tiny_cnn_GRAPH_tiny_cnn_node_19_BYTES__ 40
            #endif
#endif

// Define node functions
    #ifndef __MATCH_tiny_cnn_RUN_GRAPH_tvmgen_tiny_cnn_fused_layout_transform__
    // TVM Node function
        #ifdef __cplusplus
        extern "C"
        #endif
        TVM_DLL int32_t tvmgen_tiny_cnn_fused_layout_transform(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle);
    // MATCH Node function
    #endif
    #ifndef __MATCH_tiny_cnn_RUN_GRAPH_tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast__
    // TVM Node function
        #ifdef __cplusplus
        extern "C"
        #endif
        TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle);
    // MATCH Node function
    #endif
    #ifndef __MATCH_tiny_cnn_RUN_GRAPH_tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1__
    // TVM Node function
        #ifdef __cplusplus
        extern "C"
        #endif
        TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle);
    // MATCH Node function
    #endif
    #ifndef __MATCH_tiny_cnn_RUN_GRAPH_tvmgen_tiny_cnn_fused_nn_max_pool2d__
    // TVM Node function
        #ifdef __cplusplus
        extern "C"
        #endif
        TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_max_pool2d(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle);
    // MATCH Node function
    #endif
    #ifndef __MATCH_tiny_cnn_RUN_GRAPH_tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2__
    // TVM Node function
        #ifdef __cplusplus
        extern "C"
        #endif
        TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle);
    // MATCH Node function
    #endif
    #ifndef __MATCH_tiny_cnn_RUN_GRAPH_tvmgen_tiny_cnn_fused_nn_max_pool2d_1__
    // TVM Node function
        #ifdef __cplusplus
        extern "C"
        #endif
        TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_max_pool2d_1(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle);
    // MATCH Node function
    #endif
    #ifndef __MATCH_tiny_cnn_RUN_GRAPH_tvmgen_tiny_cnn_fused_layout_transform_nn_batch_flatten__
    // TVM Node function
        #ifdef __cplusplus
        extern "C"
        #endif
        TVM_DLL int32_t tvmgen_tiny_cnn_fused_layout_transform_nn_batch_flatten(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle);
    // MATCH Node function
    #endif
    #ifndef __MATCH_tiny_cnn_RUN_GRAPH_tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add__
    // TVM Node function
        #ifdef __cplusplus
        extern "C"
        #endif
        TVM_DLL int32_t tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add(void* args, int32_t* arg_type_ids, int32_t num_args, void* out_ret_value, int32_t* out_ret_tcode, void* resource_handle);
    // MATCH Node function
    #endif

void match_tiny_cnn_graph_load_files(void* match_mem, void* match_ext_mem);

#if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
void match_tiny_cnn_graph_profile_summary(void);
#endif

int match_tiny_cnn_run_graph(
    uint8_t* input_pt,
    int* tiny_cnn_out_0_pt
);

// Define async graph runtime function
int match_tiny_cnn_run_graph_async(
    uint8_t* input_pt,
    int* tiny_cnn_out_0_pt
);

// Model graph info
extern const int match_tiny_cnn_num_nodes;

// Keep track of the number of remaining parents to be executed for each node
extern int match_tiny_cnn_num_remaining_parents[8];

// Keep track of device busy status - TODO for multi-model support this should not-be per mode
extern int match_tiny_cnn_device_is_busy[1];

// Node execution complete callback - TODO for multi-model support this should not-be per model
void match_tiny_cnn_runtime_eoc_callback(int node_id);

// Graph execution finished flag
extern volatile int match_tiny_cnn_graph_execution_finished;


#endif