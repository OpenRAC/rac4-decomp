#include "common.h"
#include "names/resident_data.h"

typedef struct { u8 pad[0x10]; f32 f10; u8 pad2[0x10]; } T3;
extern T3 D_003BD3C8[];
extern s32 game_difficulty;
extern void *func_0053CC58(s32);

/* Returns the health a drone gives its vehicle: half of max health times the difficulty row's
   factor, at least 1. */
s32 func_L01_003D44E0(void *moby) {
    s32 amount;
    void *vehicle = func_0053CC58(*(s16 *)(*(u8 **)(moby + 0xAC) + 2));
    amount = *(f32 *)(vehicle + 0x2EC) * D_003BD3C8[game_difficulty].f10 * 0.5f;
    if (amount <= 0) amount = 1;
    return amount;
}
