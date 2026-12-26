#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_play_sound(s32);
extern s32 options_menu_states[];
s32 D_0021F840 = 0;

// Clears the pending-request flag D_0021F840, marks table entry arg0 as state 2
// in the 16-byte-stride table `options_menu_states`, then calls `ui_play_sound` with 0xC.
void options_menu_close(s32 arg0) {
    D_0021F840 = 0;
    options_menu_states[arg0 * 4] = 2;
    ui_play_sound(0xC);
}
