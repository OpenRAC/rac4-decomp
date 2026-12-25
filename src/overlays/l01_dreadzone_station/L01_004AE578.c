/* cflags: -ffast-math */
#include "common.h"
#include "names/resident_data.h"

extern s32 game_frame_count;
extern u8 *D_3660F8[];

/* Raises each active slot to its bound and checks for a value above it. */
s32 func_L01_004AE578(u8 *obj)
{
    u8 *data = *(u8 **)(obj + 0xAC);
    f32 *slot;
    u8 **entry;
    s32 i;
    u8 *p;
    if (game_frame_count < 60)
        return 1;
    slot = (f32 *)(data + 0x6C);
    p = D_3660F8[0];
    i = 0;
    entry = D_3660F8;
    do {
        entry++;
        if (p) {
            f32 *bound = (f32 *)(p + 0x2E20);
            *slot = *slot < *bound ? *bound : *slot;
            if (*bound < *slot)
                return 0;
        }
        i++;
        slot++;
        p = *entry;
    } while (i < 10);
    return 1;
}
