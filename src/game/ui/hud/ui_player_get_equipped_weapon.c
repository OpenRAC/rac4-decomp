#include "game_mode_queries.h"
#include "names/game.h"

extern void *local_hero_get(s32 player);

/* Returns the mode word of the selected player, with a fallback when it is zero. */
s32 ui_player_get_equipped_weapon(s32 player)
{
    s32 mode;
    u8 *record;

    record = local_hero_get(player);
    mode = *(s32 *)(record + 0x2674);
    if (mode == 0) {
        mode = *(s32 *)(record + 0x268C);
    }
    return mode;
}
