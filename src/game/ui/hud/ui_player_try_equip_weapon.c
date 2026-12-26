/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_player_get_weapon_override();
s32 ui_player_get_equipped_weapon(s32);
s32 ui_player_can_equip_weapon(s32, s32);
s32 local_hero_get(s32);
s32 func_00522868(s32, s32);

/* When the player's byte at 0x1C is clear, the value differs from the current one and
   `ui_player_can_equip_weapon` allows it, passes it to func_00522868 for the hero and returns 1. */
s32 ui_player_try_equip_weapon(s32 player, s32 value) {
    if (ui_player_get_weapon_override() == 0) {
        if ((value != ui_player_get_equipped_weapon(player)) && (ui_player_can_equip_weapon(player, value) != 0)) {
            func_00522868(local_hero_get(player), value);
            return 1;
        }
        return 0;
    }
    return 0;
}
