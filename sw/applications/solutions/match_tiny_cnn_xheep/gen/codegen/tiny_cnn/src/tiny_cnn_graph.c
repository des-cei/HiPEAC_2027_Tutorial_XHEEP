#include <tiny_cnn_graph.h>

// DLTensor declarations
DLTensor tvm_fallback_dltensor_0;
DLTensor tvm_fallback_dltensor_1;
DLTensor tvm_fallback_dltensor_2;
DLTensor tvm_fallback_dltensor_3;
DLTensor tvm_fallback_dltensor_4;
// params of nodes
TVMValue tvm_fallback_args_[5];
int* tvm_fallback_arg_type_ids_;
void* tvm_fallback_out_ret_value_;
int* tvm_fallback_out_ret_tcode_;
void* tvm_fallback_resource_handle_;

// Perf counters kernels
#if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
int constants_loading_cycles = 0;
int tiny_cnn_node_1_perf_cnt;
int tiny_cnn_node_5_perf_cnt;
int tiny_cnn_node_9_perf_cnt;
int tiny_cnn_node_10_perf_cnt;
int tiny_cnn_node_14_perf_cnt;
int tiny_cnn_node_15_perf_cnt;
int tiny_cnn_node_16_perf_cnt;
int tiny_cnn_node_19_perf_cnt;
#endif

// static memory allocation if no alloc/free functions are provided
__MATCH_tiny_cnn_PARAM_ON_CHIP__ uint8_t match_static_malloc_mem[__MATCH_MEM_SIZE__];























static inline void wait_async_off_chip_transfer(int transfer_id){
    (void)transfer_id;
    return;
}




#if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
void match_tiny_cnn_graph_profile_summary(void){
    printf("Node\tCycle\n\r");
    printf("[tvmgen_tiny_cnn_fused_layout_transform]\t%d\n\r", tiny_cnn_node_1_perf_cnt );
    printf("[tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast]\t%d\n\r", tiny_cnn_node_5_perf_cnt );
    printf("[tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1]\t%d\n\r", tiny_cnn_node_9_perf_cnt );
    printf("[tvmgen_tiny_cnn_fused_nn_max_pool2d]\t%d\n\r", tiny_cnn_node_10_perf_cnt );
    printf("[tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2]\t%d\n\r", tiny_cnn_node_14_perf_cnt );
    printf("[tvmgen_tiny_cnn_fused_nn_max_pool2d_1]\t%d\n\r", tiny_cnn_node_15_perf_cnt );
    printf("[tvmgen_tiny_cnn_fused_layout_transform_nn_batch_flatten]\t%d\n\r", tiny_cnn_node_16_perf_cnt );
    printf("[tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add]\t%d\n\r", tiny_cnn_node_19_perf_cnt );

    printf("\nProfiling Mem Transfers Performance\n\r");
    printf("[file_constants_off_chip_loading LOAD]\tBytes:\t0\tCycles:\t%d\n\r", constants_loading_cycles);
}
#endif

static int match_tiny_cnn_run_node_1(
    void* match_mem, void* match_ext_mem
    , uint8_t* input_pt
    , int* tiny_cnn_out_0_pt
) {
#if __tiny_cnn_GRAPH_RUN_ALL_NODES__ || __tiny_cnn_GRAPH_RUN_ONLY_NODE_ID__==1
#if __tiny_cnn_GRAPH_PROFILE__ || __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    uint32_t start, end;
#endif

    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] Running TVM node tiny_cnn_node_1: 'tvmgen_tiny_cnn_fused_layout_transform'\n\r");
        #endif
    #endif





    tvm_fallback_dltensor_0.data = input_pt;
    tvm_fallback_args_[0].v_handle = (void*)(&tvm_fallback_dltensor_0);
    tvm_fallback_dltensor_1.data = match_mem + 0;
    tvm_fallback_args_[1].v_handle = (void*)(&tvm_fallback_dltensor_1);
    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
        start = xheep_match_cycles();
    #endif
    if( tvmgen_tiny_cnn_fused_layout_transform(tvm_fallback_args_, tvm_fallback_arg_type_ids_, 2,
                        tvm_fallback_out_ret_value_, tvm_fallback_out_ret_tcode_, tvm_fallback_resource_handle_)) return -1;
    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    end = xheep_match_cycles();
    tiny_cnn_node_1_perf_cnt = (int)((end - start) );
    #endif

    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] TVM node tiny_cnn_node_1 done, output differs from checksum by %d\n\r", match_byte_checksum_check(match_mem + 0, __tiny_cnn_GRAPH_tiny_cnn_node_1_BYTES__, __tiny_cnn_GRAPH_tiny_cnn_node_1_CHECKSUM__));
        #endif
    #endif
