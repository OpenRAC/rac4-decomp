/* cflags: -mvu0-use-vf0-vf5 @divpad -G16 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    s32 f10;
    f32 f14;
    s32 f18;
    f32 f1C;
    f32 f20;
} Look;

typedef struct {
    vu0_q f0;
    u8 pad10[0x24];
    f32 f34;
    f32 f38;
} Arm;

typedef struct {
    u8 pad00[0x22];
    s16 f22;
    u8 pad24[0x15C];
    Arm f180;
    u8 pad1C0[0x20];
    Look f1E0;
    u8 pad204[0x44];
    s16 f248;
} Follow;

typedef struct {
    u8 pad00[0x70];
    Follow *f70;
    u8 pad74[0x20];
    s32 f94;
} Camera;

typedef struct {
    u8 pad00[0x20];
    vu0_q f20;
    u8 pad30[0x440];
} Body;

extern Body D_0022CAE0[];
typedef struct {
    s32 f0;
} Mode;

extern Mode is_multiplayer;
extern s32 *hero_count_ptr;
extern s32 D_0021DDA0;
f32 D_00221FE8[3];

extern f32 camera_spring_value(f32, f32 *, f32, f32, f32, f32);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ void unit_to(vu0_q *out, const vu0_q *v) {
    *out = *v;
    vu0_normalize(out);
}

/* A vector scaled to length 1, by value. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    unit_to(&r, &v);
    return r;
}

/* The quaternion of a turn about an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/* A vector turned by a quaternion. */
static __inline__ void spin_to(vu0_q *out, const vu0_q *v, const vu0_q *quat) {
    *out = vu0_spin_back(*v, vu0_scale(*quat, vu0_root2_x()));
}

/* A vector turned about an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q axis, f32 angle, vu0_q in) {
    vu0_q quat;

    axis_quat(&quat, axis, angle);
    spin_to(out, &in, &quat);
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

static __inline__ vu0_q cross_unit(vu0_q a, vu0_q b) {
    vu0_q r = vu0_cross_xyz(b, a, b);

    vu0_normalize(&r);
    return r;
}

/* FAKEMATCH: the disc saves $s3, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void camera_arm_apply_look(Camera *camera, f32 x, f32 y) __attribute__((register_precision(s3, 128)));

/* Turns the camera arm by the look input: x, smoothed, about the body's up axis, y, outside a dead zone of 0.3, up or
 * down within a limit per frame. */
void camera_arm_apply_look(Camera *camera, f32 x, f32 y) {
    Body *body = &D_0022CAE0[camera->f94];
    Follow *follow = camera->f70;
    Look *look = &follow->f1E0;
    Arm *arm = &follow->f180;
    f32 rate = look->f14;
    f32 drag, tilt, angle;
    vu0_q side;

    follow->f1E0.f0 = camera_spring_value(follow->f1E0.f0, &follow->f1E0.f4, x, 2.0f, 4.0f, 0.0f);
    if (is_multiplayer.f0 == 1 && *hero_count_ptr >= 2 && D_0021DDA0 == 1) {
        rate = rate * 60.0f / 30.0f;
    }
    arm->f34 = rate * look->f0;
    if (y < -0.3f) {
        y = (y + 0.3f) * 1.4285715f;
    } else if (y > 0.3f) {
        y = (y - 0.3f) * 1.4285715f;
    } else {
        y = 0.0f;
    }
    if (y == 0.0f || (__builtin_fabsf(y) < __builtin_fabsf(look->f8) && ((y > 0.0f && look->f8 > 0.0f) || (y < 0.0f && look->f8 < 0.0f)))) {
        drag = 0.01f;
    } else {
        drag = 0.02f;
    }
    look->f8 = camera_spring_value(look->f8, &look->fC, y, 2.0f, 4.0f, drag);
    tilt = look->f8 * 0.6981317f;
    if (x == 0.0f) {
        turn_about(&arm->f0, body->f20, look->f20, arm->f0);
    } else {
        turn_about(&arm->f0, body->f20, arm->f34, arm->f0);
    }
    angle = dot(arm->f0, body->f20);
    y = length(arm->f0);
    side = cross_unit(arm->f0, body->f20);
    y = math_atan2(y, angle);
    if (__builtin_fabsf(y) < __builtin_fabsf(tilt)) {
        if (drag == 0.01f) {
            look->f8 = y / 0.6981317f;
        }
    }
    if (y < tilt) {
        if (tilt < angle_add(y, D_00221FE8[D_0021DDA0])) {
            arm->f38 = angle_sub(tilt, y);
        } else {
            arm->f38 = D_00221FE8[D_0021DDA0];
        }
    } else if (tilt < y) {
        if (camera->f70->f248 >= 0) {
            if (angle_add(y, -D_00221FE8[D_0021DDA0]) < tilt) {
                arm->f38 = angle_sub(tilt, y);
            } else {
                arm->f38 = -D_00221FE8[D_0021DDA0];
            }
        } else {
            arm->f38 = 0.0f;
        }
    } else {
        arm->f38 = 0.0f;
    }
    if (tilt < 0.0f) {
        camera->f70->f22 = 1;
    }
    turn_about(&arm->f0, side, arm->f38, arm->f0);
}
