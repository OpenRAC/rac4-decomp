#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_menu_switch_page(s32 arg0, s32 arg1);
extern void ui_boxes_set_count(s32 param, s32 count);
extern void ui_windows_set_count(s32, s32);
extern char star_map_menus_short[];

/* Clear three gp byte flags, run `ui_windows_set_count` and `ui_boxes_set_count`, set the record at `star_map_menus_short` (byte 8 = 1, word 0xC = 0x1E), then call `ui_menu_switch_page`(0, 0). */
u8 D_0021F93A = 0;
u8 D_0021F939 = 0;
u8 D_0021F938 = 0;

/* Clears the three pending flags, removes player 0's selector and buttons, sets a 30-unit delay
   and the closing state. */
void star_map_finish(void) {
    u8 *menu;

    menu = (u8 *)star_map_menus_short;
    D_0021F93A = 0;
    D_0021F939 = 0;
    D_0021F938 = 0;
    ui_windows_set_count(0, 0);
    ui_boxes_set_count(0, 0);
    *(s32 *)(menu + 0xC) = 0x1E;
    menu[8] = 1;
    ui_menu_switch_page(0, 0);
}
