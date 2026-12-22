/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-mips4 */
#include "common.h"

extern f32 func_01EFB224(u8 *, s32, u8 *, s32, s32);

s32 func_01EFB4E8(u8 *a0, u8 *a1, s32 a2, s32 a3, f32 f0)
{
    s32 res = 0;
    if (f0 < func_01EFB224(a0, **(s32 **)(a0 + 0x80), a1, a2, a3)) {
        res = 1;
    }
    return res;
}
