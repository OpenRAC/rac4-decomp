/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strlen(s32, s32, s32, s32, s32, s32, s32, s32);

/* Returns the length in bytes of the text input's value. */
s32 text_input_tag_value_length(s32 tag, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return libc_strlen(tag + 184, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}
