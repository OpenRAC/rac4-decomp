/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

#include "pal/block_relocation.h"

typedef s32 (*Action)(u32, u32, u32, s32, const void *);
extern Action D_00498DD8[];
extern s32 func_L00_0051E1D8(u32);

s32 func_L00_004F92E0(u32 source, u32 destination, u32 offset, u32 mode, s32 count, const void *payload)
{
    s32 i;
    s32 actions = func_L00_0051E1D8(mode);
    s32 length = (u32)actions >> 28;

    for (i = 0; i < length; ++i) {
        D_00498DD8[(actions >> (i * 4)) & 15](source, destination, offset, count, payload);
    }
    return 0;
}
