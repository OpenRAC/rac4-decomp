#include "common.h"
#include "names/levels.h"
extern void ring_effect_spawn(s32, s32, s32, s32, f32, f32, f32, f32, f32, f32);
/* Spawns a ring effect of 25 units at the given place and orientation with fixed color and
   sizes. */
void ground_blast_spawn_ring(s32 pos, s32 rotation) {
    ring_effect_spawn(pos, rotation, 25, 0x80061827, 2.0f, 2.0f, 3.0f, 1.0f, 1.09f, 1.01f);
}
