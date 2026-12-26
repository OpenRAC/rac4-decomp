#include "common.h"
#include "names/levels.h"

extern void ring_effect_spawn(s32, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Spawns the ring of a shot's impact at a point with a turn, using a fixed color and fixed
   growth values. */
void shot_impact_ring_spawn(s32 position, s32 turn) {
    ring_effect_spawn(position, turn, 12, 0x7F3070FF, 2.0f, 1.0f, 0.7f, 1.01f, 1.1f, 0.991f);
}
