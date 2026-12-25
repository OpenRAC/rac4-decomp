/* cflags: @stackargs @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    f32 f0;
    f32 f4;
    s16 f8;
    u8 fA;
    u8 fB;
    f32 fC[3];
    s32 f18;
    s16 f1C;
    s16 f1E;
} Motion;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 color;
    u8 f8;
    u8 f9;
    s16 life;
    f32 size;
    vu0_q f10;
    Motion f20;
} Particle;

extern Particle *func_00490968(s32);
extern s32 rand_below(s32);
extern u8 *D_00270A88[];
extern vu0_q camera_position;

Particle *func_00494210(vu0_q *pos, s32 life, s32 color, s32 mode, f32 start_size, f32 end_size, s32 kind, vu0_q *velocity,
                        s32 f18, s32 texture, s16 f1E, s32 range) STACK_ARGS;

/* Spawns a spark at pos (range in its w lane) that shrinks from start_size to end_size and starts a little nearer to the camera; returns it, or 0. */
Particle *func_00494210(vu0_q *pos, s32 life, s32 color, s32 mode, f32 start_size, f32 end_size, s32 kind, vu0_q *velocity,
                        s32 f18, s32 texture, s16 f1E, s32 range) {
    Particle *particle = func_00490968(0x5C);

    if (particle != 0) {
        Motion *motion;
        f32 *speed;
        vu0_q heading, offset;

        particle->f10 = *pos;
        particle->f10 = vu0_set_w(particle->f10, vu0_w_float((f32)range));
        motion = &particle->f20;
        particle->f3 = 0x48;
        particle->f9 = 0x20;
        particle->color = color;
        particle->f1 = 0;
        particle->f2 = D_00270A88[0][texture];
        particle->size = start_size * 210000.0f;
        particle->life = life;
        if (mode == 0) {
            particle->f8 = 0x40;
        } else if (mode == 1) {
            particle->f8 = 0x5A;
        } else if (mode == 2) {
            particle->f8 = rand_below(0xFF);
        }
        motion->f0 = particle->size;
        motion->f4 = end_size * 210000.0f;
        motion->f8 = life;
        motion->fA = kind;
        motion->fB = color >> 24;
        motion->f18 = f18;
        motion->f1E = f1E;
        heading = *velocity;
        speed = motion->fC;
        speed[0] = vec_x(heading);
        speed[1] = vec_y(heading);
        speed[2] = vec_z(heading);
        offset = vu0_resize_own(vu0_sub_xyz(camera_position, particle->f10), 0.9f);
        particle->f10 = vu0_add_xyz(particle->f10, offset);
    }
    return particle;
}
