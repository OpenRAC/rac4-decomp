#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern u32 ui_palette_colors[][4];

/* Returns the color for a row and column, or the default for negative indices. */
u32 ui_palette_get_color(s32 row, s32 column)
{
    if (row < 0 || column < 0) {
        return 0x80000000u;
    }
    return ui_palette_colors[row][column];
}
