#include <tiny_cnn/default_inputs.h>
#include <tiny_cnn/runtime.h>

// target specific inlcudes
#include <xheep_match.h>
#include <conv_acc_match.h>




int main(int argc, char** argv){
    // target specific inits
    xheep_match_init();
    conv_acc_match_init();
    
    match_runtime_ctx match_ctx;


    // setting inputs pointers
    uint8_t* input_pt = input_default;
    // setting outputs pointers
    int output_pt_[10];
    int* output_pt = output_pt_;

    match_tiny_cnn_runtime(
        input_pt,
        output_pt,
        &match_ctx
    );
    
    xheep_match_check_output(
        output_pt,
        10,
        match_ctx.status
    );
    
    // target specific cleaning functions
    return 0;
}