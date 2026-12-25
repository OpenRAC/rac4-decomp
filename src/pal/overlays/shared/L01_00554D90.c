/* cflags: -fno-rerun-loop-opt -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

extern s32 D_L01_0021E710[2];

extern void func_00473078(vu0_q *, f32, f32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E70(s32, s32);
extern void func_L01_005D2EA0(vu0_q *, vu0_q *, s32, f32);

/* A speed per second as one per frame. */
static __inline__ f32 per_frame(f32 speed) {
    return speed * 0.020000001f;
}

/* Frames of the 60 Hz game at 50 Hz. */
static __inline__ s32 frames(s32 n) {
    return (n * 5 + 2) / 6;
}

/* How far a vector goes along a direction. */
static __inline__ f32 along(vu0_q v, vu0_q way) {
    vu0_q saved[1];

    saved[0] = vu0_reduce_xyz(vu0_mul(v, way), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* The part of a vector that is square to a unit direction. */
static __inline__ vu0_q without(vu0_q v, vu0_q way) {
    return vu0_sub_xyz(v, vu0_scale(way, vu0_float_x(along(v, way))));
}

static __inline__ void spark(vu0_q *point, vu0_q *speed, s32 low, s32 high, f32 size) {
    func_L01_005D2EA0(point, speed, frames(func_00472E70(low, high)), size);
}

static __inline__ void spark_in(vu0_q *point, vu0_q *speed, s32 life, f32 size) {
    func_L01_005D2EA0(point, speed, life, size);
}

static __inline__ void push_on(vu0_q *speed, const vu0_q *up, const vu0_q *drift, f32 push) {
    *speed = vu0_add_xyz(vu0_scale_xyz(*up, vu0_float_x(push)), *speed);
    *speed = vu0_add_xyz(*speed, *drift);
}

static __inline__ void launch(vu0_q *point, vu0_q *speed, const vu0_q *up, const vu0_q *drift, f32 slow, f32 fast, s32 low, s32 high, f32 size) {
    f32 push = per_frame(func_00472EB8(slow, fast));
    s32 life;

    *speed = vu0_add_xyz(vu0_scale_xyz(*up, vu0_float_x(push)), *speed);
    *speed = vu0_add_xyz(*speed, *drift);
    life = frames(func_00472E70(low, high));
    func_L01_005D2EA0(point, speed, life, size);
}

/* Throws a number of sparks from a point, along a direction or straight up. */
void func_L01_00554D90(void *moby, vu0_q *from, vu0_q *drift, vu0_q *up, s32 count, f32 near, f32 far,
                       f32 slow, f32 fast, s32 low, s32 high, f32 size) {
    vu0_q point = *from;
    vu0_q speed;
    s32 flat = 0;
    s32 i;

    size *= 0.00040000002f;
    if (up == 0) {
        up = (vu0_q *)D_L01_0021E710;
        flat = 1;
    }
    for (i = 0; i < count; i++) {
        f32 push;
        s32 life;
        vu0_q *way;

        func_00473078(&speed, per_frame(near), per_frame(far));
        if (flat) {
            speed = vu0_set_z(speed, vu0_lit_x(0.0f));
        } else {
            speed = without(speed, *up);
        }
        way = &speed;
        push = per_frame(func_00472EB8(slow, fast));
        speed = vu0_add_xyz(vu0_scale_xyz(*up, vu0_float_x(push)), speed);
        speed = vu0_add_xyz(speed, *drift);
        life = frames(func_00472E70(low, high));
        func_L01_005D2EA0(&point, way, life, size);
    }
}
