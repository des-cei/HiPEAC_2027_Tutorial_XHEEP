#ifndef __MATCH_NODE_PARAMS_tvmgen_tiny_cnn_match_main_0_H__
#define __MATCH_NODE_PARAMS_tvmgen_tiny_cnn_match_main_0_H__

#include <match/ctx.h>
#include <match/utils.h>
#include <match/types.h>

#include <xheep_conv_acc.h>
#include <conv_acc.h>
#include <nodes/tiny_cnn/main_0_data.h>
#include <conv_acc_match.h>

// DIMS
extern const char* main_0_dims_names_[];
extern MatchDim main_0_dims_[9+1];
extern MatchDim* main_0_input_0_dim_0;
extern MatchDim* main_0_input_0_dim_1;
extern MatchDim* main_0_input_0_dim_2;
extern MatchDim* main_0_input_0_dim_3;
extern MatchDim* main_0_conv2d_arg_1_dim_0;
extern MatchDim* main_0_conv2d_arg_1_dim_2;
extern MatchDim* main_0_conv2d_arg_1_dim_3;
extern MatchDim* main_0_conv2d_out_h;
extern MatchDim* main_0_conv2d_out_w;
extern MatchDim* main_0_default;
extern MatchDims main_0_dims_cnt_;

// TILES
extern MatchTensorTile main_0_input_0_tiles_[8];
extern MatchTensorTile* main_0_input_0_tiles;
extern MatchTensorTile main_0_conv2d_arg_1_tiles_[8];
extern MatchTensorTile* main_0_conv2d_arg_1_tiles;
extern MatchTensorTile main_0_multiply_arg_1_tiles_[4];
extern MatchTensorTile* main_0_multiply_arg_1_tiles;
extern MatchTensorTile main_0_add_arg_1_tiles_[4];
extern MatchTensorTile* main_0_add_arg_1_tiles;
extern MatchTensorTile main_0_cast_2_out_tiles_[8];
extern MatchTensorTile* main_0_cast_2_out_tiles;


extern const char* main_0_tensors_names_[];
extern MatchTensor main_0_tensors_[5];
extern unsigned int main_0_input_0_pts[2];
extern MatchTensor* main_0_input_0;
extern unsigned int main_0_conv2d_arg_1_pts[2];
extern MatchTensor* main_0_conv2d_arg_1;
extern unsigned int main_0_multiply_arg_1_pts[2];
extern MatchTensor* main_0_multiply_arg_1;
extern unsigned int main_0_add_arg_1_pts[2];
extern MatchTensor* main_0_add_arg_1;
extern unsigned int main_0_cast_2_out_pts[2];
extern MatchTensor* main_0_cast_2_out;
extern MatchTensors main_0_tensors_cnt_;

// ops
extern const char* main_0_ops_names_[];
extern MatchOp main_0_ops_[7];
extern MatchConv2DAttrs main_0_op_conv2d_attrs_;
extern MatchConv2DAttrs* main_0_conv2d_attrs;
extern MatchOp* main_0_conv2d_op;
extern MatchCastAttrs main_0_op_cast_attrs_;
extern MatchCastAttrs* main_0_cast_attrs;
extern MatchOp* main_0_cast_op;
extern MatchMultiplyAttrs main_0_op_multiply_attrs_;
extern MatchMultiplyAttrs* main_0_multiply_attrs;
extern MatchOp* main_0_multiply_op;
extern MatchAddAttrs main_0_op_add_attrs_;
extern MatchAddAttrs* main_0_add_attrs;
extern MatchOp* main_0_add_op;
extern MatchRightShiftAttrs main_0_op_right_shift_attrs_;
extern MatchRightShiftAttrs* main_0_right_shift_attrs;
extern MatchOp* main_0_right_shift_op;
extern MatchClipAttrs main_0_op_clip_attrs_;
extern MatchClipAttrs* main_0_clip_attrs;
extern MatchOp* main_0_clip_op;
extern MatchCastAttrs main_0_op_cast_2_attrs_;
extern MatchCastAttrs* main_0_cast_2_attrs;
extern MatchOp* main_0_cast_2_op;
extern MatchOps main_0_ops_cnt_;

extern volatile MatchCtx main_0_ctx_;

extern volatile MatchCtx* main_0_ctx;

