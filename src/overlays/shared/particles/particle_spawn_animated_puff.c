/* cflags: @divpad */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int q128 __attribute__((mode(TI)));

extern u8 *func_L00_00607800(s32);
extern u8 *animated_puff_particle_texture[];

// Allocate a kind-8 packet and fill it with two vectors, ids and a per-step rate.
void particle_spawn_animated_puff(q128 *position, q128 *velocity, s32 arg2, s32 arg3, s32 lifetime, f32 arg5) {
    u8 *particle;
    u8 *q;

    if (lifetime == 0) {
        return;
    }
    particle = func_L00_00607800(8);
    if (particle == 0) {
        return;
    }
    *(q128 *)(particle + 0x10) = *position;
    particle[9] = 0xA4;
    particle[3] = 0x48;
    *(s32 *)(particle + 4) = arg2;
    particle[1] = 0;
    *(s32 *)(particle + 0xC) = 0;
    particle[8] = 0;
    particle[2] = *animated_puff_particle_texture[0];
    q = particle + 0x20;
    *(q128 *)q = *velocity;
    *(s16 *)(particle + 0xA) = lifetime;
    *(f32 *)(q + 0x1C) = arg5 / lifetime;
    *(s32 *)(q + 0x10) = arg2;
    *(s32 *)(q + 0x18) = lifetime;
    *(s32 *)(q + 0x14) = arg3;
}