#endif
    return 0;
}
static int match_tiny_cnn_run_node_5(
    void* match_mem, void* match_ext_mem
    , uint8_t* input_pt
    , int* tiny_cnn_out_0_pt
) {
#if __tiny_cnn_GRAPH_RUN_ALL_NODES__ || __tiny_cnn_GRAPH_RUN_ONLY_NODE_ID__==5
#if __tiny_cnn_GRAPH_PROFILE__ || __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    uint32_t start, end;
#endif

    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] Running TVM node tiny_cnn_node_5: 'tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast'\n\r");
        #endif
    #endif





    tvm_fallback_dltensor_0.data = match_mem + 0;
    tvm_fallback_args_[0].v_handle = (void*)(&tvm_fallback_dltensor_0);
    tvm_fallback_dltensor_1.data = p0_data_;
    tvm_fallback_args_[1].v_handle = (void*)(&tvm_fallback_dltensor_1);
    tvm_fallback_dltensor_2.data = p1_data_;
    tvm_fallback_args_[2].v_handle = (void*)(&tvm_fallback_dltensor_2);
    tvm_fallback_dltensor_3.data = p2_data_;
    tvm_fallback_args_[3].v_handle = (void*)(&tvm_fallback_dltensor_3);
    tvm_fallback_dltensor_4.data = match_mem + 6688;
    tvm_fallback_args_[4].v_handle = (void*)(&tvm_fallback_dltensor_4);
    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
        start = xheep_match_cycles();
    #endif
    if( tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast(tvm_fallback_args_, tvm_fallback_arg_type_ids_, 5,
                        tvm_fallback_out_ret_value_, tvm_fallback_out_ret_tcode_, tvm_fallback_resource_handle_)) return -1;
    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    end = xheep_match_cycles();
    tiny_cnn_node_5_perf_cnt = (int)((end - start) );
    #endif

    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] TVM node tiny_cnn_node_5 done, output differs from checksum by %d\n\r", match_byte_checksum_check(match_mem + 6688, __tiny_cnn_GRAPH_tiny_cnn_node_5_BYTES__, __tiny_cnn_GRAPH_tiny_cnn_node_5_CHECKSUM__));
        #endif
    #endif
#endif
    return 0;
}
static int match_tiny_cnn_run_node_9(
    void* match_mem, void* match_ext_mem
    , uint8_t* input_pt
    , int* tiny_cnn_out_0_pt
) {
#if __tiny_cnn_GRAPH_RUN_ALL_NODES__ || __tiny_cnn_GRAPH_RUN_ONLY_NODE_ID__==9
#if __tiny_cnn_GRAPH_PROFILE__ || __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    uint32_t start, end;
#endif

    // alloc buffer TVM_EXTRA_DYNAMIC_BUFFER_0_data_pad of size 2592 at offset 4096
    match_alloc_workspace(4096, 2592);
    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] Running TVM node tiny_cnn_node_9: 'tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1'\n\r");
        #endif
    #endif





    tvm_fallback_dltensor_0.data = match_mem + 6688;
    tvm_fallback_args_[0].v_handle = (void*)(&tvm_fallback_dltensor_0);
    tvm_fallback_dltensor_1.data = p3_data_;
    tvm_fallback_args_[1].v_handle = (void*)(&tvm_fallback_dltensor_1);
    tvm_fallback_dltensor_2.data = p4_data_;
    tvm_fallback_args_[2].v_handle = (void*)(&tvm_fallback_dltensor_2);
    tvm_fallback_dltensor_3.data = p5_data_;
    tvm_fallback_args_[3].v_handle = (void*)(&tvm_fallback_dltensor_3);
    tvm_fallback_dltensor_4.data = match_mem + 0;
    tvm_fallback_args_[4].v_handle = (void*)(&tvm_fallback_dltensor_4);
    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
        start = xheep_match_cycles();
    #endif
    if( tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_1(tvm_fallback_args_, tvm_fallback_arg_type_ids_, 5,
                        tvm_fallback_out_ret_value_, tvm_fallback_out_ret_tcode_, tvm_fallback_resource_handle_)) return -1;
    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    end = xheep_match_cycles();
    tiny_cnn_node_9_perf_cnt = (int)((end - start) );
    #endif

    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] TVM node tiny_cnn_node_9 done, output differs from checksum by %d\n\r", match_byte_checksum_check(match_mem + 0, __tiny_cnn_GRAPH_tiny_cnn_node_9_BYTES__, __tiny_cnn_GRAPH_tiny_cnn_node_9_CHECKSUM__));
        #endif
    #endif
    match_free_workspace();
