#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern s32 item_stand_item_weapon_table[];

// Look up arg0 in the 18-entry id/value table and return its value, else 0.
s32 item_stand_get_weapon_id(s32 arg0) {
    s32 result = 0;
    s32 i;
    for (i = 0; i < 18; i++) {
        if (item_stand_item_weapon_table[i * 2] == arg0) {
            result = *(s32 *)((char *)item_stand_item_weapon_table + (i << 3) + 4);
            break;
        }
    }
    return result;
}
