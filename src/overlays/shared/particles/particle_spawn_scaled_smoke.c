/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division -mvu0-use-vf0-vf2 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L01_00469210 (src/levels/shared/L01_00465878.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 type;                       /* 0x00 */
    s8 flags;                      /* 0x01 */
    u8 texture;                    /* 0x02 */
    u8 render;                     /* 0x03 */
    u32 rgba;                      /* 0x04 */
    u8 spin;                       /* 0x08 */
    u8 render2;                    /* 0x09 */
    s16 life;                      /* 0x0A */
    f32 size;                      /* 0x0C */
    vu0_q position;                /* 0x10 */
} SmokeParticle;
typedef struct {
    vu0_q velocity;                /* 0x20 */
    f32 phase;                     /* 0x30 */
    s16 t34;                       /* 0x34 */
    s16 t36;                       /* 0x36 */
    u8 kind;                       /* 0x38 */
    u8 scale;                      /* 0x39 */
    u8 pad3A[2];
    s32 value;                     /* 0x3C */
} ScaledSmokeVars;
extern u8 *particle_texture_tables[];
extern u8 *particle_alloc(s32);
extern u32 color_from_floats(f32, f32, f32, f32);
extern f32 rand_angle(void);
extern u8 random_next_int(void);
extern f32 rand_range(f32, f32);

/* Spawns a gray smoke particle of type 0x28 at a position with a velocity, sized by a scale byte
   in 1/32; returns it, or 0 when none is free. */
u8 *particle_spawn_scaled_smoke(vu0_q *position, vu0_q *velocity, u8 type, s32 value, u8 size, s32 render) {
    SmokeParticle *particle = (SmokeParticle *)particle_alloc(0x28);
    ScaledSmokeVars *vars;
    if (particle) {
        particle->position = *position;
        vars = (ScaledSmokeVars *)((u8 *)particle + 0x20);
        vars->velocity = *velocity;
        particle->rgba = color_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        particle->flags = 0;
        particle->render2 = ((render >> 5) << 4) + 4;
        particle->render = 0x44;
        vars->phase = rand_angle();
        particle->spin = (s32)(vars->phase * 256.0f);
        particle->texture = particle_texture_tables[0][random_next_int() & 7];
        vars->scale = size;
        vars->kind = type;
        vars->t34 = 0;
        vars->t36 = 0;
        if (type < 5) {
            particle->size = rand_range((vars->scale * 0.03125f) * 21000.0f, (vars->scale * 0.03125f) * 30000.0f);
            particle->life = 18 - ((s32 (*)(void))random_next_int)() % 15;
        } else {
            particle->size = (vars->scale * 0.03125f) * 30000.0f;
            particle->life = 18;
        }
        vars->value = value;
    }
    return (u8 *)particle;
}
