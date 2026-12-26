/* cflags: -mno-split-addresses -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"

extern vu0_q zero_vector[];
extern void explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void shard_burst_spawn(void *, vu0_q, f32, s32, s32, vu0_q, f32, f32, f32, s32, void *, s32);

/* Sets off an explosion at a place, with the given sizes, and throws pieces around it when asked. */
void explosion_spawn_with_shards(void *owner, vu0_q origin, vu0_q facing, f32 speed, f32 size, s32 width, s32 height, s32 pieces, f32 radius, vu0_q from, s32 count, f32 low, f32 high) {
    if (!vu0_moved(facing, zero_vector[0], vu0_const_x(0))) {
        vector_limit_length(facing, speed * (1.0f / 60.0f));
    }
    if (pieces) {
        shard_burst_spawn(owner, origin, radius, count, 1, from, 3.0f, low, high, 0x50404040, 0, 180);
    }
    explosion_spawn(origin, 0, 10, 5, 10, 20, 0, 0, size, 0.0f, 0.0f, 2.0f, 0, 0, (s16)width, (s16)height, 0, 0, 0x80800, 0,
                  0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0, 0, 0,
                  facing);
}
