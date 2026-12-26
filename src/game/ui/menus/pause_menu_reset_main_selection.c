#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 pause_menu_states_short_view[];
#define D_3098F0 (D_3098F0_[0])

/* Resets the saved selection of a player's first pause menu page. */
void pause_menu_reset_main_selection(s32 player) {
    *((s32 *)((u32)&pause_menu_states_short + (player * 0x1F8))) = 0;
}
