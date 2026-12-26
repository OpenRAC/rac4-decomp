#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void asset_cache_release_handle(s32 arg0);
extern s32 gui_context_current(void);
extern void gui_release_page_root(s32 arg0);
extern u8 arena_menus_short[];

/* Takes the current owner's 0x534-byte slot of `arena_menus_short`, calls `gui_release_page_root`(0xF), then passes its words at 0x10 and 0x14 to `asset_cache_release_handle` and zeroes them. */
void arena_menu_release_gui(void) {
    u8 *temp_s0;

    temp_s0 = arena_menus_short + gui_context_current() * 0x534;
    gui_release_page_root(0xF);
    asset_cache_release_handle(*(s32 *)(temp_s0 + 0x10));
    *(s32 *)(temp_s0 + 0x10) = 0;
    asset_cache_release_handle(*(s32 *)(temp_s0 + 0x14));
    *(s32 *)(temp_s0 + 0x14) = 0;
}
