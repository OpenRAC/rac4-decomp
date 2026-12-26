#include "common.h"
#include "pal/effect_0041B550.h"
#include "names/pal/levels.h"

extern void *ring_effect_spawn(PalEffectQuad position, PalEffectQuad direction,
                               s32 count, u32 color, f32, f32, f32, f32, f32, f32);

/* Call `ring_effect_spawn` twice with the same position and direction and two constant presets. */
void ring_effect_spawn_pair(PalEffectQuad position, PalEffectQuad direction)
{
    ring_effect_spawn(position, direction, 25, 0x80061827U, 2.0f, 2.0f,
                       3.0f, 1.0f, 1.09f, 1.01f);
    ring_effect_spawn(position, direction, 40, 0x7F20557FU, 2.0f, 1.2f,
                       5.0f, 1.0f, 1.025f, 1.015f);
}
