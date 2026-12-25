#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern f32 screen_fade_amount;

/* Sets the screen fade amount. */
void screen_fade_set(f32 amount) {
    screen_fade_amount = amount;
}
