#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void mem_clear_quadword_pairs(void *, s32);
extern s32 level_asset_pointers[];
extern s32 particle_pool;
extern s32 D_0022255C;
extern s32 D_00222560;
extern s32 D_00222564;
extern u8 D_00275EC0[];

/* Reserves a 128 KB region at the allocation position, records its address and clears the
   related counters and table. */
void particle_pool_reserve(s32 *arena_pos) {
    level_asset_pointers[40] = *arena_pos;
    particle_pool = *arena_pos;
    *arena_pos += 0x20000;
    D_00222560 = -1;
    D_0022255C = 0;
    D_00222564 = 0;
    mem_clear_quadword_pairs(D_00275EC0, 0x200);
}
