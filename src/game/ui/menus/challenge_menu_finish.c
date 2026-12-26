#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_menu_switch_page(s32, s32);
extern void ui_boxes_set_count(s32 param, s32 count);
extern void ui_windows_set_count(s32, s32);
extern u8 challenge_menus_short[];

/* Reset the block at `challenge_menus_short`: clear the two calls with zero arguments, set the flag byte at +0xC to 1 and the word at +0x8 to 0x1E, then call `ui_menu_switch_page` with zeros. */
void challenge_menu_finish(void) {
    u8 *blk;

    blk = challenge_menus_short;
    ui_windows_set_count(0, 0);
    ui_boxes_set_count(0, 0);
    *(s32 *)(blk + 0x8) = 0x1E;
    blk[0xC] = 1;
    ui_menu_switch_page(0, 0);
}
