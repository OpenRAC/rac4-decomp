#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_play_sound(s32);

s32 star_map_menus_short[64];
u8 D_0021F939 = 0;
u8 D_0021F93B = 0;

/* Sets the state word of player slot arg0 in table `star_map_menus_short` to 2 and reports error 6 when both debug flags are clear. */
void destination_menu_close(s32 arg0) {
    s32 *p = (s32 *)((arg0 * 0x258) + (s32)&star_map_menus_short[0]);
    p[0] = 2;
    if (D_0021F939 == 0) {
        if (D_0021F93B == 0) {
            ui_play_sound(6);
        }
    }
}
