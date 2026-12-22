/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-mips4 */
#include "common.h"

extern f32 func_01EFB224(u8 *, s32, u8 *, s32, s32);

s32 func_01EFB4E8__pal(u8 *ctx, u8 *buf, s32 start, s32 end, f32 limit)
{
    s32 result = 0;
    if (limit < func_01EFB224(ctx, **(s32 **)(ctx + 0x80), buf, start, end))
        result = 1;
    return result;
}
