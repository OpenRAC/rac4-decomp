/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern s32 D_00172174[];
extern s32 D_0021DDA0;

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

/* The vector at v times the x lane of x. */
static __inline__ vu0_q scaled(const vu0_q *v, vu0_q x) {
    vu0_q r = *v;
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(r) : "j"(x));
    return r;
}

/* Moves a point towards a goal with a spring: the speed is kept in *speed, limited, and never passes the goal. */
vu0_q camera_spring_vector(vu0_q position, vu0_q goal, vu0_q *speed, f32 stiffness, f32 damping, f32 limit) {
    vu0_q offset = vu0_sub_xyz(goal, position);

    if (D_00172174[0] >= 2 && D_0021DDA0 == 1) {
        f32 rate = 30.0f;

        stiffness = stiffness * 60.0f / rate;
        if (limit != 0.0f) {
            limit = limit * 60.0f / rate;
        }
    }
    {
        vu0_q change = vu0_sub_xyz(vu0_scale_xyz(offset, vu0_float_x(stiffness)), scaled(speed, vu0_float_x(damping)));
        *speed = vu0_add_xyz(*speed, change);
    }
    if (limit != 0.0f) {
        clamp_xyz(speed, limit, limit, limit);
    }
    clamp_xyz(speed, fabs_asm(vec_x(offset)), fabs_asm(vec_y(offset)), fabs_asm(vec_z(offset)));
    return vu0_add_xyz(position, *speed);
}
