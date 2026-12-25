/* Not matching yet: BYTES 901/1728 (274 words differ) (tools/try_func.py func_L00_0058FCE0 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -fno-rerun-cse-after-loop -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
} Arm;

typedef struct {
    vu0_q f0;
    u8 pad10[0x30 - 0x10];
    vu0_q f30;
    u8 pad40[0x60 - 0x40];
    vu0_q f60;
    u8 pad70[0xB0 - 0x70];
    vu0_q fB0;
} Point;

typedef struct {
    vu0_q f0;
    u8 pad10[0x60 - 0x10];
    u8 f60[0xB0 - 0x60];
    vu0_q fB0;
    u8 padC0[0x180 - 0xC0];
    Arm arm;
} Follow;

typedef struct {
    vu0_q basis[3];
    vu0_q pos;
    u8 pad40[0x70 - 0x40];
    Follow *follow;
    u8 pad74[0x94 - 0x74];
    s32 player;
} Camera;

typedef struct {
    u8 pad0[0x100];
    s32 f100;
    u8 pad104[0x126 - 0x104];
    s16 f126;
} Hero;

typedef struct {
    u8 pad0[0x20];
    vu0_q up;
    u8 pad30[0xF0 - 0x30];
    Hero hero;
    u8 pad[0x470 - 0xF0 - sizeof(Hero)];
} View;

typedef struct {
    vu0_q q;
} Vector;

extern View D_0022CAE0[];
extern s32 D_0021DE10[2];
extern vu0_q D_0023EB70[];

extern void func_L00_0058FA40(Camera *, f32 *, f32 *);
extern f32 func_0043A760(f32 *, f32, f32, f32, f32, f32);
extern f32 func_0043A820(f32 *, f32, f32, f32, f32, f32);
extern f32 func_L00_0058FCA0(f32, f32);
extern f32 func_00453958(f32);
extern s32 func_004420A0(vu0_q *, s32, void *, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The same, with the place of the result known before the copy. */
static __inline__ vu0_q unit_first(vu0_q v) {
    vu0_q r;
    vu0_q *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_first(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);
    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/* A vector turned around an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;
    axis_quat(&quat, axis, angle);
    *out = vu0_spin_back(in, vu0_scale(quat, vu0_root2_x()));
}

/* The dot product of a and b. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* v times k. */
static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

/* The cross product a x b. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* Takes the part along the unit vector up out of *v. */
static __inline__ void remove_part(vu0_q *v, const vu0_q *in, const vu0_q *up, f32 k) {
    *v = *in;
    *v = vu0_sub_xyz(*v, scaled(*up, k));
}

/* Moves a following camera for the frame: eases the length of its arm, its height angle and its swing around the
 * up axis, then pushes the camera out of collisions and moves the follow points by the same amount. */
void func_L00_0058FCE0(Camera *camera) {
    f32 rate, drag;
    View *view = &D_0022CAE0[camera->player];
    Hero *hero = &D_0022CAE0[camera->player].hero;
    Follow *follow = camera->follow;
    Arm *arm = &follow->arm;
    Point *point = (Point *)follow->f60;
    f32 length, target, rise, target_rise, tilt, target_tilt, swing, both;
    vu0_q now, goal, turned, before, move;
    s32 i, moved;

    follow->f0 = vu0_add_xyz(follow->fB0, arm->f0);
    func_L00_0058FA40(camera, &rate, &drag);
    length = length_of(follow->arm.f10);
    target = length_of(arm->f0);
    length = func_0043A760(&arm->f28, length, target, rate, drag, 0.0f);
    rise = dot(arm->f10, view->up);
    target_rise = dot(arm->f0, view->up);
    if (fabs_asm(length) < 0.0001f) {
        tilt = 0.0f;
    } else {
        tilt = func_L00_0058FCA0(rise, length);
    }
    if (fabs_asm(target) < 0.0001f) {
        target_tilt = 0.0f;
    } else {
        target_tilt = func_L00_0058FCA0(target_rise, target);
    }
    tilt = func_0043A820(&arm->f24, tilt, target_tilt, 0.015f, 0.2f, 0.0f);
    rate = 0.015f;
    drag = 0.2f;
    if (hero->f126 != 0 && hero->f100 != 0x7D) {
        rate = 0.2f;
    }
    remove_part(&now, &arm->f10, &view->up, rise);
    remove_part(&goal, &arm->f0, &view->up, target_rise);
    both = length_of(now) * length_of(goal);
    if (both < 0.0001f) {
        swing = 0.0f;
    } else {
        swing = 1.5707964f - func_00453958(dot(now, goal) / both);
    }
    swing = func_0043A820(&arm->f20, 0.0f, swing, rate, drag, 0.0f);
    turn_about(&turned, now, cross(goal, now), -swing);
    turn_about(&turned, turned, cross(view->up, turned), -tilt);
    arm->f10 = vu0_resize_copy(turned, length);
    camera->pos = vu0_add_xyz(vu0_add_xyz(vu0_scale_xyz(view->up, vu0_load_x(arm->f30)), point->f60), arm->f10);
    if ((D_0021DE10[0] == 5 || D_0021DE10[0] == 0x19) && vec_z(camera->pos) < 620.0f) {
        camera->pos = vu0_set_z(camera->pos, vu0_const_x(0x441B0000));
    }
    before = camera->pos;
    moved = 0;
    for (i = 0; i < 3; i++) {
        if (func_004420A0(&camera->pos, 0x1026, 0, 0.25f)) {
            camera->pos = D_0023EB70[0];
            moved = 1;
        } else {
            break;
        }
    }
    if (moved) {
        move = vu0_sub_xyz(camera->pos, before);
        point->f0 = vu0_add_xyz(point->f0, move);
        point->f60 = vu0_add_xyz(point->f60, move);
        point->fB0 = vu0_add_xyz(point->fB0, move);
        point->f30 = vu0_add_xyz(point->f30, move);
    }
}
