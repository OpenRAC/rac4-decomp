/* cflags: @ee296 -O2 -G0 */
#include "common.h"

/* C adapted from rac3-decomp func_L39_004D8F00 */

extern s32 func_L00_005149C0(s32);
extern s32 func_L00_00514AB0(s32, s32, s32);
extern void func_L00_004F0320(s32);
extern s32 func_L00_00514C10(s32);
extern u32 func_L00_004F1710(u32);

/* Validates the input, flags a zero result from the second check, and writes the converted field. */
s32 func_L00_00514D00(s32 arg0, s32 arg1, u32 *arg2, s32 arg3, s32 *arg4) {
    s32 result;

    if (func_L00_005149C0(arg3) < 0) {
        return -0x6A;
    }
    result = func_L00_00514AB0(arg0, arg1, arg3);
    if (result < 0) {
        return -0x6A;
    }
    if (result == 0) {
        *arg4 = 1;
    }
    if (arg0 == 5) {
        func_L00_004F0320(arg3 + 4);
    } else if (func_L00_00514C10(arg3) < 0) {
        return -0x6A;
    }
    *arg2 = func_L00_004F1710(*(u32 *)(arg3 + 0x24));
    return 0x28;
}