#endif
    return 0;
}
static int match_tiny_cnn_run_node_10(
    void* match_mem, void* match_ext_mem
    , uint8_t* input_pt
    , int* tiny_cnn_out_0_pt
) {
#if __tiny_cnn_GRAPH_RUN_ALL_NODES__ || __tiny_cnn_GRAPH_RUN_ONLY_NODE_ID__==10
#if __tiny_cnn_GRAPH_PROFILE__ || __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    uint32_t start, end;
#endif

    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] Running TVM node tiny_cnn_node_10: 'tvmgen_tiny_cnn_fused_nn_max_pool2d'\n\r");
        #endif
    #endif





    tvm_fallback_dltensor_0.data = match_mem + 0;
    tvm_fallback_args_[0].v_handle = (void*)(&tvm_fallback_dltensor_0);
    tvm_fallback_dltensor_1.data = match_mem + 4096;
    tvm_fallback_args_[1].v_handle = (void*)(&tvm_fallback_dltensor_1);
    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
        start = xheep_match_cycles();
    #endif
    if( tvmgen_tiny_cnn_fused_nn_max_pool2d(tvm_fallback_args_, tvm_fallback_arg_type_ids_, 2,
                        tvm_fallback_out_ret_value_, tvm_fallback_out_ret_tcode_, tvm_fallback_resource_handle_)) return -1;
    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    end = xheep_match_cycles();
    tiny_cnn_node_10_perf_cnt = (int)((end - start) );
    #endif

    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] TVM node tiny_cnn_node_10 done, output differs from checksum by %d\n\r", match_byte_checksum_check(match_mem + 4096, __tiny_cnn_GRAPH_tiny_cnn_node_10_BYTES__, __tiny_cnn_GRAPH_tiny_cnn_node_10_CHECKSUM__));
        #endif
    #endif
#endif
    return 0;
}
static int match_tiny_cnn_run_node_14(
    void* match_mem, void* match_ext_mem
    , uint8_t* input_pt
    , int* tiny_cnn_out_0_pt
) {
#if __tiny_cnn_GRAPH_RUN_ALL_NODES__ || __tiny_cnn_GRAPH_RUN_ONLY_NODE_ID__==14
#if __tiny_cnn_GRAPH_PROFILE__ || __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    uint32_t start, end;
#endif

    // alloc buffer TVM_EXTRA_DYNAMIC_BUFFER_1_data_pad of size 1600 at offset 0
    match_alloc_workspace(0, 1600);
    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] Running TVM node tiny_cnn_node_14: 'tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2'\n\r");
        #endif
    #endif





    tvm_fallback_dltensor_0.data = match_mem + 4096;
    tvm_fallback_args_[0].v_handle = (void*)(&tvm_fallback_dltensor_0);
    tvm_fallback_dltensor_1.data = p6_data_;
    tvm_fallback_args_[1].v_handle = (void*)(&tvm_fallback_dltensor_1);
    tvm_fallback_dltensor_2.data = p7_data_;
    tvm_fallback_args_[2].v_handle = (void*)(&tvm_fallback_dltensor_2);
    tvm_fallback_dltensor_3.data = p8_data_;
    tvm_fallback_args_[3].v_handle = (void*)(&tvm_fallback_dltensor_3);
    tvm_fallback_dltensor_4.data = match_mem + 1600;
    tvm_fallback_args_[4].v_handle = (void*)(&tvm_fallback_dltensor_4);
    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
        start = xheep_match_cycles();
    #endif
    if( tvmgen_tiny_cnn_fused_nn_contrib_conv2d_NCHWc_multiply_add_right_shift_clip_cast_2(tvm_fallback_args_, tvm_fallback_arg_type_ids_, 5,
                        tvm_fallback_out_ret_value_, tvm_fallback_out_ret_tcode_, tvm_fallback_resource_handle_)) return -1;
    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    end = xheep_match_cycles();
    tiny_cnn_node_14_perf_cnt = (int)((end - start) );
    #endif

    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] TVM node tiny_cnn_node_14 done, output differs from checksum by %d\n\r", match_byte_checksum_check(match_mem + 1600, __tiny_cnn_GRAPH_tiny_cnn_node_14_BYTES__, __tiny_cnn_GRAPH_tiny_cnn_node_14_CHECKSUM__));
        #endif
    #endif
    match_free_workspace();
