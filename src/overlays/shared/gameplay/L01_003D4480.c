#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct { u8 pad[0x10]; f32 f10; u8 pad2[0x10]; } T3;
extern T3 D_003BD3C8[];
extern s32 game_difficulty;
extern void *local_hero_get(s32);

/* Returns the health a drone gives the player: max health times the difficulty row's factor, at
   least 1. */
s32 func_L01_003D4480(void *moby) {
    s32 amount;
    void *hero = local_hero_get(**(s16 **)(moby + 0xAC));
    amount = *(f32 *)(hero + 0x2F24) * D_003BD3C8[game_difficulty].f10;
    if (amount <= 0) amount = 1;
    return amount;
}
