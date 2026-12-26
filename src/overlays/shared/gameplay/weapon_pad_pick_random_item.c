#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_L00_005E60A0(s32);
extern s32 func_L00_006FDE10(s32);
extern s32 func_00446418(s32);
extern s32 weapon_pad_random_items[];
extern u8 *match_rules;

/* Returns a random available weapon item other than the given one, or the given one when there
   is no other. */
s32 weapon_pad_pick_random_item(s32 exclude_item) {
    s32 item = 0;
    s32 i;
    s32 j;
    s32 item_count = 9;
    if (match_rules[0x21] == 0) item_count = 8;
    for (i = 0; i < 16; i++) {
        item = weapon_pad_random_items[func_L00_005E60A0(item_count)];
        if (func_L00_006FDE10(func_00446418(item)) != 0 && item != exclude_item) break;
        item = 0;
    }
    if (item == 0) {
        for (j = 0; j < item_count; j++) {
            item = weapon_pad_random_items[j];
            if (func_L00_006FDE10(func_00446418(item)) != 0 && item != exclude_item) break;
            item = 0;
        }
    }
    if (item != 0) return item;
    return exclude_item;
}
