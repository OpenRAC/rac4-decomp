#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 squad_item_is_owned(s32 arg0);
extern void *squad_get(void);
extern s32 item_select_get_slot_item(s32);
extern s32 item_select_get_split_screen_weapon(s32 i);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern s32 weapon_is_owned(s32, s32);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 current_level;
extern s32 current_challenge_index;
extern s32 D_00171C14[];

/* Returns whether an item entry can be shown. Entries 8 and 9 always can; the others depend on
   ownership, or on the player's settings bits in online play. */
s32 item_select_is_available(s32 item) {
    u8 *p;
    u8 *s0;

    if ((u32)(item - 8) < 2) {
        return 1;
    }
    if (item < 8) {
        if (is_online_game == 0 && D_0021EDD8 == 1) {
            s0 = local_hero_get(gui_context_current());
            return weapon_is_owned(*(s32 *)(s0 + 0x26E4), item_select_get_split_screen_weapon(item));
        }
        p = squad_get();
        if (p != 0 && *(s32 *)(p + 0x1D0) == 0) {
            return 0;
        }
        if (current_level == 1 && current_challenge_index == 0 && !(D_00171C14[0] & 0x10000000)) {
            return 0;
        }
        return squad_item_is_owned(item_select_get_slot_item(item));
    }
    s0 = local_hero_get(gui_context_current());
    return weapon_is_owned(*(s32 *)(s0 + 0x26E4), item_select_get_slot_item(item));
}
