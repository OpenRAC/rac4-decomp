#include "common.h"
#include "names/game.h"

extern u8 D_26AFC0[];

/* Frees the pose cache block that a layer holds. */
void anim_cache_release(u8 *layer) {
    s32 i = *(s16 *)(layer + 0xE);
    u8 *p = (u8 *)(i * 8 + (u32)D_26AFC0);
    p[4] = 0;
}
