/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct ShopEntry ShopEntry;
struct ShopEntry {
    s32 type;
    s32 extra_id;
};

s32 bot_skin_is_unlocked(s32, s32);
s32 bot_model_part_is_unlocked(s32, s32);

/* Returns whether an extra of type 10 or 11 offered by a shop entry is already unlocked (id 0 of
   type 10 and id 4 of type 11 always are). Returns 0 for other types. */
s32 shop_menu_entry_is_unlocked(ShopEntry *entry) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_v1;
    s32 unlocked;
    s32 var_v0;

    temp_v1 = entry->type;
    unlocked = 0;
    if (temp_v1 != 0xA) {
        if (temp_v1 == 0xB) {
            temp_a0 = entry->extra_id;
            unlocked = 1;
            if (temp_a0 != 4) {
                var_v0 = bot_model_part_is_unlocked(temp_a0, 1);
                goto block_6;
            }
        }
    } else {
        temp_a0_2 = entry->extra_id;
        unlocked = 1;
        if (temp_a0_2 != 0) {
            var_v0 = bot_skin_is_unlocked(temp_a0_2, 1);
block_6:
            unlocked = var_v0;
        }
    }
    return unlocked;
}
