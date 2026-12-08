#include "game_mode_queries.h"

extern void *func_00510BE8(s32 player);

/* Returns the mode word of the selected player, with a fallback when it is zero. */
s32 func_00498120(s32 player)
{
    s32 mode;
    u8 *record;

    record = func_00510BE8(player);
    mode = *(s32 *)(record + 0x2674);
    if (mode == 0) {
        mode = *(s32 *)(record + 0x268C);
    }
    return mode;
}
