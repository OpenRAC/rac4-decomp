#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Clears a field of the per-index record in `results_menus_short` and calls two functions with it. */
extern void asset_cache_release_handle(s32);
extern s32 gui_context_current(void);
extern void gui_release_page_root(s32 arg0);
extern u8 results_menus_short[];

/* Releases the screen object in slot 15 and the picture of the current player's results screen. */
void results_menu_release(void) {
    u8 *page;

    page = results_menus_short + gui_context_current() * 0x528;
    gui_release_page_root(0xF);
    asset_cache_release_handle(*(s32 *)(page + 8));
    *(s32 *)(page + 8) = 0;
}
