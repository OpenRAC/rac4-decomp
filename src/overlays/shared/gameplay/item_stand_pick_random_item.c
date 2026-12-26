#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_L00_005E60A0(s32);
extern s32 func_L00_006FDE10(s32);
extern s32 item_stand_get_weapon_id(s32);
extern s32 item_stand_random_items[];
extern u8 *match_rules;

// Pick a random usable table entry other than arg0, else the first usable one.
s32 item_stand_pick_random_item(s32 arg0) {
    s32 found = 0;
    s32 i;
    s32 j;
    s32 count = 9;
    if (match_rules[0x21] == 0) count = 8;
    for (i = 0; i < 16; i++) {
        found = item_stand_random_items[func_L00_005E60A0(count)];
        if (func_L00_006FDE10(item_stand_get_weapon_id(found)) != 0 && found != arg0) break;
        found = 0;
    }
    if (found == 0) {
        for (j = 0; j < count; j++) {
            found = item_stand_random_items[j];
            if (func_L00_006FDE10(item_stand_get_weapon_id(found)) != 0 && found != arg0) break;
            found = 0;
        }
    }
    return found;
}
