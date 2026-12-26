/* cflags:  */
/* C from the PAL source src/pal/overlays/l08_mining_facility/blade_hub_set_blades_slowing.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/level_08.h"
#include "names/levels.h"

s32 moby_set_state(s32, s32, s32);           /* extern */
extern s32 moby_list_l08;

/* Puts all six blades of the hub in state 4. */
s32 blade_hub_set_blades_slowing(void *hub) {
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
        result = moby_set_state(moby_list_l08 + offset, 4, -1);
    } while (remaining >= 0);
    return result;
}
