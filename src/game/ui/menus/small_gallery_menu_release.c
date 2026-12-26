#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void asset_cache_release_handle(s32 arg0);
extern s32 gui_context_current(void);
extern void gui_release_page_root(s32 arg0);
extern u8 small_gallery_menus_short[];

/* Clear the pending value in the slot selected by the current index and release it. */
void small_gallery_menu_release(void) {
    s32 temp_a0;
    u8 *temp_s0;

    temp_s0 = small_gallery_menus_short + gui_context_current() * 0x124;
    gui_release_page_root(0xF);
    temp_a0 = *(s32 *)(temp_s0 + 0x120);
    if (temp_a0 != 0) {
        asset_cache_release_handle(temp_a0);
        *(s32 *)(temp_s0 + 0x120) = 0;
    }
}
