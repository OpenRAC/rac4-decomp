/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 pad20[0xC0];
    vu0_q fE0;
} Moby;

typedef struct {
    u8 pad000[0x17C];
    u8 *f17C;
} Sprites;

extern Sprites D_00298A58;

extern void func_00473078(vu0_q *, f32, f32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern u8 *particle_spawn_trail(vu0_q *, vu0_q *, f32, f32, f32, f32, s32, s32, s32, s32, s32);

/* The part of a vector along a unit normal. */
static __inline__ vu0_q along(vu0_q normal, vu0_q v) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(normal, v), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_scale_apart_xyz(normal, sum);
}

/* Throws sparks from one object towards another, along the ground of the first one. */
void func_L01_0044C818(Moby *to, Moby *from, s32 count, s32 more, s32 life, f32 size, f32 speed) {
    vu0_q direction, position, velocity;
    s32 i;

    direction = vu0_sub_xyz(to->f10, from->f10);
    direction = vu0_sub_xyz(direction, along(from->fE0, direction));
    vu0_normalize(&direction);
    for (i = 0; i < count || (more >= 0 && func_00472E40(10) == 0); i++) {
        vu0_q way, aim;
        u8 *particle;

        func_00473078(&position, 0.0f, 0.4f);
        position = vu0_add_apart_xyz(position, from->f10);
        func_00473078(&velocity, 0.0f, 0.5f);
        aim = direction;
        way = vu0_add_apart_xyz(velocity, aim);
        velocity = vu0_scale_apart_xyz(way, vu0_float_x(func_00472EB8(speed * 0.2f, speed * 1.25f) * 0.020000001f));
        particle = particle_spawn_trail(&position, &velocity, 0.025f, 1.0f, size, 1.0f, (func_00472E70(life - 5, life + 5) * 5 + 2) / 6,
                                     0x7F0050FF, 0x500050FF, 15, 0);
        if (particle != 0) {
            particle[2] = *D_00298A58.f17C;
        }
    }
}
