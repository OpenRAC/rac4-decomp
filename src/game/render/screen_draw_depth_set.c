#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 screen_draw_depth;

/* Sets the depth, a 24-bit value, at which screen shapes are drawn. */
void screen_draw_depth_set(s32 depth) {
    screen_draw_depth = depth & 0xFFFFFF;
}
