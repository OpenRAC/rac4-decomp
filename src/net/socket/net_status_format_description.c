/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_snprintf(s32, s32, s32, s32);

/* Message formatter: prints the description from the details record through the format string,
   taking the field at +0x17C for source kind 3 and +8 for kind 4. */
s32 net_status_format_description(s32 buf, s32 size, s32 format, s32 status, s32 details)
{
    if (*(s32 *)(status + 0x28) == 3) {
        return libc_snprintf(buf, size, format, details + 0x17C);
    }
    if (*(s32 *)(status + 0x28) == 4) {
        return libc_snprintf(buf, size, format, details + 8);
    }
}
