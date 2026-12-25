/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_get_key(s32, void *);
/* Map the helper result to status one or two. */
s32 func_01EC3430(void)
{
    s32 value = dme_get_key(0, 0);
    s32 result = 1;
    if (value) result = 2;
    return result;
}
