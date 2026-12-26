#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 in_use;
    u8 pad1[7];
    s32 block_count;
    u8 fC;
    u8 padD[3];
} CacheBlockSlot;

extern s32 game_state;
extern CacheBlockSlot sound_cache_blocks_short[];

// Picks the free slot (of 32) with the smallest f8 that holds the blocks needed for size, marks it used and returns it.
CacheBlockSlot *asset_buffer_alloc(s32 size, s32 flag) {
    s32 n = (size - 1) / 0x4C00 + 1;
    CacheBlockSlot *best = 0;
    s32 mode = game_state;
    s32 i;

    for (i = 0; i < 32; i++) {
        if (sound_cache_blocks_short[i].in_use != 0) {
            continue;
        }
        if (sound_cache_blocks_short[i].block_count < n) {
            continue;
        }
        if ((mode != 3 || flag == 0) && sound_cache_blocks_short[i].fC != 0) {
            continue;
        }
        if (best == 0 || sound_cache_blocks_short[i].block_count < best->block_count) {
            best = &sound_cache_blocks_short[i];
        }
    }
    if (best != 0) {
        best->in_use = 1;
    }
    return best;
}
