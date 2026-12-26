#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void asset_cache_release_handle(s32 arg0);
extern s32 gui_context_current(void);
extern void gui_release_page_root(s32 arg0);
extern u8 challenge_menus_short[];

// Clears the two pending handles (+0xB20, +0xB28) of the 0xB30-byte entry chosen by `gui_context_current`, releasing each through `asset_cache_release_handle`.
void challenge_menu_release_images(void) {
    u8 *s0;
    s32 a;

    s0 = challenge_menus_short + gui_context_current() * 0xB30;
    gui_release_page_root(0xF);
    a = *(s32 *)(s0 + 0xB20);
    if (a != 0) {
        asset_cache_release_handle(a);
        *(s32 *)(s0 + 0xB20) = 0;
    }
    a = *(s32 *)(s0 + 0xB28);
    if (a != 0) {
        asset_cache_release_handle(a);
        *(s32 *)(s0 + 0xB28) = 0;
    }
}
