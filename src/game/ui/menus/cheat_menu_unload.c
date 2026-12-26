#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 cheat_menu_widgets_short;
extern u8 cheat_menu_screens_short[];
s32 func_00436C58(s32);
void asset_cache_release_handle(s32);
void ui_menu_enter_pending_page(s32);
void ui_box_detach(s32, s32, s32, s32);
void cheat_menu_release(void);
s32 gui_context_current(void);

// Tear down the entry for the current owner (`gui_context_current`, `cheat_menu_screens_short` with 0x1A4
// bytes each): reset its +8 word, run `ui_box_detach` with the key `cheat_menu_widgets_short` and
// `cheat_menu_release`, release (`asset_cache_release_handle`) and clear its handles at +0xC, +0x10
// and +0x14, run func_00436C58 (0) and `ui_menu_enter_pending_page`.
void cheat_menu_unload(void) {
    s32 owner = gui_context_current();
    u8 *entry = cheat_menu_screens_short + owner * 0x1A4;
    *(s32 *)(entry + 8) = 0;
    ui_box_detach(owner, 0, cheat_menu_widgets_short, 0);
    cheat_menu_release();
    if (*(s32 *)(entry + 0xC) != 0) { asset_cache_release_handle(*(s32 *)(entry + 0xC)); *(s32 *)(entry + 0xC) = 0; }
    if (*(s32 *)(entry + 0x10) != 0) { asset_cache_release_handle(*(s32 *)(entry + 0x10)); *(s32 *)(entry + 0x10) = 0; }
    if (*(s32 *)(entry + 0x14) != 0) { asset_cache_release_handle(*(s32 *)(entry + 0x14)); *(s32 *)(entry + 0x14) = 0; }
    func_00436C58(0);
    ui_menu_enter_pending_page(owner);
}
