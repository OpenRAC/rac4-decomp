#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern s32 split_screen_mode, D_0021EDCC, is_online_game, D_0021EDD8, D_2215A4;
extern u8 ui_menu_states_short[];

// Reset the +0x38 and +0xC words of the entry of `ui_menu_states_short` (0x3C bytes each)
// selected by `gui_context_current`. In mode `is_online_game` = 0 with D_0021EDD8 = 1, move
// the pending value D_0021EDCC (or `split_screen_mode` when that is -1) into D_2215A4
// and clear its source.
void ui_menu_screen_enter(void) {
    u8 *entry = ui_menu_states_short + gui_context_current() * 0x3C;
    s32 old;
    *(s32 *)(entry + 0x38) = 0;
    *(s32 *)(entry + 0xC) = 0;
    if (is_online_game != 0) return;
    if (D_0021EDD8 != 1) return;
    if (D_0021EDCC != -1) {
        D_2215A4 = D_0021EDCC;
        D_0021EDCC = 0;
        return;
    }
    old = split_screen_mode;
    split_screen_mode = 0;
    D_2215A4 = old;
}
