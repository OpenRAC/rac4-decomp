#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern void ring_effect_spawn(u128, u128, s32, s32, f32, f32, f32, f32, f32, f32);

/* Emits a burst of 12 particles whose color depends on the shot's level byte and its override
   color. */
void straight_shot_particles_spawn(u8 *moby, u128 position, u128 velocity) {
    u8 *vars;

    vars = *(u8 **)(moby + 0xAC);
    if (vars[0x3B] == 0) {
        ring_effect_spawn(position, velocity, 0xC, 0x7F3070FF, 2.0f, 1.0f, 0.7f, 1.01f, 1.1f, 0.991f);
    } else if (*(s32 *)(vars + 0x9C) == 0) {
        ring_effect_spawn(position, velocity, 0xC, 0x7FFF8000, 2.0f, 1.0f, 0.7f, 1.01f, 1.1f, 0.991f);
    } else {
        ring_effect_spawn(position, velocity, 0xC, *(s32 *)(vars + 0x9C), 2.0f, 1.0f, 0.7f, 1.01f, 1.1f, 0.991f);
    }
}
