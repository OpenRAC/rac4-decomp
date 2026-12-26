#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void asset_cache_release_handle(s32 arg0);
extern s32 gui_context_current(void);
extern void gui_release_page_root(s32 arg0);
extern s32 model_viewer_menus_short_view[];
#define D_322FC8 (D_322FC8_[0])

// Cleanup function for indexed array element
void model_viewer_menu_release_gui(void) {
    s32 s0;
    s32 a0;
    s32 *ptr;

    s0 = gui_context_current() * 0x168;
    ptr = (s32 *)((u32)&model_viewer_menus_short + s0);
    gui_release_page_root(0xF);

    a0 = ptr[0x158 / 4];
    if (a0 == 0) {
        a0 = ptr[0x154 / 4];
    } else {
        asset_cache_release_handle(a0);
        ptr[0x158 / 4] = 0;
        a0 = ptr[0x154 / 4];
    }

    if (a0 == 0) {
        a0 = ptr[0x150 / 4];
    } else {
        asset_cache_release_handle(a0);
        ptr[0x154 / 4] = 0;
        a0 = ptr[0x150 / 4];
    }

    if (a0 != 0) {
        asset_cache_release_handle(a0);
        ptr[0x150 / 4] = 0;
    }
}
