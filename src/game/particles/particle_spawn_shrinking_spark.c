/* cflags: @stackargs @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    f32 start_size;
    f32 end_size;
    s16 total_life;
    u8 fA;
    u8 alpha;
    f32 velocity[3];
    s32 f18;
    s16 f1C;
    s16 f1E;
} Motion;

typedef struct {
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
} Particle;

extern Particle *particle_alloc(s32);
extern s32 rand_below(s32);
extern u8 *D_00270A88[];
extern vu0_q camera_position;

Particle *particle_spawn_shrinking_spark(vu0_q *pos, s32 life, s32 color, s32 mode, f32 start_size, f32 end_size, s32 kind, vu0_q *velocity,
                        s32 f18, s32 texture, s16 f1E, s32 range) STACK_ARGS;

/* Spawns a spark at pos (range in its w lane) that shrinks from start_size to end_size and starts a little nearer to the camera; returns it, or 0. */
Particle *particle_spawn_shrinking_spark(vu0_q *pos, s32 life, s32 color, s32 mode, f32 start_size, f32 end_size, s32 kind, vu0_q *velocity,
                        s32 f18, s32 texture, s16 f1E, s32 range) {
    Particle *particle = particle_alloc(0x5C);

    if (particle != 0) {
        Motion *motion;
        f32 *speed;
        vu0_q heading, offset;

        particle->position = *pos;
        particle->position = vu0_set_w(particle->position, vu0_w_float((f32)range));
        motion = &particle->f20;
        particle->blend_mode = 0x48;
        particle->f9 = 0x20;
        particle->color = color;
        particle->flags = 0;
        particle->texture = D_00270A88[0][texture];
        particle->size = start_size * 210000.0f;
        particle->life = life;
        if (mode == 0) {
            particle->angle = 0x40;
        } else if (mode == 1) {
            particle->angle = 0x5A;
        } else if (mode == 2) {
            particle->angle = rand_below(0xFF);
        }
        motion->start_size = particle->size;
        motion->end_size = end_size * 210000.0f;
        motion->total_life = life;
        motion->fA = kind;
        motion->alpha = color >> 24;
        motion->f18 = f18;
        motion->f1E = f1E;
        heading = *velocity;
        speed = motion->velocity;
        speed[0] = vec_x(heading);
        speed[1] = vec_y(heading);
        speed[2] = vec_z(heading);
        offset = vu0_resize_own(vu0_sub_xyz(camera_position, particle->position), 0.9f);
        particle->position = vu0_add_xyz(particle->position, offset);
    }
    return particle;
}
