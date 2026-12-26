#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void asset_cache_release_handle(s32 arg0);
extern s32 gui_context_current(void);
extern void gui_release_page_root(s32 arg0);
extern u8 picture_gallery_menus_short[];

// Takes the current owner's entry word at +0xC, if set, frees it through `asset_cache_release_handle` and clears it.
void picture_gallery_menu_release(void) {
    s32 temp_a0;
    u8 *entry;

    entry = picture_gallery_menus_short + gui_context_current() * 0x3AC;
    gui_release_page_root(0xF);
    temp_a0 = *(s32 *)(entry + 0xC);
    if (temp_a0 != 0) {
        asset_cache_release_handle(temp_a0);
        *(s32 *)(entry + 0xC) = 0;
    }
}