static inline void main_0_update_input_0_dim_2(){
    main_0_input_0_dim_2->global_idx = 
    (1*main_0_conv2d_out_h->global_idx)
     + (1*main_0_conv2d_arg_1_dim_2->global_idx)
     + (-1*1)
    ;
    main_0_input_0_dim_2->curr_max_size = 
    (1*main_0_conv2d_out_h->curr_size)
     + (1*main_0_conv2d_arg_1_dim_2->curr_size)
     + (-1*1)
    ;
    // if input_0_dim_2 goes behind 0 it means there was padding so that shouldnt count for the size
    // same if it goes over the real size
    int max_size = (main_0_input_0_dim_2->global_idx + main_0_input_0_dim_2->curr_max_size) - main_0_input_0_dim_2->size;
    int min_size = -main_0_input_0_dim_2->global_idx;
    main_0_input_0_dim_2->curr_size = main_0_input_0_dim_2->curr_max_size - ((max_size>0?max_size:0) + (min_size>0?min_size:0));
}
static inline void main_0_update_input_0_dim_3(){
    main_0_input_0_dim_3->global_idx = 
    (1*main_0_conv2d_out_w->global_idx)
     + (1*main_0_conv2d_arg_1_dim_3->global_idx)
     + (-1*1)
    ;
    main_0_input_0_dim_3->curr_max_size = 
    (1*main_0_conv2d_out_w->curr_size)
     + (1*main_0_conv2d_arg_1_dim_3->curr_size)
     + (-1*1)
    ;
    // if input_0_dim_3 goes behind 0 it means there was padding so that shouldnt count for the size
    // same if it goes over the real size
    int max_size = (main_0_input_0_dim_3->global_idx + main_0_input_0_dim_3->curr_max_size) - main_0_input_0_dim_3->size;
    int min_size = -main_0_input_0_dim_3->global_idx;
    main_0_input_0_dim_3->curr_size = main_0_input_0_dim_3->curr_max_size - ((max_size>0?max_size:0) + (min_size>0?min_size:0));
}


