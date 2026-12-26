#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 picture_list_gui_short;
extern u8 picture_list_screens_short[];
extern void asset_cache_release_handle(s32);
extern void ui_menu_enter_pending_page(s32);
extern void ui_box_detach(s32, s32, s32, s32);
extern void picture_list_release(void);
extern s32 gui_context_current(void);

// Tear down the entry for the current owner (`gui_context_current`): reset its +8 word,
// run `ui_box_detach` with the key `picture_list_gui_short`, run `picture_list_release`, release
// (`asset_cache_release_handle`) and clear its handles at +0xC, +0x10 and +0x14, then run
// `ui_menu_enter_pending_page`.
void picture_list_shutdown(void) {
    s32 handle_a;
    s32 handle_b;
    s32 handle_c;
    s32 index = gui_context_current();
    u8 *entry = picture_list_screens_short + (index * 0x15C);
    *(s32 *)(entry + 8) = 0;
    ui_box_detach(index, 0, picture_list_gui_short, 0);
    picture_list_release();
    handle_a = *(s32 *)(entry + 0xC);
    if (handle_a != 0) {
        asset_cache_release_handle(handle_a);
        *(s32 *)(entry + 0xC) = 0;
    }
    handle_b = *(s32 *)(entry + 0x10);
    if (handle_b != 0) {
        asset_cache_release_handle(handle_b);
        *(s32 *)(entry + 0x10) = 0;
    }
    handle_c = *(s32 *)(entry + 0x14);
    if (handle_c != 0) {
        asset_cache_release_handle(handle_c);
        *(s32 *)(entry + 0x14) = 0;
    }
    ui_menu_enter_pending_page(index);
}
