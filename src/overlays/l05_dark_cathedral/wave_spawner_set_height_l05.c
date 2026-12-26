/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct SpawnerVars {
    u8 pad0[0x10];
    f32 progress;
    f32 base_z;
} SpawnerVars;

typedef struct SpawnerMoby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    SpawnerVars *vars;
} SpawnerMoby;

extern f32 math_ease_cosine(f32 value);

/* Sets the z of the object's f10 vector to fAC->f14 - 6 * `math_ease_cosine`(fAC->f10). */
void wave_spawner_set_height_l05(SpawnerMoby *spawner) {
    SpawnerVars *vars = spawner->vars;
    vu0_q position;
    vu0_q zv;
    f32 z;

    z = vars->base_z + math_ease_cosine(vars->progress) * -6.0f;
    position = spawner->position;
    /* qmtc2 takes a 64-bit GPR: widen the bits of z to 64 bits. */
    __asm__("qmtc2.ni %2, %1\n\tvaddx.z %0, $vf0, %1x"
            : "+j"(position), "=&j"(zv)
            : "r"((s64)*(s32 *)&z));
    spawner->position = position;
}
