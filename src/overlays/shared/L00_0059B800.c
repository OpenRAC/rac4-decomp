/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

extern s32 D_00172174[];
extern s32 D_0021DDA0;

static __inline__ vu0_q all_xyz(f32 value) {
    vu0_q pair = vu0_quad_xy(value, value);
    vu0_q z = vu0_z_float_q(value);
    return vu0_join(pair, z);
}

static __inline__ vu0_q max_x(vu0_q v, vu0_q x) {
    __asm__("vmaxx.x %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q min_x(vu0_q v, vu0_q x) {
    __asm__("vminix.x %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q max_y(vu0_q v, vu0_q x) {
    __asm__("vmaxx.y %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q min_y(vu0_q v, vu0_q x) {
    __asm__("vminix.y %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q max_z(vu0_q v, vu0_q x) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q min_z(vu0_q v, vu0_q x) {
    __asm__("vminix.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ void clamp_x(vu0_q *v, f32 low, f32 high) {
    *v = max_x(*v, vu0_float_here(low));
    *v = min_x(*v, vu0_float_here(high));
}

static __inline__ void clamp_y(vu0_q *v, f32 low, f32 high) {
    *v = max_y(*v, vu0_float_here(low));
    *v = min_y(*v, vu0_float_here(high));
}

static __inline__ void clamp_z(vu0_q *v, f32 low, f32 high) {
    *v = max_z(*v, vu0_float_here(low));
    *v = min_z(*v, vu0_float_here(high));
}

static __inline__ void clamp_xyz(vu0_q *v, f32 x, f32 y, f32 z) {
    clamp_x(v, -x, x);
    clamp_y(v, -y, y);
    clamp_z(v, -z, z);
}

/* Moves a point towards a goal with a spring: the speed is kept in *speed, limited, and never passes the goal. */
vu0_q func_L00_0059B800(vu0_q position, vu0_q goal, vu0_q *speed, f32 pull, f32 drag, f32 limit) {
    vu0_q way = vu0_sub_xyz(goal, position);
    vu0_q pulls = all_xyz(pull);
    vu0_q drags = all_xyz(drag);

    if (D_00172174[0] >= 2 && D_0021DDA0 == 1 && limit != 0.0f) {
        limit = limit * 60.0f / 30.0f;
    }
    *speed = vu0_add_xyz(*speed, vu0_sub_xyz(vu0_mul_xyz(pulls, way), vu0_mul_xyz(drags, *speed)));
    if (limit != 0.0f) {
        clamp_xyz(speed, limit, limit, limit);
    }
    clamp_x(speed, -fabs_asm(vec_x(way)), fabs_asm(vec_x(way)));
    clamp_y(speed, -fabs_asm(vec_y(way)), fabs_asm(vec_y(way)));
    clamp_z(speed, -fabs_asm(vec_z(way)), fabs_asm(vec_z(way)));
    return vu0_add_xyz(position, *speed);
}
