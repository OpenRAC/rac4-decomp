/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l41_battledome_tower/gameplay/weapon_pad_kind_to_item.c, with the US names. */
#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern s32 weapon_pad_item_table[];

// Look up arg0 in the 18-entry id/value table and return its value, else 0.
s32 weapon_pad_kind_to_item(s32 arg0) {
    s32 result = 0;
    s32 i;
    for (i = 0; i < 17; i++) {
        if (weapon_pad_item_table[i * 2] == arg0) {
            result = *(s32 *)((char *)weapon_pad_item_table + (i << 3) + 4);
            break;
        }
    }
    return result;
}
