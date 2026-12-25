/* cflags:  */
#include "common.h"
#include "names/pal/levels.h"

s32 func_00474368(s32, s32, s32);           /* extern */
extern s32 D_L08_00222714;

/* Puts all six blades of the hub in state 2. */
s32 blade_hub_set_blades_full_speed(void *hub) {
    s32 *blade_index;
    s32 result;
    s32 offset;
    s32 remaining;

    remaining = 5;
    blade_index = (s32 *)((*(s32 *)((u8 *)(hub) + (0xAC))) + 0x10);
    do {
        offset = *blade_index << 8;
        blade_index = (s32 *)((unsigned char *)(blade_index) + (4));
        remaining = remaining - 1;
        result = func_00474368(D_L08_00222714 + offset, 2, -1);
    } while (remaining >= 0);
    return result;
}
