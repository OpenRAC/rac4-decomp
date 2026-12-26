/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 utf8_truncate_to_width(s32, s32, s32, s32, s32, s32, s32, s32);

/* Forwards to `utf8_truncate_to_width` with the first argument moved to third place. */
s32 web_text_truncate_to_width(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return utf8_truncate_to_width(arg1, arg2, arg0, arg3, arg4, arg5, arg6, arg7);
}
