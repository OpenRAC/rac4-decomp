/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_player_get_weapon_override(s32 arg0);
extern s32 ui_player_get_equipped_weapon();
extern s32 is_online_game;
extern s32 D_0021EDD8;

/* Returns 0 only in mode 0 split play (D_0021EDD8 is 1) when the other player's `ui_player_get_equipped_weapon`
   value equals arg1 (for value 2, only if that player's byte at 0x1C is also clear); otherwise
   1. */
s32 ui_player_can_equip_weapon(s32 player, s32 arg1) {
    s32 other_player;
    s32 result;

    if (is_online_game != 0) {
        return 1;
    }
    if (D_0021EDD8 != 1) {
        return 1;
    }
    if (arg1 == 0xE) {
        return 1;
    }
    other_player = player == 0;
    result = 0;
    if (ui_player_get_equipped_weapon(other_player) != arg1 || (arg1 == 2 && ui_player_get_weapon_override(other_player) != 0)) {
        result = 1;
    }
    return result;
}
