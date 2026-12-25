#include "common.h"
#include "names/resident_data.h"

extern s32 game_state;

s32 func_00497458(s32, s32);

/* Returns 1 when `game_state` is 0 and the player may use the menu, else 0. */
s64 func_0049A3A8(s32 player) {
    s64 ret = 0;
    s32 t;

    if (game_state == 0) {
        ret = (t = func_00497458(player, 0) != 0);
    }
    return ret;
}
