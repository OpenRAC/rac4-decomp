#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void mem_clear_quadword_pairs(void *, s32);
extern void anim_cache_release(void);
extern u8 anim_layer_pool_short[];
extern u8 anim_layer_used_flags_short[];

// Release an entry of the 0x20-byte table at `anim_layer_pool_short`: run `anim_cache_release` when
// bit 2 of its +0x15 byte is set, clear its `anim_layer_used_flags_short` flag and pass the entry
// (0x20 bytes) to `mem_clear_quadword_pairs`.
void anim_layer_free(u8 *layer) {
    if (layer[0x15] & 4) anim_cache_release();
    anim_layer_used_flags_short[((s32)(layer - anim_layer_pool_short)) >> 5] = 0;
    mem_clear_quadword_pairs(layer, 0x20);
}
