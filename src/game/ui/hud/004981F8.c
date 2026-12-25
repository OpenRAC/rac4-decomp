/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00498100();
s32 func_00498120(s32);
s32 func_00498158(s32, s32);
s32 local_hero_get(s32);
s32 func_00522868(s32, s32);

/* When the player's byte at 0x1C is clear, the value differs from the current one and
   func_00498158 allows it, passes it to func_00522868 for the hero and returns 1. */
s32 func_004981F8(s32 player, s32 value) {
    if (func_00498100() == 0) {
        if ((value != func_00498120(player)) && (func_00498158(player, value) != 0)) {
            func_00522868(local_hero_get(player), value);
            return 1;
        }
        return 0;
    }
    return 0;
}
