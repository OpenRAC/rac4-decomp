#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 difficulty_menu_screens_short_view[];
#define D_31B6B0 (D_31B6B0_[0])

/* Returns whether the player's difficulty screen is in state 0 or 1, that is, open. */
s32 difficulty_menu_is_open(s32 arg0) {
    return (u32) *((s32 *)((u32)&difficulty_menu_screens_short + (arg0 * 0x1C))) < 2U;
}