// loops iters counters
        extern volatile int main_0_block_0_loop_OY_2_iter;

        static inline void main_0_block_0_loop_OY_2_set(){
            main_0_block_0_loop_OY_2_iter = 0;
            main_0_conv2d_out_h->curr_size = 4.0;
            main_0_conv2d_out_h->curr_max_size = 4.0;
            main_0_update_input_0_dim_2();
        }
        static inline int main_0_block_0_loop_OY_2_reset(){
            // main_0_block_0_loop_OY_2_iter = 0;
            main_0_conv2d_out_h->global_idx -= 16.0;
            main_0_update_input_0_dim_2();
            return 0;
        }
        static inline void main_0_block_0_loop_OY_2_update(){
            main_0_block_0_loop_OY_2_iter += 1;
            main_0_conv2d_out_h->global_idx += 4.0;
            // update the current size of the dim
            main_0_conv2d_out_h->curr_size = 4.0;
            main_0_conv2d_out_h->curr_max_size = 4.0;
            main_0_update_input_0_dim_2();
        }
        static inline int main_0_block_0_loop_OY_2_end(){
            return main_0_block_0_loop_OY_2_iter < 4;
        }

        extern volatile int main_0_block_0_loop_OX_iter;

        static inline void main_0_block_0_loop_OX_set(){
            main_0_block_0_loop_OX_iter = 0;
            main_0_conv2d_out_w->curr_size = 1.0;
            main_0_conv2d_out_w->curr_max_size = 1.0;
            main_0_update_input_0_dim_3();
        }
        static inline int main_0_block_0_loop_OX_reset(){
            // main_0_block_0_loop_OX_iter = 0;
            main_0_conv2d_out_w->global_idx -= 16.0;
            main_0_update_input_0_dim_3();
            return 0;
        }
        static inline void main_0_block_0_loop_OX_update(){
            main_0_block_0_loop_OX_iter += 1;
            main_0_conv2d_out_w->global_idx += 1.0;
            // update the current size of the dim
            main_0_conv2d_out_w->curr_size = 1.0;
            main_0_conv2d_out_w->curr_max_size = 1.0;
            main_0_update_input_0_dim_3();
        }
        static inline int main_0_block_0_loop_OX_end(){
            return main_0_block_0_loop_OX_iter < 16;
        }

        extern volatile int main_0_block_0_loop_OY_iter;

        static inline void main_0_block_0_loop_OY_set(){
            main_0_block_0_loop_OY_iter = 0;
            main_0_conv2d_out_h->curr_size = 1.0;
            main_0_conv2d_out_h->curr_max_size = 1.0;
            main_0_update_input_0_dim_2();
        }
        static inline int main_0_block_0_loop_OY_reset(){
            // main_0_block_0_loop_OY_iter = 0;
            main_0_conv2d_out_h->global_idx -= 4.0;
            main_0_update_input_0_dim_2();
            return 0;
        }
        static inline void main_0_block_0_loop_OY_update(){
            main_0_block_0_loop_OY_iter += 1;
            main_0_conv2d_out_h->global_idx += 1.0;
            // update the current size of the dim
            main_0_conv2d_out_h->curr_size = 1.0;
            main_0_conv2d_out_h->curr_max_size = 1.0;
            main_0_update_input_0_dim_2();
        }
        static inline int main_0_block_0_loop_OY_end(){
            return main_0_block_0_loop_OY_iter < 4;
        }

        extern volatile int main_0_block_0_loop_K_1_iter;

        static inline void main_0_block_0_loop_K_1_set(){
            main_0_block_0_loop_K_1_iter = 0;
            main_0_conv2d_arg_1_dim_0->curr_size = 4.0;
            main_0_conv2d_arg_1_dim_0->curr_max_size = 4.0;
        }
        static inline int main_0_block_0_loop_K_1_reset(){
            // main_0_block_0_loop_K_1_iter = 0;
            main_0_conv2d_arg_1_dim_0->global_idx -= 8.0;
            return 0;
        }
        static inline void main_0_block_0_loop_K_1_update(){
            main_0_block_0_loop_K_1_iter += 1;
            main_0_conv2d_arg_1_dim_0->global_idx += 4.0;
            // update the current size of the dim
            main_0_conv2d_arg_1_dim_0->curr_size = 4.0;
            main_0_conv2d_arg_1_dim_0->curr_max_size = 4.0;
        }
        static inline int main_0_block_0_loop_K_1_end(){
            return main_0_block_0_loop_K_1_iter < 2;
        }

        extern volatile int main_0_block_0_loop_FX_iter;

        static inline void main_0_block_0_loop_FX_set(){
            main_0_block_0_loop_FX_iter = 0;
            main_0_conv2d_arg_1_dim_3->curr_size = 1.0;
            main_0_conv2d_arg_1_dim_3->curr_max_size = 1.0;
            main_0_update_input_0_dim_3();
        }
        static inline int main_0_block_0_loop_FX_reset(){
            // main_0_block_0_loop_FX_iter = 0;
            main_0_conv2d_arg_1_dim_3->global_idx -= 3.0;
            main_0_update_input_0_dim_3();
            return 0;
        }
        static inline void main_0_block_0_loop_FX_update(){
            main_0_block_0_loop_FX_iter += 1;
            main_0_conv2d_arg_1_dim_3->global_idx += 1.0;
            // update the current size of the dim
            main_0_conv2d_arg_1_dim_3->curr_size = 1.0;
            main_0_conv2d_arg_1_dim_3->curr_max_size = 1.0;
            main_0_update_input_0_dim_3();
        }
        static inline int main_0_block_0_loop_FX_end(){
            return main_0_block_0_loop_FX_iter < 3;
        }

        extern volatile int main_0_block_0_loop_FY_iter;

        static inline void main_0_block_0_loop_FY_set(){
            main_0_block_0_loop_FY_iter = 0;
            main_0_conv2d_arg_1_dim_2->curr_size = 1.0;
            main_0_conv2d_arg_1_dim_2->curr_max_size = 1.0;
            main_0_update_input_0_dim_2();
        }
        static inline int main_0_block_0_loop_FY_reset(){
            // main_0_block_0_loop_FY_iter = 0;
            main_0_conv2d_arg_1_dim_2->global_idx -= 3.0;
            main_0_update_input_0_dim_2();
            return 0;
        }
        static inline void main_0_block_0_loop_FY_update(){
            main_0_block_0_loop_FY_iter += 1;
            main_0_conv2d_arg_1_dim_2->global_idx += 1.0;
            // update the current size of the dim
            main_0_conv2d_arg_1_dim_2->curr_size = 1.0;
            main_0_conv2d_arg_1_dim_2->curr_max_size = 1.0;
            main_0_update_input_0_dim_2();
        }
        static inline int main_0_block_0_loop_FY_end(){
            return main_0_block_0_loop_FY_iter < 3;
        }

        extern volatile int main_0_block_0_loop_K_iter;

        static inline void main_0_block_0_loop_K_set(){
            main_0_block_0_loop_K_iter = 0;
            main_0_conv2d_arg_1_dim_0->curr_size = 1.0;
            main_0_conv2d_arg_1_dim_0->curr_max_size = 1.0;
        }
        static inline int main_0_block_0_loop_K_reset(){
            // main_0_block_0_loop_K_iter = 0;
            main_0_conv2d_arg_1_dim_0->global_idx -= 4.0;
            return 0;
        }
        static inline void main_0_block_0_loop_K_update(){
            main_0_block_0_loop_K_iter += 1;
            main_0_conv2d_arg_1_dim_0->global_idx += 1.0;
            // update the current size of the dim
            main_0_conv2d_arg_1_dim_0->curr_size = 1.0;
            main_0_conv2d_arg_1_dim_0->curr_max_size = 1.0;
        }
        static inline int main_0_block_0_loop_K_end(){
            return main_0_block_0_loop_K_iter < 4;
        }


// Node Profiling
extern volatile node_stats_t main_0_stats;

#endif