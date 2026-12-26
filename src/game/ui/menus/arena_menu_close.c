#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_play_sound(s32);
extern u8 D_0021F939;
extern u8 arena_menus_short[];

u8 D_0021F8E8 = 0;

/* Process array element and conditionally call function */
void arena_menu_close(s32 arg0) {
    s32 offset;
    s32 *ptr;
    u8 temp;

    offset = arg0 * 0x534;
    ptr = (s32 *)(arena_menus_short + offset);
    *ptr = 2;
    temp = D_0021F8E8;
    if (temp != 0) {
        return;
    }
    if (D_0021F939 != 0) {
        ui_play_sound(8);
    } else {
        ui_play_sound(6);
    }
}
