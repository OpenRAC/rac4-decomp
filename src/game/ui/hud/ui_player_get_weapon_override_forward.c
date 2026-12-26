/* cflags: -mno-split-addresses */
#include "game_mode_queries.h"
#include "names/game.h"

extern u8 ui_player_get_weapon_override(s32 player);

/* Returns the byte at 0x1C of a player's UI record. */
u8 ui_player_get_weapon_override_forward(s32 player)
{
    return ui_player_get_weapon_override(player);
}
