#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u128 q;
    s32 mode;
    s32 f14;
    f32 start_height;
    f32 f1C;
} GraySpeckVars;

typedef struct {
    u8 f0;
    u8 f1;
    u8 texture;
    u8 f3;
    s32 color;
    u8 f8;
    u8 f9;
    u8 life;
    u8 fB;
    f32 size;
    union {
        u128 q;
        f32 f[4];
    } position;
    GraySpeckVars vars;
} Particle;

extern f32 rand_range(f32 a0, f32 a1);
extern void *particle_alloc(s32);
extern u8 *gray_speck_particle_textures[];

/* Allocates a gray particle of type 0x23 with a random size and stores its velocity, two mode
   values and its starting height (0 when the first mode is 2). Returns it, or 0. */
Particle *particle_spawn_gray_speck(u128 *position, u128 *velocity, s32 a2, s32 a3) {
    Particle *particle = particle_alloc(0x23);
    if (particle != 0) {
        GraySpeckVars *vars;
        particle->position.q = *position;
        particle->f1 = 0;
        vars = &particle->vars;
        particle->color = 0x80808080;
        particle->f9 = 0x12;
        particle->f3 = 0x44;
        particle->size = rand_range(10500.0f, 16800.0f);
        particle->texture = *gray_speck_particle_textures[0];
        vars->q = *velocity;
        vars->f14 = a3;
        vars->mode = a2;
        vars->start_height = particle->position.f[2];
        if (a2 == 2) {
            vars->start_height = 0.0f;
        }
        vars->f1C = rand_range(0.0029166667f, 0.005f);
    }
    return particle;
}
