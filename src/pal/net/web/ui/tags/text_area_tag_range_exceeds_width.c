/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-mips4 */
#include "common.h"
#include "names/pal/net.h"

extern f32 text_area_tag_measure_range(u8 *, s32, u8 *, s32, s32);

/* Returns 1 when the range of the string is drawn wider than the given width, else 0. */
s32 func_01EFB4E8__pal(u8 *ctx, u8 *buf, s32 start, s32 end, f32 limit)
{
    s32 result = 0;
    if (limit < text_area_tag_measure_range(ctx, **(s32 **)(ctx + 0x80), buf, start, end))
        result = 1;
    return result;
}
