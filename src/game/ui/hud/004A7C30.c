#include "common.h"
#include "names/game_data.h"

extern s32 D_00308108_[];
#define D_00308108 (D_00308108_[0])

/* Returns the byte at 0xB4 of the player's quick select record. */
u8 func_004A7C30(s32 player) {
    u8 *menu = (u8 *)((u32)&quick_select + (player * 0xB8));
    return menu[0xB4];
}
