/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004BD7A8. */
#include "common.h"

extern s32 func_L00_00565110(s32, s32, s32);

s32 func_L00_0055D2C0(s32 p, s32 end, s32 base, s32 n, s32 skip)
{
    while (p < end) {
        if (func_L00_00565110(p - base, n, skip) > 0) {
            *(u32 *)p = ((*(u32 *)p << 8) & 0xFFFFFF00) | ((*(u32 *)p >> 24) & 0xFF);
        }
        p += 4;
    }
    return 0;
}
