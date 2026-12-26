#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern s32 help_log_screens_short_view[];
#define D_316D00 (D_316D00_[0])

/* Clears dirty bit 1 (unused part) of the current player's help log screen. */
void help_log_clear_dirty_bit1(void) {
    s32 *temp_v0;

    temp_v0 = (s32 *)((u32)&help_log_screens_short + (gui_context_current() * 0x9E0));
    temp_v0[2] = temp_v0[2] & ~1;
}
