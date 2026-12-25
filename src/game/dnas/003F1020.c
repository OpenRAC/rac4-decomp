/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_003F4410(s32, s32, s32, s32, s32, s32, s32, s32);

/* Passes its eight arguments to func_003F4410 and returns the result. */
s32 func_003F1020(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return func_003F4410(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}
