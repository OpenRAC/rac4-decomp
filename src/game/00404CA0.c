/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004BD4E0. */
#include "common.h"

extern s32 func_00409FC8(s32);
extern s32 (*D_003CCEE8[])(s32, s32, s32, s32, s32);

s32 func_00404CA0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5)
{
    s32 v;
    s32 n;
    s32 i;

    v = func_00409FC8(a3);
    n = (u32)v >> 28;
    for (i = 0; i < n; i++) {
        D_003CCEE8[(v >> (i * 4)) & 0xF](a0, a1, a2, a4, a5);
    }
    return 0;
}
