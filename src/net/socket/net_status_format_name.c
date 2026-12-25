/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_snprintf(s32, s32, s32, s32, s32, s32, s32, s32);

/* Message formatter: prints the name at details +0xC through the format string. */
s32 net_status_format_name(s32 buf, s32 size, s32 format, s32 status, s32 details, s32 arg5, s32 arg6, s32 arg7)
{
    return libc_snprintf(buf, size, format, details + 12, details, arg5, arg6, arg7);
}
