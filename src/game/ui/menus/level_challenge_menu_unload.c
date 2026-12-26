#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 challenge_menu_gui_short;
extern u8 challenge_menu_screens_short[];
extern void asset_cache_release_handle(s32);
extern void ui_menu_enter_pending_page(s32);
extern void ui_box_detach(s32, s32, s32, s32);
extern void level_challenge_menu_release(void);
extern s32 gui_context_current(void);

// Tear down the entry for the current owner (`gui_context_current`): reset its +8 word,
// run `ui_box_detach` with the key `challenge_menu_gui_short`, run `level_challenge_menu_release`, release
// (`asset_cache_release_handle`) and clear its handles at +0xC, +0x10 and +0x14, then run
// `ui_menu_enter_pending_page`.
void level_challenge_menu_unload(void) {
    s32 index = gui_context_current();
    s32 *state = (s32 *)(challenge_menu_screens_short + index * 0x103C);
    state[2] = 0;
    ui_box_detach(index, 0, challenge_menu_gui_short, 0);
    level_challenge_menu_release();
    if (state[3] != 0) {
        asset_cache_release_handle(state[3]);
        state[3] = 0;
    }
    if (state[4] != 0) {
        asset_cache_release_handle(state[4]);
        state[4] = 0;
    }
    if (state[5] != 0) {
        asset_cache_release_handle(state[5]);
        state[5] = 0;
    }
    ui_menu_enter_pending_page(index);
}
