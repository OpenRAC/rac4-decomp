#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 screen_draw_depth;

/* Sets the screen drawing depth back to the maximum, 0xFFFFFF. */
void screen_draw_depth_reset(void) {
    screen_draw_depth = 0xFFFFFF;
}
