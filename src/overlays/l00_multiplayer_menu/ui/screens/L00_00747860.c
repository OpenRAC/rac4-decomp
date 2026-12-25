#include "common.h"
/* Returns 1 when any of the four join slots already holds the given pad number. */
s32 func_L00_00747860(const u8 *menu, u32 pad)
{
    s32 index;
    const u32 *slot_pad = (const u32 *)(menu + 0x264);
    for (index = 0; index < 4; index++, slot_pad++) {
        if (*slot_pad == pad)
            return 1;
    }
    return 0;
}
