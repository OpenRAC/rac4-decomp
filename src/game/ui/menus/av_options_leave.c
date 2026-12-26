#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 av_options_page_short;
extern s32 av_options_states_short[];
extern void asset_cache_release_handle(s32);
extern void ui_menu_enter_pending_page(s32);
extern void ui_box_detach(s32, s32, s32, s32);
extern void av_options_release(void);
extern s32 gui_context_current(void);

// Tear down the entry for the current owner (`gui_context_current`): reset its +8 word,
// run `ui_box_detach` with the key `av_options_page_short`, run `av_options_release`, release
// (`asset_cache_release_handle`) and clear its handles at +0xC, +8 and +0x10, then run
// `ui_menu_enter_pending_page`.
void av_options_leave(void) {
    s32 handle_a;
    s32 handle_b;
    s32 handle_c;
    s32 index = gui_context_current();
    u8 *entry = (u8 *)av_options_states_short + (index * 0x14);
    ui_box_detach(index, 0, av_options_page_short, 0);
    av_options_release();
    handle_a = *(s32 *)(entry + 0xC);
    if (handle_a != 0) {
        asset_cache_release_handle(handle_a);
        *(s32 *)(entry + 0xC) = 0;
    }
    handle_b = *(s32 *)(entry + 0x8);
    if (handle_b != 0) {
        asset_cache_release_handle(handle_b);
        *(s32 *)(entry + 0x8) = 0;
    }
    handle_c = *(s32 *)(entry + 0x10);
    if (handle_c != 0) {
        asset_cache_release_handle(handle_c);
        *(s32 *)(entry + 0x10) = 0;
    }
    ui_menu_enter_pending_page(index);
}
