/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 url_history_init(s32, s32, s32, s32, s32, s32, s32, s32);

/* Passes its arguments straight to `url_history_init`, which clears a page history. */
s32 url_history_construct(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return url_history_init(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}
