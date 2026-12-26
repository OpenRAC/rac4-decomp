#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void asset_cache_release_handle(s32);
extern void ui_menu_enter_pending_page(s32);
extern void ui_box_detach(s32, s32, s32, s32);
extern void help_log_release(void);
extern s32 gui_context_current(void);
extern s32 help_log_gui_short;
extern u8 help_log_screens_short[];

// Tear down the entry for the current owner (`gui_context_current`): reset its +8 word,
// run `ui_box_detach` with the key `help_log_gui_short`, run `help_log_release`, release
// (`asset_cache_release_handle`) and clear its handles at +0xC and +0x10, then run
// `ui_menu_enter_pending_page`.
void help_log_unload(void) {
    s32 index = gui_context_current();
    u8 *entry = help_log_screens_short + index * 0x9E0;
    *(s32 *)(entry + 8) = 0;
    ui_box_detach(index, 0, help_log_gui_short, 0);
    help_log_release();
    if (*(s32 *)(entry + 0xC) != 0) {
        asset_cache_release_handle(*(s32 *)(entry + 0xC));
        *(s32 *)(entry + 0xC) = 0;
    }
    if (*(s32 *)(entry + 0x10) != 0) {
        asset_cache_release_handle(*(s32 *)(entry + 0x10));
        *(s32 *)(entry + 0x10) = 0;
    }
    ui_menu_enter_pending_page(index);
}
