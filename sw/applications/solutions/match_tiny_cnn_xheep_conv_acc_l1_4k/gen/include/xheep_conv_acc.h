#ifndef __MATCH_TARGET_xheep_conv_acc_H__
#define __MATCH_TARGET_xheep_conv_acc_H__

#include <stdint.h>

#include <conv_acc.h>

#define __XHEEP_CONV_ACC__NUM_EXEC_MODULE__ 1

#ifndef __XHEEP_L2__
#define __XHEEP_L2__
#define XHEEP_L2 0
#endif

    
        #ifndef __CONV_ACC_L1__
        #define __CONV_ACC_L1__
        #define CONV_ACC_L1 1
        #endif

    // extern volatile uint32_t conv_acc_args[16];

#ifndef __CONV2D_U8__
#define __CONV2D_U8__
#define conv2d_u8 0
#endif
#ifndef __CONV2D_S8__
#define __CONV2D_S8__
#define conv2d_s8 1
#endif

#endif