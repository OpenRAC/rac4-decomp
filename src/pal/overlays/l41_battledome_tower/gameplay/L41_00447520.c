#include "common.h"
#include "names/pal/level_41.h"

extern s32 weapon_pad_item_table[];

// Look up arg0 in the 18-entry id/value table and return its value, else 0.
s32 func_L41_00447520(s32 arg0) {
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
