/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/resident_data.h"

extern u8 *net_object_context;
/* Return the nested field or -1 if unavailable. */
s32 func_01EA55E8(void)
{
    u8 *p = net_object_context;
    if (p) {
        p = *(u8 **)(p + 0x138);
        if (p) return *(s32 *)(p + 0x458);
    }
    return -1;
}