#endif
    return 0;
}
static int match_tiny_cnn_run_node_15(
    void* match_mem, void* match_ext_mem
    , uint8_t* input_pt
    , int* tiny_cnn_out_0_pt
) {
#if __tiny_cnn_GRAPH_RUN_ALL_NODES__ || __tiny_cnn_GRAPH_RUN_ONLY_NODE_ID__==15
#if __tiny_cnn_GRAPH_PROFILE__ || __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    uint32_t start, end;
#endif

    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] Running TVM node tiny_cnn_node_15: 'tvmgen_tiny_cnn_fused_nn_max_pool2d_1'\n\r");
        #endif
    #endif





    tvm_fallback_dltensor_0.data = match_mem + 1600;
    tvm_fallback_args_[0].v_handle = (void*)(&tvm_fallback_dltensor_0);
    tvm_fallback_dltensor_1.data = match_mem + 0;
    tvm_fallback_args_[1].v_handle = (void*)(&tvm_fallback_dltensor_1);
    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
        start = xheep_match_cycles();
    #endif
    if( tvmgen_tiny_cnn_fused_nn_max_pool2d_1(tvm_fallback_args_, tvm_fallback_arg_type_ids_, 2,
                        tvm_fallback_out_ret_value_, tvm_fallback_out_ret_tcode_, tvm_fallback_resource_handle_)) return -1;
    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    end = xheep_match_cycles();
    tiny_cnn_node_15_perf_cnt = (int)((end - start) );
    #endif

    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] TVM node tiny_cnn_node_15 done, output differs from checksum by %d\n\r", match_byte_checksum_check(match_mem + 0, __tiny_cnn_GRAPH_tiny_cnn_node_15_BYTES__, __tiny_cnn_GRAPH_tiny_cnn_node_15_CHECKSUM__));
        #endif
    #endif
#endif
    return 0;
}
static int match_tiny_cnn_run_node_16(
    void* match_mem, void* match_ext_mem
    , uint8_t* input_pt
    , int* tiny_cnn_out_0_pt
) {
#if __tiny_cnn_GRAPH_RUN_ALL_NODES__ || __tiny_cnn_GRAPH_RUN_ONLY_NODE_ID__==16
#if __tiny_cnn_GRAPH_PROFILE__ || __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    uint32_t start, end;
#endif

    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] Running TVM node tiny_cnn_node_16: 'tvmgen_tiny_cnn_fused_layout_transform_nn_batch_flatten'\n\r");
        #endif
    #endif





    tvm_fallback_dltensor_0.data = match_mem + 0;
    tvm_fallback_args_[0].v_handle = (void*)(&tvm_fallback_dltensor_0);
    tvm_fallback_dltensor_1.data = match_mem + 256;
    tvm_fallback_args_[1].v_handle = (void*)(&tvm_fallback_dltensor_1);
    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
        start = xheep_match_cycles();
    #endif
    if( tvmgen_tiny_cnn_fused_layout_transform_nn_batch_flatten(tvm_fallback_args_, tvm_fallback_arg_type_ids_, 2,
                        tvm_fallback_out_ret_value_, tvm_fallback_out_ret_tcode_, tvm_fallback_resource_handle_)) return -1;
    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    end = xheep_match_cycles();
    tiny_cnn_node_16_perf_cnt = (int)((end - start) );
    #endif

    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] TVM node tiny_cnn_node_16 done, output differs from checksum by %d\n\r", match_byte_checksum_check(match_mem + 256, __tiny_cnn_GRAPH_tiny_cnn_node_16_BYTES__, __tiny_cnn_GRAPH_tiny_cnn_node_16_CHECKSUM__));
        #endif
    #endif
