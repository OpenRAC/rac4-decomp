#include "common.h"
#include "pal/effect_0041B550.h"
#include "names/pal/levels.h"

typedef struct Moby {
    u8 pad0[0x34];
    u16 f34;
} Moby;

extern void *ring_effect_spawn(PalEffectQuad position, PalEffectQuad direction,
                               s32 count, u32 color, f32, f32, f32, f32, f32, f32);

/* Spawns two effects at position along direction and sets flag 0x800 on each. */
void ground_wave_rings_spawn(PalEffectQuad position, PalEffectQuad direction)
{
    Moby *effect;

    effect = ring_effect_spawn(position, direction, 15, 0x80061827U, 2.0f, 2.0f,
                               3.0f, 1.0f, 1.09f, 1.01f);
    if (effect != NULL) {
        effect->f34 |= 0x800;
    }
    effect = ring_effect_spawn(position, direction, 25, 0x7F20557FU, 2.0f, 1.2f,
                               5.0f, 1.0f, 1.025f, 1.015f);
    if (effect != NULL) {
        effect->f34 |= 0x800;
    }
}
