#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *D_00276860[];

extern u8 *particle_alloc(s32);
extern f32 rand_range(f32, f32);
extern s32 color_from_floats(f32 r, f32 g, f32 b, f32 a);
extern s32 random_next_int(void);

/* Spawns a gray smoke particle of type 0x52 at a position with a velocity; returns it, or 0 when
   none is free. */
u8 *particle_type_52_spawn(u128 *position, u128 *velocity, u8 kind, s32 value)
{
    u8 *particle = particle_alloc(0x52);
    u8 *vars;
    f32 r;

    if (particle != NULL) {
        *(u128 *)(particle + 0x10) = *position;
        vars = particle + 0x20;
        *(u128 *)(particle + 0x20) = *velocity;
        *(s32 *)(particle + 4) = color_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        particle[1] = 0;
        particle[9] = 0x44;
        particle[3] = 0x44;
        r = rand_range(0.0f, 1.0f);
        *(f32 *)(vars + 0x10) = r;
        particle[8] = (s32)(r * 256.0f);
        particle[2] = D_00276860[0][random_next_int() & 7];
        vars[0x18] = kind;
        *(s16 *)(vars + 0x14) = 0;
        *(s16 *)(vars + 0x16) = 0;
        if (kind < 5) {
            *(f32 *)(particle + 0xC) = rand_range(7000.0f, 10000.0f);
            *(s16 *)(particle + 0xA) = 18 - random_next_int() % 15;
        } else {
            *(s16 *)(particle + 0xA) = 18;
            *(f32 *)(particle + 0xC) = 10000.0f;
        }
        *(s32 *)(vars + 0x1C) = value;
    }
    return particle;
}
