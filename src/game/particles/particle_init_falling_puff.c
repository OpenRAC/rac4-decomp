/* cflags: @stackargs @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/game.h"

typedef struct Particle Particle;

typedef struct {
    f32 velocity_x;
    f32 velocity_y;
    f32 velocity_z;
    f32 gravity;
    f32 size_step;
    u8 alpha_step;
    u8 spin;
    u8 pad16[6];
    void (*update)(Particle *);
} Motion;

struct Particle {
    u8 type;
    u8 flags;
    u8 texture;
    u8 blend_mode;
    s32 color;
    u8 angle;
    u8 f9;
    s16 life;
    f32 size;
    vu0_q position;
    Motion f20;
};

extern s32 rand_below(s32);
extern void particle_update_falling_smoke(Particle *);
extern u8 *D_00270A9C[];

Particle *particle_init_falling_puff(Particle *particle, vu0_q *position, vu0_q *velocity, s32 life, s32 color, s32 spin, s32 start_alpha,
                        s32 end_alpha, s32 texture, f32 start_size, f32 end_size, f32 gravity) STACK_ARGS;

/* Sets up a puff of smoke: its place and way, and the steps in which its size and alpha change over its life. */
Particle *particle_init_falling_puff(Particle *particle, vu0_q *position, vu0_q *velocity, s32 life, s32 color, s32 spin, s32 start_alpha,
                        s32 end_alpha, s32 texture, f32 start_size, f32 end_size, f32 gravity) {
    if (particle != 0) {
        Motion *motion;
        vu0_q way;
        vu0_q place = *position;

        particle->position = place;
        particle->color = (start_alpha << 24) | (color & 0xFFFFFF);
        particle->f9 = 0x44;
        particle->blend_mode = 0x48;
        particle->flags = 0;
        particle->size = start_size;
        particle->angle = rand_below(0xFF);
        particle->texture = D_00270A9C[0][texture];
        particle->life = life;
        motion = &particle->f20;
        way = *velocity;
        motion->velocity_x = vec_x(way);
        motion->velocity_y = vec_y(way);
        motion->velocity_z = vec_z(way);
        motion->gravity = gravity;
        motion->spin = spin;
        motion->size_step = (end_size - start_size) / life;
        motion->alpha_step = (end_alpha - start_alpha) / life;
        motion->update = particle_update_falling_smoke;
    }
    return particle;
}
