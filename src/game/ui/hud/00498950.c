/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 local_hero_get();
s32 func_00512748(s32);
extern u8 D_0021DE32[];
extern u8 D_0021DE33[];
extern s32 is_online_game;

/* Returns the color index of a player: the hero's value from func_00512748, or outside game mode
   1 the override byte for player 0 or 1 (stored plus 1) when set. */
s32 func_00498950(s32 player) {
    s32 color_index;
    s32 override_value;
    color_index = func_00512748(local_hero_get());
    if (is_online_game != 1) {
        if (player == 0) override_value = D_0021DE32[0]; else override_value = D_0021DE33[0];
        if (override_value != 0) { override_value--; color_index = override_value; }
    }
    return color_index;
}
