#ifndef __MATCH_tiny_cnn_RUNTIME_H__
#define __MATCH_tiny_cnn_RUNTIME_H__

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <tvm_runtime.h>  // Include TVM runtime API

#include <match/ctx.h>

#include <tiny_cnn/default_inputs.h>

// Include model specific headers
        #include <tiny_cnn_graph.h>

// Target specific includes
#include <xheep_conv_acc.h>
    #include <xheep_match.h>
    #include <conv_acc_match.h>




    void match_tiny_cnn_runtime(
        uint8_t* input_pt,
        int* output_pt,
    match_runtime_ctx* match_ctx);


#endif