/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-mips4 */
#include "common.h"
#include "names/net.h"

extern f32 text_area_tag_measure_range(u8 *, s32, u8 *, s32, s32);

/* Returns 1 when the range of the string is drawn wider than the given width, else 0. */
s32 text_area_tag_range_exceeds_width(u8 *tag, u8 *text, s32 start, s32 end, f32 max_width)
{
    s32 result = 0;
    if (max_width < text_area_tag_measure_range(tag, **(s32 **)(tag + 0x80), text, start, end)) {
        result = 1;
    }
    return result;
}
