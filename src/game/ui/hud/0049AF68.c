#include "common.h"
#include "names/game_data.h"

/* Marks a table slot as in use, bumps the global counter, then dispatches the slot. */
extern u8 D_306DC0[];
extern s32 ui_menu_open_count;
extern void func_0049B018(s32 arg0);

/* Marks a player's menu as open, counts it and calls func_0049B018. */
void func_0049AF68(s32 player) {
    s32 offset;
    u8 *menu;

    offset = player * 0x3C;
    menu = D_306DC0 + offset;

    if (menu[0] == 0) {
        menu[0] = 1;
        ui_menu_open_count++;
        func_0049B018(player);
    }
}
