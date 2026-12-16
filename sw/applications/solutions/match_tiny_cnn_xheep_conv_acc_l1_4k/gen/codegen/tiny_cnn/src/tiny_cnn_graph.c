#include <tiny_cnn_graph.h>

// DLTensor declarations
DLTensor tvm_fallback_dltensor_0;
DLTensor tvm_fallback_dltensor_1;
DLTensor tvm_fallback_dltensor_2;
DLTensor tvm_fallback_dltensor_3;
// params of nodes
TVMValue tvm_fallback_args_[4];
int* tvm_fallback_arg_type_ids_;
void* tvm_fallback_out_ret_value_;
int* tvm_fallback_out_ret_tcode_;
void* tvm_fallback_resource_handle_;

// Perf counters kernels
#if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
int constants_loading_cycles = 0;
int tiny_cnn_node_1_perf_cnt;
int tiny_cnn_node_2_perf_cnt;
int tiny_cnn_node_3_perf_cnt;
int tiny_cnn_node_4_perf_cnt;
int tiny_cnn_node_5_perf_cnt;
int tiny_cnn_node_9_perf_cnt;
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
    printf("[tvmgen_tiny_cnn_match_main_0]\t%d\n\r", tiny_cnn_node_1_perf_cnt );
    printf("[tvmgen_tiny_cnn_match_main_1]\t%d\n\r", tiny_cnn_node_2_perf_cnt );
    printf("[tvmgen_tiny_cnn_fused_nn_max_pool2d]\t%d\n\r", tiny_cnn_node_3_perf_cnt );
    printf("[tvmgen_tiny_cnn_match_main_2]\t%d\n\r", tiny_cnn_node_4_perf_cnt );
    printf("[tvmgen_tiny_cnn_fused_nn_max_pool2d_1]\t%d\n\r", tiny_cnn_node_5_perf_cnt );
    printf("[tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add]\t%d\n\r", tiny_cnn_node_9_perf_cnt );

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
    printf("[tiny_cnn GRAPH] Running MATCH node tiny_cnn_node_1: 'tvmgen_tiny_cnn_match_main_0'\n\r");
    #endif





    main_0_conv2d_arg_1_data = main_0_conv2d_arg_1_data_;
    main_0_multiply_arg_1_data = main_0_multiply_arg_1_data_;
    main_0_add_arg_1_data = main_0_add_arg_1_data_;
    #if __tiny_cnn_GRAPH_PROFILE__
    start = xheep_match_cycles();
    #endif
    if( tvmgen_tiny_cnn_match_main_0(
            input_pt
            ,match_mem + 4096
        )
    ) return -1;
    #if __tiny_cnn_GRAPH_PROFILE__
    end = xheep_match_cycles();
    tiny_cnn_node_1_perf_cnt = (int)((end - start) );;
    #endif

    #if __tiny_cnn_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] MATCH node tiny_cnn_node_1 done, output differs from checksum by %d\n\r", match_byte_checksum_check(match_mem + 4096, __tiny_cnn_GRAPH_tiny_cnn_node_1_BYTES__, __tiny_cnn_GRAPH_tiny_cnn_node_1_CHECKSUM__));
    #endif
#endif
    return 0;
}
static int match_tiny_cnn_run_node_2(
    void* match_mem, void* match_ext_mem
    , uint8_t* input_pt
    , int* tiny_cnn_out_0_pt
) {
#if __tiny_cnn_GRAPH_RUN_ALL_NODES__ || __tiny_cnn_GRAPH_RUN_ONLY_NODE_ID__==2
#if __tiny_cnn_GRAPH_PROFILE__ || __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    uint32_t start, end;
#endif

    #if __tiny_cnn_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] Running MATCH node tiny_cnn_node_2: 'tvmgen_tiny_cnn_match_main_1'\n\r");
    #endif





    main_1_conv2d_arg_1_data = main_1_conv2d_arg_1_data_;
    main_1_multiply_arg_1_data = main_1_multiply_arg_1_data_;
    main_1_add_arg_1_data = main_1_add_arg_1_data_;
    #if __tiny_cnn_GRAPH_PROFILE__
    start = xheep_match_cycles();
    #endif
    if( tvmgen_tiny_cnn_match_main_1(
            match_mem + 4096
            ,match_mem + 0
        )
    ) return -1;
    #if __tiny_cnn_GRAPH_PROFILE__
    end = xheep_match_cycles();
    tiny_cnn_node_2_perf_cnt = (int)((end - start) );;
    #endif

    #if __tiny_cnn_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] MATCH node tiny_cnn_node_2 done, output differs from checksum by %d\n\r", match_byte_checksum_check(match_mem + 0, __tiny_cnn_GRAPH_tiny_cnn_node_2_BYTES__, __tiny_cnn_GRAPH_tiny_cnn_node_2_CHECKSUM__));
    #endif
#endif
    return 0;
}
static int match_tiny_cnn_run_node_3(
    void* match_mem, void* match_ext_mem
    , uint8_t* input_pt
    , int* tiny_cnn_out_0_pt
) {
#if __tiny_cnn_GRAPH_RUN_ALL_NODES__ || __tiny_cnn_GRAPH_RUN_ONLY_NODE_ID__==3
#if __tiny_cnn_GRAPH_PROFILE__ || __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    uint32_t start, end;
#endif

    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] Running TVM node tiny_cnn_node_3: 'tvmgen_tiny_cnn_fused_nn_max_pool2d'\n\r");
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
    tiny_cnn_node_3_perf_cnt = (int)((end - start) );
    #endif

    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] TVM node tiny_cnn_node_3 done, output differs from checksum by %d\n\r", match_byte_checksum_check(match_mem + 4096, __tiny_cnn_GRAPH_tiny_cnn_node_3_BYTES__, __tiny_cnn_GRAPH_tiny_cnn_node_3_CHECKSUM__));
        #endif
    #endif
