/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

#include "pal/block_relocation.h"

typedef s32 (*Action)(u32, u32, u32, s32, const void *);
extern Action D_003CB970[];
extern s32 func_00405D38(u32);

s32 func_003F9398__pal(u32 source, u32 destination, u32 offset, u32 mode, s32 count, const void *payload)
{
    s32 i;
    s32 actions = func_00405D38(mode);
    s32 length = (u32)actions >> 28;

    for (i = 0; i < length; ++i) {
        D_003CB970[(actions >> (i * 4)) & 15](source, destination, offset, count, payload);
    }
    return 0;
}
