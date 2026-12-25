/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    f32 floor;
    f32 gravity;
    s32 texture;
} Motion;

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    s32 f4;
    u8 f8;
    u8 pad9;
    s16 fA;
    f32 fC;
    vu0_q position;
    Motion motion;
} Particle;

extern s32 func_00453D20(s16 *);
extern void func_004915B0(void *);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern void func_00492AC8(vu0_q *, void *, s32, s32, s32, s32, u8, u8, s32, f32);
s32 D_L00_0021EDD0 = 15;

static __inline__ s32 below(f32 a, f32 b) {
    s32 r = 1;
    if (!(a < b))
        r = 0;
    return (u8)r;
}

/* Moves a falling particle; on the floor it splits into sparks and is removed. */
void func_L00_00615AD0(Particle *self) {
    Motion *motion = &self->motion;
    vu0_q place;
    s32 life;
    f32 r;

    if (func_00453D20(&self->fA)) {
        motion->velocity = vu0_sub_z(motion->velocity, vu0_load_x(motion->gravity));
    }
    place = vu0_add_xyz(self->position, motion->velocity);
    self->f8 += 2;
    self->position = place;
    if (below(vec_z(place), motion->floor)) {
        if (func_00472E40(D_L00_0021EDD0 - 1) == 0) {
            f32 x, y, z;
            vu0_q *position;

            self->position = vu0_set_z(self->position, vu0_load_x(motion->floor));
            x = func_00472EB8(1.0f, 3.5f);
            position = &self->position;
            y = func_00472EB8(1.0f, 3.5f);
            z = func_00472EB8(-1.0f, -1.5f);
            motion->velocity = vu0_mul_xyz(motion->velocity, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
            life = func_00472E70(50, 100);
            func_00492AC8(position, motion, self->f4, motion->texture, life, 0, self->f2, self->f3, 0, self->fC * 0.5f);
        } else {
            vu0_q *position;

            self->position = vu0_set_z(self->position, vu0_load_x(motion->floor));
            r = func_00472EB8(-5.0f, 5.0f) * 0.020000001f;
            position = &self->position;
            motion->velocity = vu0_add_x(motion->velocity, vu0_float_x(r));
            r = func_00472EB8(-5.0f, 5.0f) * 0.020000001f;
            motion->velocity = vu0_add_y(motion->velocity, vu0_float_x(r));
            r = func_00472EB8(-0.5f, -1.0f);
            motion->velocity = vu0_scale_z(motion->velocity, vu0_float_x(r));
            life = func_00472E70(25, 50);
            func_00492AC8(position, motion, self->f4, motion->texture, life, 0, self->f2, self->f3, 0, self->fC * 0.25f);
        }
        func_004915B0(self);
    }
}
