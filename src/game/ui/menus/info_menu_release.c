#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

void asset_cache_release_handle(s32);
s32 gui_context_current(void);
void gui_release_page_root(s32);
extern s32 info_menus_short[];

/* Process multiple fields and call cleanup function */
void info_menu_release(void) {
    s32 *base;
    s32 temp;

    base = (s32 *)((u8 *)&info_menus_short + gui_context_current() * 0x114);

    temp = *(s32 *)((u8 *)base + 0xC);
    if (temp != 0) {
        asset_cache_release_handle(temp);
        *(s32 *)((u8 *)base + 0xC) = 0;
    }

    temp = *(s32 *)((u8 *)base + 0x10);
    if (temp != 0) {
        asset_cache_release_handle(temp);
        *(s32 *)((u8 *)base + 0x10) = 0;
    }

    temp = *(s32 *)((u8 *)base + 0x14);
    if (temp != 0) {
        asset_cache_release_handle(temp);
        *(s32 *)((u8 *)base + 0x14) = 0;
    }

    gui_release_page_root(0xF);
}
