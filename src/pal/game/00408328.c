/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern u32 func_00408A80__pal(s32, s32);

s32 func_00408328__pal(s32 *out, s32 *in)
{
    if (func_00408A80__pal(in[0], in[1]) > 0x800) {
        return 7;
    }
    *out = 0x40;
    return 0;
}
