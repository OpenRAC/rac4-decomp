/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 url_history_get_current(s32, s32, s32, s32, s32, s32, s32, s32);

/* Forwards to the history routine for the page's history at offset 0x3AD8. */
s32 web_page_get_current_url(s32 page, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return url_history_get_current(page + 15064, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}
