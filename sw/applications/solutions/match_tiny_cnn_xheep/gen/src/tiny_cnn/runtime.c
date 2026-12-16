#include <tiny_cnn/runtime.h>



void match_tiny_cnn_runtime(
        uint8_t* input_pt,
        int* output_pt,
    match_runtime_ctx* match_ctx){

        match_ctx->status = match_tiny_cnn_run_graph(
                input_pt,
                 output_pt
        );

    return;
}




