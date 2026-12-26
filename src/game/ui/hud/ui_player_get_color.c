/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

u32 ui_palette_get_color(s32, s32);
s32 ui_player_get_color_index();

/* Returns the given variant of a player's UI color. */
u32 ui_player_get_color(s32 player, s32 variant) {
    return ui_palette_get_color(ui_player_get_color_index(), variant);
}
