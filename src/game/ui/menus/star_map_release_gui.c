#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void asset_cache_release_handle(s32 arg0);
extern s32 gui_context_current(void);
extern void gui_release_page_root(s32 arg0);
extern u8 star_map_menus_short[];

/* Picks the entry at `star_map_menus_short` by `gui_context_current` index, releases four of its words through `asset_cache_release_handle` and zeroes them */
void star_map_release_gui(void) {
    u8 *temp_s0;

    temp_s0 = (u8 *)((gui_context_current() * 0x258) + star_map_menus_short);
    gui_release_page_root(0xF);
    asset_cache_release_handle(*(s32 *)(temp_s0 + 0x14));
    *(s32 *)(temp_s0 + 0x14) = 0;
    asset_cache_release_handle(*(s32 *)(temp_s0 + 0x18));
    *(s32 *)(temp_s0 + 0x18) = 0;
    asset_cache_release_handle(*(s32 *)(temp_s0 + 0x1C));
    *(s32 *)(temp_s0 + 0x1C) = 0;
    asset_cache_release_handle(*(s32 *)(temp_s0 + 0x20));
    *(s32 *)(temp_s0 + 0x20) = 0;
}
