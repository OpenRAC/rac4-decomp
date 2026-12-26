/* cflags: -O2 -G8 -Wuninitialized */
#include "pal/effect_0041B550.h"
#include "names/pal/levels.h"

extern void *ring_effect_spawn(PalEffectQuad position, PalEffectQuad direction,
                               s32 count, u32 color, f32, f32, f32, f32, f32, f32);

/* Spawns a ring effect of 25 units at the given place and orientation with fixed color and
   sizes. */
void ground_blast_spawn_ring(PalEffectQuad position, PalEffectQuad direction)
{
    ring_effect_spawn(position, direction, 25, 0x80061827U, 2.0f, 2.0f,
                       3.0f, 1.0f, 1.09f, 1.01f);
}

static inline void spawn_effect_preset(PalEffectQuad position, PalEffectQuad direction, u32 color)
{
    ring_effect_spawn(position, direction, 12, color, 2.0f, 1.0f,
                       0.7f, 1.01f, 1.1f, 0.991f);
}

/* Spawns the ring of a shot's impact at a point with a turn, using a fixed color and fixed
   growth values. */
void shot_impact_ring_spawn(PalEffectQuad position, PalEffectQuad direction)
{
    spawn_effect_preset(position, direction, 0x7F3070FF);
}

/* Calls a shared routine with a0 and a1 and fixed constants: count 12, color 0x7F061827 and six
   scale factors. */
void surface_mark_spawn_ring(PalEffectQuad position, PalEffectQuad direction)
{
    spawn_effect_preset(position, direction, 0x7F061827);
}