#endif
    return 0;
}
static int match_tiny_cnn_run_node_19(
    void* match_mem, void* match_ext_mem
    , uint8_t* input_pt
    , int* tiny_cnn_out_0_pt
) {
#if __tiny_cnn_GRAPH_RUN_ALL_NODES__ || __tiny_cnn_GRAPH_RUN_ONLY_NODE_ID__==19
#if __tiny_cnn_GRAPH_PROFILE__ || __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    uint32_t start, end;
#endif

    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] Running TVM node tiny_cnn_node_19: 'tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add'\n\r");
        #endif
    #endif





    tvm_fallback_dltensor_0.data = match_mem + 256;
    tvm_fallback_args_[0].v_handle = (void*)(&tvm_fallback_dltensor_0);
    tvm_fallback_dltensor_1.data = p9_data_;
    tvm_fallback_args_[1].v_handle = (void*)(&tvm_fallback_dltensor_1);
    tvm_fallback_dltensor_2.data = p10_data_;
    tvm_fallback_args_[2].v_handle = (void*)(&tvm_fallback_dltensor_2);
    tvm_fallback_dltensor_3.data = tiny_cnn_out_0_pt;
    tvm_fallback_args_[3].v_handle = (void*)(&tvm_fallback_dltensor_3);
    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
        start = xheep_match_cycles();
    #endif
    if( tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add(tvm_fallback_args_, tvm_fallback_arg_type_ids_, 4,
                        tvm_fallback_out_ret_value_, tvm_fallback_out_ret_tcode_, tvm_fallback_resource_handle_)) return -1;
    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    end = xheep_match_cycles();
    tiny_cnn_node_19_perf_cnt = (int)((end - start) );
    #endif

    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] TVM node tiny_cnn_node_19 done, output differs from checksum by %d\n\r", match_byte_checksum_check(tiny_cnn_out_0_pt, __tiny_cnn_GRAPH_tiny_cnn_node_19_BYTES__, __tiny_cnn_GRAPH_tiny_cnn_node_19_CHECKSUM__));
        #endif
    #endif
#endif
    return 0;
}

int match_tiny_cnn_run_graph(
    uint8_t* input_pt,
    int* tiny_cnn_out_0_pt
){

#if __tiny_cnn_GRAPH_PROFILE__ || __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    uint32_t start,end;
#endif
    void* match_ext_mem = NULL;
    void* match_mem = match_static_malloc_mem;
    if (!match_mem) {
        printf("Error: match_mem allocation failed\n\r");
        return -1;
    }
    match_set_match_mem_pt(match_mem);

    #if __tiny_cnn_GRAPH_PROFILE__
    start = xheep_match_cycles();
    #endif
    #if __tiny_cnn_GRAPH_PROFILE__
    end = xheep_match_cycles();
    constants_loading_cycles = (int)((end - start) );;
    #endif
    if (match_tiny_cnn_run_node_1(match_mem, match_ext_mem
        , input_pt
        , tiny_cnn_out_0_pt
    )) return -1;
    if (match_tiny_cnn_run_node_5(match_mem, match_ext_mem
        , input_pt
        , tiny_cnn_out_0_pt
    )) return -1;
    if (match_tiny_cnn_run_node_9(match_mem, match_ext_mem
        , input_pt
        , tiny_cnn_out_0_pt
    )) return -1;
    if (match_tiny_cnn_run_node_10(match_mem, match_ext_mem
        , input_pt
        , tiny_cnn_out_0_pt
    )) return -1;
    if (match_tiny_cnn_run_node_14(match_mem, match_ext_mem
        , input_pt
        , tiny_cnn_out_0_pt
    )) return -1;
    if (match_tiny_cnn_run_node_15(match_mem, match_ext_mem
        , input_pt
        , tiny_cnn_out_0_pt
    )) return -1;
    if (match_tiny_cnn_run_node_16(match_mem, match_ext_mem
        , input_pt
        , tiny_cnn_out_0_pt
    )) return -1;
    if (match_tiny_cnn_run_node_19(match_mem, match_ext_mem
        , input_pt
        , tiny_cnn_out_0_pt
    )) return -1;


    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    match_tiny_cnn_graph_profile_summary();
    #endif


return 0;
}
