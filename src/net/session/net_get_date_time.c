/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_date_time_query(s32, s32, s32, s32, s32, s32, s32, s32);

/* Forwards all arguments to `net_date_time_query` to get the current date and time. */
s32 net_get_date_time(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return net_date_time_query(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}
