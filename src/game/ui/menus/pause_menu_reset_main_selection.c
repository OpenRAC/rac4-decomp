#include "common.h"
#include "names/game.h"

extern s32 D_3098F0_[];
#define D_3098F0 (D_3098F0_[0])

/* Resets the saved selection of a player's first pause menu page. */
void pause_menu_reset_main_selection(s32 player) {
    *((s32 *)((u32)&D_3098F0 + (player * 0x1F8))) = 0;
}