#endif
    return 0;
}
static int match_tiny_cnn_run_node_4(
    void* match_mem, void* match_ext_mem
    , uint8_t* input_pt
    , int* tiny_cnn_out_0_pt
) {
#if __tiny_cnn_GRAPH_RUN_ALL_NODES__ || __tiny_cnn_GRAPH_RUN_ONLY_NODE_ID__==4
#if __tiny_cnn_GRAPH_PROFILE__ || __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    uint32_t start, end;
#endif

    #if __tiny_cnn_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] Running MATCH node tiny_cnn_node_4: 'tvmgen_tiny_cnn_match_main_2'\n\r");
    #endif





    main_2_conv2d_arg_1_data = main_2_conv2d_arg_1_data_;
    main_2_multiply_arg_1_data = main_2_multiply_arg_1_data_;
    main_2_add_arg_1_data = main_2_add_arg_1_data_;
    #if __tiny_cnn_GRAPH_PROFILE__
    start = xheep_match_cycles();
    #endif
    if( tvmgen_tiny_cnn_match_main_2(
            match_mem + 4096
            ,match_mem + 0
        )
    ) return -1;
    #if __tiny_cnn_GRAPH_PROFILE__
    end = xheep_match_cycles();
    tiny_cnn_node_4_perf_cnt = (int)((end - start) );;
    #endif

    #if __tiny_cnn_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] MATCH node tiny_cnn_node_4 done, output differs from checksum by %d\n\r", match_byte_checksum_check(match_mem + 0, __tiny_cnn_GRAPH_tiny_cnn_node_4_BYTES__, __tiny_cnn_GRAPH_tiny_cnn_node_4_CHECKSUM__));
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
    printf("[tiny_cnn GRAPH] Running TVM node tiny_cnn_node_5: 'tvmgen_tiny_cnn_fused_nn_max_pool2d_1'\n\r");
        #endif
    #endif





    tvm_fallback_dltensor_0.data = match_mem + 0;
    tvm_fallback_args_[0].v_handle = (void*)(&tvm_fallback_dltensor_0);
    tvm_fallback_dltensor_1.data = match_mem + 1024;
    tvm_fallback_args_[1].v_handle = (void*)(&tvm_fallback_dltensor_1);
    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
        start = xheep_match_cycles();
    #endif
    if( tvmgen_tiny_cnn_fused_nn_max_pool2d_1(tvm_fallback_args_, tvm_fallback_arg_type_ids_, 2,
                        tvm_fallback_out_ret_value_, tvm_fallback_out_ret_tcode_, tvm_fallback_resource_handle_)) return -1;
    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    end = xheep_match_cycles();
    tiny_cnn_node_5_perf_cnt = (int)((end - start) );
    #endif

    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] TVM node tiny_cnn_node_5 done, output differs from checksum by %d\n\r", match_byte_checksum_check(match_mem + 1024, __tiny_cnn_GRAPH_tiny_cnn_node_5_BYTES__, __tiny_cnn_GRAPH_tiny_cnn_node_5_CHECKSUM__));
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

    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] Running TVM node tiny_cnn_node_9: 'tvmgen_tiny_cnn_fused_nn_contrib_dense_pack_add'\n\r");
        #endif
    #endif





    tvm_fallback_dltensor_0.data = match_mem + 1024;
    tvm_fallback_args_[0].v_handle = (void*)(&tvm_fallback_dltensor_0);
    tvm_fallback_dltensor_1.data = p12_data_;
    tvm_fallback_args_[1].v_handle = (void*)(&tvm_fallback_dltensor_1);
    tvm_fallback_dltensor_2.data = p13_data_;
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
    tiny_cnn_node_9_perf_cnt = (int)((end - start) );
    #endif

    #if __tiny_cnn_GRAPH_DEBUG__
        #if __tiny_cnn_FALLBACK_GRAPH_DEBUG__
    printf("[tiny_cnn GRAPH] TVM node tiny_cnn_node_9 done, output differs from checksum by %d\n\r", match_byte_checksum_check(tiny_cnn_out_0_pt, __tiny_cnn_GRAPH_tiny_cnn_node_9_BYTES__, __tiny_cnn_GRAPH_tiny_cnn_node_9_CHECKSUM__));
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
    if (match_tiny_cnn_run_node_2(match_mem, match_ext_mem
        , input_pt
        , tiny_cnn_out_0_pt
    )) return -1;
    if (match_tiny_cnn_run_node_3(match_mem, match_ext_mem
        , input_pt
        , tiny_cnn_out_0_pt
    )) return -1;
    if (match_tiny_cnn_run_node_4(match_mem, match_ext_mem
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


    #if __tiny_cnn_FALLBACK_GRAPH_PROFILE__
    match_tiny_cnn_graph_profile_summary();
    #endif


return 0;
}
