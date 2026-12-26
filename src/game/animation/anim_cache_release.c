#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 anim_cache_blocks_short[];

/* Frees the pose cache block that a layer holds. */
void anim_cache_release(u8 *layer) {
    s32 i = *(s16 *)(layer + 0xE);
    u8 *p = (u8 *)(i * 8 + (u32)anim_cache_blocks_short);
    p[4] = 0;
}
