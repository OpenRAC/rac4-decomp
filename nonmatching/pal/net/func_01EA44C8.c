/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. BYTES 35/88 (13 words differ).
 *
 * The index calculation, frame setup, and delay-slot return occur in a different order.
 * The tested draft forms the slot pointer before its bounds check. Move that calculation inside the valid-index path before landing. The already tested alternatives also form it early.
 * 1/2 checked references match at their offsets; 1 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EA44C8 nonmatching/pal/net/func_01EA44C8.c --diff
 */
#include "common.h"

extern s32 D_001AF9A8[256];
extern s32 func_01EA0668(u32 size);

/* Returns the object at a valid index, allocating it on first use. */
s32 func_01EA44C8(u32 index)
{
    u32 offset = index << 2; s32 *slot = (s32 *)((u8 *)D_001AF9A8 + offset);
    s32 result = 0;

    if (index < 256) {
        result = *slot;
        if (result == 0) {
            *slot = func_01EA0668(0x1A0);
            result = *slot;
        }
    }
    return result;
}
