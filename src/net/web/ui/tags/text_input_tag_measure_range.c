/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 text_input_tag_measure_string_range(s32, s32, s32, s32, s32, s32, s32, s32);

/* Returns the width of a range of the tag's own value, through `text_input_tag_measure_string_range`. */
s32 text_input_tag_measure_range(s32 tag, s32 start, s32 end, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return text_input_tag_measure_string_range(tag, tag + 0xB8, start, end, arg4, arg5, arg6, arg7);
}
