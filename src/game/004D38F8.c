#include "common.h"
#include "names/game_data.h"

s32 D_0021FB80 = 0;
extern s32 card_screen_step;

/* Stores its argument in D_0021FB80 and clears `card_screen_step` */
void func_004D38F8(s32 arg0) {
    D_0021FB80 = arg0;
    card_screen_step = 0;
}
