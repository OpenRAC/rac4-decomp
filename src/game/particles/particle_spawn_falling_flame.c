/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

struct Particle;

typedef struct {
    f32 velocity[3];
    f32 gravity;
    f32 growth;
    u8 pad14;
    u8 spin;
    s16 fade;
    f32 alpha;
    void (*update)(struct Particle *);
} Vars;

typedef struct Particle {
    u8 type;
    u8 blend;
    u8 texture;
    u8 render;
    s32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern u8 *falling_flame_particle_textures[];
extern Particle *particle_alloc(s32);
extern s32 rand_below(s32);
extern void particle_update_flame(Particle *);

/* FAKEMATCH: the disc saves $s3, which holds the absolute value of life, with sq. The value is a 32-bit variable, and GCC
 * saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
Particle *particle_spawn_falling_flame(vu0_q *position, vu0_q *velocity, s32 life, s32 color, s32 spin, s32 alpha, s32 end_alpha,
                        f32 size, f32 end_size, f32 gravity, s32 carry) __attribute__((register_precision(s3, 128)));

/* Spawns a flame particle that goes from one size and alpha to another over its life while it falls by gravity. */
Particle *particle_spawn_falling_flame(vu0_q *position, vu0_q *velocity, s32 life, s32 color, s32 spin, s32 alpha, s32 end_alpha,
                        f32 size, f32 end_size, f32 gravity, s32 carry) {
    Particle *p = particle_alloc(0x55);

    if (p != 0) {
        Vars *vars;
        f32 fade;
        f32 frames;

        p->position = *position;
        p->position = vu0_set_w(p->position, vu0_w_float(carry));
        p->color = (alpha << 24) | color;
        p->kind = 0x44;
        p->render = 0x48;
        p->blend = 0;
        p->size = size;
        p->angle = rand_below(0xFF);
        p->texture = *falling_flame_particle_textures[0];
        frames = life;
        fade = (f32)(end_alpha - alpha) / frames * 0.05f;
        vars = &p->vars;
        vec_unpack(vars->velocity, *velocity);
        vars->gravity = gravity;
        vars->spin = spin;
        fade = fade > 1.0f ? 1.0f : fade;
        vars->alpha = alpha;
        vars->fade = fade * 32767.0f;
        vars->growth = (end_size - size) / frames;
        p->life = abs_asm(life);
        vars->update = particle_update_flame;
    }
    return p;
}
