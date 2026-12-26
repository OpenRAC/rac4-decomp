#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern s32 challenge_menu_screens_short_view[];
#define D_30F820 (D_30F820_[0])

/* Clears dirty bit 1 (unused part) of the current player's level challenge list screen. */
void level_challenge_menu_clear_dirty_bit1(void) {
    s32 *temp_v0;

    temp_v0 = (s32 *)((u32)&challenge_menu_screens_short + (gui_context_current() * 0x103C));
    temp_v0[2] = temp_v0[2] & ~1;
}
