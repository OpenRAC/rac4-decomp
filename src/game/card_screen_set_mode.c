#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 card_screen_mode = 0;
extern s32 card_screen_step;

/* Stores its argument in `card_screen_mode` and clears `card_screen_step` */
void card_screen_set_mode(s32 arg0) {
    card_screen_mode = arg0;
    card_screen_step = 0;
}
