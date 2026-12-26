#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern u32 *ribbon_strip_colors;

/* Fills seven pairs of vertex colors with the given color, with the first and last pairs fully
   transparent. */
void shield_fill_strip_colors(void *unused, u32 color)
{
    s32 i, j;
    u32 clear_color = color & 0xFFFFFF;
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 2; j++) {
            ribbon_strip_colors[i * 2 + j] = (i == 0 || i == 6) ? clear_color : color;
        }
    }
}
