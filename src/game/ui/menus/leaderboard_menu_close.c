#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_play_sound(s32);
extern u8 leaderboard_menus_short[];

static u8 D_21FC11 = 0;

/* Marks an owner slot in the actor table as taken and asks the game to rebuild the roster when the request flag is clear */
void leaderboard_menu_close(s32 arg0) {
    u8 *root;
    u8 temp_a1;

    temp_a1 = D_21FC11;
    root = arg0 * 0x528 + leaderboard_menus_short;
    *(s32 *)root = 1;
    if (temp_a1 == 0) {
        ui_play_sound(6);
    }
}
