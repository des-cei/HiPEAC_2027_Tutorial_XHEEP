/*
 * Mohamed Amine Hamdi <mohamed.hamdi@polito.it>
 *
 * Copyright (C) 2024 Politecnico Di Torino
 * 
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License. 
*/


   


    // include params file
    #include "nodes/tiny_cnn/main_1_params.h"


    

    int tvmgen_tiny_cnn_match_main_1(
                void* var_input_0_pt,
                void* out_cast_2_out_pt
    )
    {
    
    


    
            void* main_1_conv2d_arg_1_pt = main_1_conv2d_arg_1_data;            void* main_1_multiply_arg_1_pt = main_1_multiply_arg_1_data;            void* main_1_add_arg_1_pt = main_1_add_arg_1_data;    MatchCtx* ctx = main_1_ctx;

    
    



        // Variable Tensors
            main_1_input_0->base_pt = var_input_0_pt;
            main_1_input_0->pt = var_input_0_pt;
            main_1_input_0->pts[XHEEP_L2] = var_input_0_pt;
        // Output Tensors
            main_1_cast_2_out->base_pt = out_cast_2_out_pt;
            main_1_cast_2_out->pt = out_cast_2_out_pt;
            main_1_cast_2_out->pts[XHEEP_L2] = out_cast_2_out_pt;
        // Constant Tensors
                main_1_conv2d_arg_1->base_pt = main_1_conv2d_arg_1_pt;
                main_1_conv2d_arg_1->pt = main_1_conv2d_arg_1_pt;
                main_1_conv2d_arg_1->pts[XHEEP_L2] = main_1_conv2d_arg_1_pt;
                main_1_multiply_arg_1->base_pt = main_1_multiply_arg_1_pt;
                main_1_multiply_arg_1->pt = main_1_multiply_arg_1_pt;
                main_1_multiply_arg_1->pts[XHEEP_L2] = main_1_multiply_arg_1_pt;
                main_1_add_arg_1->base_pt = main_1_add_arg_1_pt;
                main_1_add_arg_1->pt = main_1_add_arg_1_pt;
                main_1_add_arg_1->pts[XHEEP_L2] = main_1_add_arg_1_pt;

    
    
    


    
    


        // Intermediate Tensors

                volatile void* CONV_ACC_L1_base_pt = conv_acc_match_l1_base(ctx);
                int CONV_ACC_L1_curr_pt_offset = 0;

    
    
    


    int tile_mem_offset = 0;


        // block 0
            int block_0_loads = 0;
            
    

                

                    // compute the offset from the top level memory to obtain the correct tile for the transfer
                        int multiply_arg_1_CONV_ACC_L1_tile_size = main_1_multiply_arg_1_tiles_[CONV_ACC_L1*2+1].size * 4;
                        tile_mem_offset = 0;
                        void* multiply_arg_1_XHEEP_L2_tile_pt = main_1_multiply_arg_1->pts[XHEEP_L2] + (tile_mem_offset>0?tile_mem_offset:0);
                    main_1_multiply_arg_1->pts[CONV_ACC_L1] = CONV_ACC_L1_base_pt + CONV_ACC_L1_curr_pt_offset;
                    main_1_multiply_arg_1->pt = main_1_multiply_arg_1->pts[CONV_ACC_L1];
                    CONV_ACC_L1_curr_pt_offset += (multiply_arg_1_CONV_ACC_L1_tile_size + 63) & ~63; // align to 64 bytes
                        // call API for conv_acc-specific memory transfer handling
                        
 conv_acc_match_transfer(
                            ctx,main_1_multiply_arg_1,multiply_arg_1_XHEEP_L2_tile_pt,
                            main_1_multiply_arg_1->pts[CONV_ACC_L1],
                            MATCH_SW_LOAD_TENSOR,
                            XHEEP_L2,CONV_ACC_L1
                        );
                            block_0_loads++;
                    
                    // compute the offset from the top level memory to obtain the correct tile for the transfer
                        int add_arg_1_CONV_ACC_L1_tile_size = main_1_add_arg_1_tiles_[CONV_ACC_L1*2+1].size * 4;
                        tile_mem_offset = 0;
                        void* add_arg_1_XHEEP_L2_tile_pt = main_1_add_arg_1->pts[XHEEP_L2] + (tile_mem_offset>0?tile_mem_offset:0);
                    main_1_add_arg_1->pts[CONV_ACC_L1] = CONV_ACC_L1_base_pt + CONV_ACC_L1_curr_pt_offset;
                    main_1_add_arg_1->pt = main_1_add_arg_1->pts[CONV_ACC_L1];
                    CONV_ACC_L1_curr_pt_offset += (add_arg_1_CONV_ACC_L1_tile_size + 63) & ~63; // align to 64 bytes
                        // call API for conv_acc-specific memory transfer handling
                        
 conv_acc_match_transfer(
                            ctx,main_1_add_arg_1,add_arg_1_XHEEP_L2_tile_pt,
                            main_1_add_arg_1->pts[CONV_ACC_L1],
                            MATCH_SW_LOAD_TENSOR,
                            XHEEP_L2,CONV_ACC_L1
                        );
                            block_0_loads++;
                    
            

            
    
    


            /*
                for(main_1_block_0_loop_K_2_set();
                    main_1_block_0_loop_K_2_end();
                    main_1_block_0_loop_K_2_update()){
            */
            
    

                main_1_block_0_loop_K_2_set();
            
    
    

            

            while(main_1_block_0_loop_K_2_end()) {
            
    

                

            

            
    
    


            /*
                for(main_1_block_0_loop_OY_1_set();
                    main_1_block_0_loop_OY_1_end();
                    main_1_block_0_loop_OY_1_update()){
            */
            
    

                main_1_block_0_loop_OY_1_set();
            
    
    

            

            while(main_1_block_0_loop_OY_1_end()) {
            
    

                

                    // compute the offset from the top level memory to obtain the correct tile for the transfer
                            main_1_input_0_tiles_[CONV_ACC_L1*4+2].size = main_1_input_0_dim_2->curr_size; // this dim is not independent
                            main_1_input_0_tiles_[CONV_ACC_L1*4+2].max_size = main_1_input_0_dim_2->curr_max_size; // this dim is not independent
                            main_1_input_0_tiles_[CONV_ACC_L1*4+2].start_idx = main_1_input_0_dim_2->global_idx;
                            main_1_input_0_tiles_[CONV_ACC_L1*4+2].curr_idx = main_1_input_0_tiles_[CONV_ACC_L1*4+2].start_idx;
                            main_1_input_0_tiles_[CONV_ACC_L1*4+3].size = main_1_input_0_dim_3->curr_size; // this dim is not independent
                            main_1_input_0_tiles_[CONV_ACC_L1*4+3].max_size = main_1_input_0_dim_3->curr_max_size; // this dim is not independent
                            main_1_input_0_tiles_[CONV_ACC_L1*4+3].start_idx = main_1_input_0_dim_3->global_idx;
                            main_1_input_0_tiles_[CONV_ACC_L1*4+3].curr_idx = main_1_input_0_tiles_[CONV_ACC_L1*4+3].start_idx;
                        int input_0_CONV_ACC_L1_tile_size = main_1_input_0_tiles_[CONV_ACC_L1*4+1].size * main_1_input_0_tiles_[CONV_ACC_L1*4+2].size * main_1_input_0_tiles_[CONV_ACC_L1*4+3].size;
                        tile_mem_offset = (int)((main_1_input_0_dim_2->global_idx>0?main_1_input_0_dim_2->global_idx-(main_1_input_0_tiles_[XHEEP_L2*4+2].start_idx>0?main_1_input_0_tiles_[XHEEP_L2*4+2].start_idx:0):0) * main_1_input_0_tiles_[XHEEP_L2*4+3].size);
                        void* input_0_XHEEP_L2_tile_pt = main_1_input_0->pts[XHEEP_L2] + (tile_mem_offset>0?tile_mem_offset:0);
                    main_1_input_0->pts[CONV_ACC_L1] = CONV_ACC_L1_base_pt + CONV_ACC_L1_curr_pt_offset;
                    main_1_input_0->pt = main_1_input_0->pts[CONV_ACC_L1];
                    CONV_ACC_L1_curr_pt_offset += (input_0_CONV_ACC_L1_tile_size + 63) & ~63; // align to 64 bytes
                        // call API for conv_acc-specific memory transfer handling
                        
 conv_acc_match_transfer(
                            ctx,main_1_input_0,input_0_XHEEP_L2_tile_pt,
                            main_1_input_0->pts[CONV_ACC_L1],
                            MATCH_SW_LOAD_TENSOR,
                            XHEEP_L2,CONV_ACC_L1
                        );
                            block_0_loads++;
                    
                    // compute the offset from the top level memory to obtain the correct tile for the transfer
                            main_1_conv2d_arg_1_tiles_[CONV_ACC_L1*4+0].start_idx = main_1_conv2d_arg_1_dim_0->global_idx;
                            main_1_conv2d_arg_1_tiles_[CONV_ACC_L1*4+0].curr_idx = main_1_conv2d_arg_1_tiles_[CONV_ACC_L1*4+0].start_idx;
                        int conv2d_arg_1_CONV_ACC_L1_tile_size = main_1_conv2d_arg_1_tiles_[CONV_ACC_L1*4+0].size * main_1_conv2d_arg_1_tiles_[CONV_ACC_L1*4+1].size * main_1_conv2d_arg_1_tiles_[CONV_ACC_L1*4+2].size * main_1_conv2d_arg_1_tiles_[CONV_ACC_L1*4+3].size;
                        tile_mem_offset = (int)((main_1_conv2d_arg_1_dim_0->global_idx - main_1_conv2d_arg_1_tiles_[XHEEP_L2*4+0].start_idx) * main_1_conv2d_arg_1_tiles_[XHEEP_L2*4+1].size * main_1_conv2d_arg_1_tiles_[XHEEP_L2*4+2].size * main_1_conv2d_arg_1_tiles_[XHEEP_L2*4+3].size);
                        void* conv2d_arg_1_XHEEP_L2_tile_pt = main_1_conv2d_arg_1->pts[XHEEP_L2] + (tile_mem_offset>0?tile_mem_offset:0);
                    main_1_conv2d_arg_1->pts[CONV_ACC_L1] = CONV_ACC_L1_base_pt + CONV_ACC_L1_curr_pt_offset;
                    main_1_conv2d_arg_1->pt = main_1_conv2d_arg_1->pts[CONV_ACC_L1];
                    CONV_ACC_L1_curr_pt_offset += (conv2d_arg_1_CONV_ACC_L1_tile_size + 63) & ~63; // align to 64 bytes
                        // call API for conv_acc-specific memory transfer handling
                        
 conv_acc_match_transfer(
                            ctx,main_1_conv2d_arg_1,conv2d_arg_1_XHEEP_L2_tile_pt,
                            main_1_conv2d_arg_1->pts[CONV_ACC_L1],
                            MATCH_SW_LOAD_TENSOR,
                            XHEEP_L2,CONV_ACC_L1
                        );
                            block_0_loads++;
                    
                    // compute the offset from the top level memory to obtain the correct tile for the transfer
                            main_1_cast_2_out_tiles_[CONV_ACC_L1*4+1].start_idx = main_1_conv2d_arg_1_dim_0->global_idx;
                            main_1_cast_2_out_tiles_[CONV_ACC_L1*4+1].curr_idx = main_1_cast_2_out_tiles_[CONV_ACC_L1*4+1].start_idx;
                            main_1_cast_2_out_tiles_[CONV_ACC_L1*4+2].start_idx = main_1_conv2d_out_h->global_idx;
                            main_1_cast_2_out_tiles_[CONV_ACC_L1*4+2].curr_idx = main_1_cast_2_out_tiles_[CONV_ACC_L1*4+2].start_idx;
                        int cast_2_out_CONV_ACC_L1_tile_size = main_1_cast_2_out_tiles_[CONV_ACC_L1*4+1].size * main_1_cast_2_out_tiles_[CONV_ACC_L1*4+2].size * main_1_cast_2_out_tiles_[CONV_ACC_L1*4+3].size;
                        tile_mem_offset = (int)((main_1_conv2d_arg_1_dim_0->global_idx - main_1_cast_2_out_tiles_[XHEEP_L2*4+1].start_idx) * main_1_cast_2_out_tiles_[XHEEP_L2*4+2].size * main_1_cast_2_out_tiles_[XHEEP_L2*4+3].size + (main_1_conv2d_out_h->global_idx - main_1_cast_2_out_tiles_[XHEEP_L2*4+2].start_idx) * main_1_cast_2_out_tiles_[XHEEP_L2*4+3].size);
                        void* cast_2_out_XHEEP_L2_tile_pt = main_1_cast_2_out->pts[XHEEP_L2] + (tile_mem_offset>0?tile_mem_offset:0);
                    main_1_cast_2_out->pts[CONV_ACC_L1] = CONV_ACC_L1_base_pt + CONV_ACC_L1_curr_pt_offset;
                    main_1_cast_2_out->pt = main_1_cast_2_out->pts[CONV_ACC_L1];
                    CONV_ACC_L1_curr_pt_offset += (cast_2_out_CONV_ACC_L1_tile_size + 63) & ~63; // align to 64 bytes
                    
            

            
    
    

                
        
    

            

                    
                            
                                                        tile_mem_offset = (int)((main_1_conv2d_arg_1_dim_0->global_idx - main_1_multiply_arg_1_tiles_[CONV_ACC_L1*2+1].start_idx)) * 4;
                        main_1_multiply_arg_1->pt = main_1_multiply_arg_1->pts[CONV_ACC_L1] + (tile_mem_offset>0?tile_mem_offset:0);
                                main_1_multiply_arg_1_tiles_[CONV_ACC_L1*2+1].curr_idx = main_1_conv2d_arg_1_dim_0->global_idx;
                    
                            
                                                        tile_mem_offset = (int)((main_1_conv2d_arg_1_dim_0->global_idx - main_1_add_arg_1_tiles_[CONV_ACC_L1*2+1].start_idx)) * 4;
                        main_1_add_arg_1->pt = main_1_add_arg_1->pts[CONV_ACC_L1] + (tile_mem_offset>0?tile_mem_offset:0);
                                main_1_add_arg_1_tiles_[CONV_ACC_L1*2+1].curr_idx = main_1_conv2d_arg_1_dim_0->global_idx;
            

        
    
    

        
        


        
    

            

        
    
    

                conv_acc_match_compute_tile(ctx);

                    conv_acc_match_wait(ctx);

        

        
        
    

            

        
    
    

        
            

            
    

                

                        
                            CONV_ACC_L1_curr_pt_offset -= (input_0_CONV_ACC_L1_tile_size + 63) & ~63; // align to 64 bytes
                        
                            CONV_ACC_L1_curr_pt_offset -= (conv2d_arg_1_CONV_ACC_L1_tile_size + 63) & ~63; // align to 64 bytes
                        
                            // call API for conv_acc-specific memory transfer handling
                            
 conv_acc_match_transfer(
                                ctx,main_1_cast_2_out,cast_2_out_XHEEP_L2_tile_pt,
                                main_1_cast_2_out->pts[CONV_ACC_L1],
                                MATCH_SW_STORE_TENSOR,
                                XHEEP_L2,CONV_ACC_L1
                            );
                            CONV_ACC_L1_curr_pt_offset -= (cast_2_out_CONV_ACC_L1_tile_size + 63) & ~63; // align to 64 bytes
                

            
    
    

            
                
    

                main_1_block_0_loop_OY_1_update();
                
    
    

                

                }
                
    

                main_1_block_0_loop_OY_1_reset();
                
    
    


            
    

                

                

            
    
    

            
                
    

                main_1_block_0_loop_K_2_update();
                
    
    

                

                }
                
    

                main_1_block_0_loop_K_2_reset();
                
    
    


            
    

                

                        
                            CONV_ACC_L1_curr_pt_offset -= (multiply_arg_1_CONV_ACC_L1_tile_size + 63) & ~63; // align to 64 bytes
                        
                            CONV_ACC_L1_curr_pt_offset -= (add_arg_1_CONV_ACC_L1_tile_size + 63) & ~63; // align to 64 bytes
                

            
    
    



    
    

    
    
    


    


        return 0;
    }



    
