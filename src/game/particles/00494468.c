/* cflags: @stackargs @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/game.h"

typedef struct Particle Particle;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    u8 f14;
    u8 f15;
    u8 pad16[6];
    void (*f1C)(Particle *);
} Motion;

struct Particle {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 color;
    u8 f8;
    u8 f9;
    s16 fA;
    f32 fC;
    vu0_q f10;
    Motion f20;
};

extern s32 rand_below(s32);
extern void func_004946A8(Particle *);
extern u8 *D_00270A9C[];

Particle *func_00494468(Particle *particle, vu0_q *position, vu0_q *velocity, s32 life, s32 color, s32 spin, s32 start_alpha,
                        s32 end_alpha, s32 texture, f32 start_size, f32 end_size, f32 gravity) STACK_ARGS;

/* Sets up a puff of smoke: its place and way, and the steps in which its size and alpha change over its life. */
Particle *func_00494468(Particle *particle, vu0_q *position, vu0_q *velocity, s32 life, s32 color, s32 spin, s32 start_alpha,
                        s32 end_alpha, s32 texture, f32 start_size, f32 end_size, f32 gravity) {
    if (particle != 0) {
        Motion *motion;
        vu0_q way;
        vu0_q place = *position;

        particle->f10 = place;
        particle->color = (start_alpha << 24) | (color & 0xFFFFFF);
        particle->f9 = 0x44;
        particle->f3 = 0x48;
        particle->f1 = 0;
        particle->fC = start_size;
        particle->f8 = rand_below(0xFF);
        particle->f2 = D_00270A9C[0][texture];
        particle->fA = life;
        motion = &particle->f20;
        way = *velocity;
        motion->f0 = vec_x(way);
        motion->f4 = vec_y(way);
        motion->f8 = vec_z(way);
        motion->fC = gravity;
        motion->f15 = spin;
        motion->f10 = (end_size - start_size) / life;
        motion->f14 = (end_alpha - start_alpha) / life;
        motion->f1C = func_004946A8;
    }
    return particle;
}
