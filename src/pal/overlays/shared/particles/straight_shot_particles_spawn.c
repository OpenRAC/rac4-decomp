#include "common.h"
#include "pal/effect_0041B550.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x3B];
    u8 f3B;
    u8 pad3C[0x60];
    u32 f9C;
} Type1;

typedef struct {
    u8 pad00[0xAC];
    Type1 *fAC;
} Type2;

extern void *ring_effect_spawn(PalEffectQuad position, PalEffectQuad direction,
                               s32 count, u32 color, f32, f32, f32, f32, f32, f32);

static inline void spawn_effect_preset(PalEffectQuad position, PalEffectQuad direction, u32 color)
{
    ring_effect_spawn(position, direction, 12, color, 2.0f, 1.0f,
                       0.7f, 1.01f, 1.1f, 0.991f);
}

/* Emits a burst of 12 particles whose color depends on the shot's level byte and its override
   color. */
void straight_shot_particles_spawn(Type2 *object, PalEffectQuad position, PalEffectQuad direction)
{
    Type1 *data = object->fAC;

    if (data->f3B == 0) {
        spawn_effect_preset(position, direction, 0x7F3070FF);
    } else if (data->f9C == 0) {
        spawn_effect_preset(position, direction, 0x7FFF8000);
    } else {
        spawn_effect_preset(position, direction, data->f9C);
    }
}
