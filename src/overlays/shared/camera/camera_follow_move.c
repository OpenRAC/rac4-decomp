/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q offset;
    vu0_q smoothed_offset;
    f32 swing_velocity;
    f32 tilt_velocity;
    f32 length_velocity;
    f32 f2C;
    f32 height;
} CameraArm;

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
    u8 look_point[0xB0 - 0x60];
    vu0_q pivot;
    u8 padC0[0x180 - 0xC0];
    CameraArm arm;
} CameraFollowData;

typedef struct {
    vu0_q basis[3];
    vu0_q pos;
    u8 pad40[0x70 - 0x40];
    CameraFollowData *follow;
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

extern View player_camera_views[];
extern s32 current_level[2];
extern vu0_q coll_push_point[];

extern void camera_arm_length_spring_params(Camera *, f32 *, f32 *);
extern f32 camera_spring_value(f32, f32, f32 *, f32, f32, f32);
extern f32 camera_spring_angle(f32 *, f32, f32, f32, f32, f32);
extern f32 asin_clamped_ratio(f32, f32);
extern f32 fast_asin(f32);
extern s32 coll_sphere_push(vu0_q *, s32, void *, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q unit = v;
    s32 acc;

    vu0_normalize_sum(&unit, vu0_sum_acc(vu0_square(unit), vu0_ones(), acc));
    return unit;
}

/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);
    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/*
 * The turn of v by the quaternion q (q times the root of 2), back again: vu0_spin_back written over v, a variable of the caller,
 * in two steps of three instructions each. A step has two results, so gcse does not put the copied vector back in the place of v.
 */
#define vu0_spin_back_onto(v, q)                                                                                          \
    {                                                                                                                     \
        vu0_q q_ = (q), t_;                                                                                               \
        s32 acc_;                                                                                                         \
        __asm__("vopmula.xyz ACC, %2, %3\n\tvmsubaw.xyz ACC, %3, %2w\n\tvopmsub.xyz %0, %3, %2"                            \
                : "=j"(t_), "=l"(acc_) : "j"(q_), "j"(v));                                                                \
        __asm__("vopmula.xyz ACC, %3, %2\n\tvmaddaw.xyz ACC, %0, $vf0w\n\tvopmsub.xyz %0, %2, %3"                         \
                : "+j"(v), "+l"(acc_) : "j"(t_), "j"(q_));                                                                \
    }

/* Turns v around axis by angle and stores the result at out. */
#define turn_onto(out, v, axis, angle)                                                                                    \
    {                                                                                                                     \
        vu0_q *to_ = (out);                                                                                               \
        vu0_q quat_;                                                                                                      \
        axis_quat(&quat_, axis, angle);                                                                                   \
        vu0_spin_back_onto(v, vu0_scale(quat_, vu0_root2_x()));                                                           \
        *to_ = (v);                                                                                                       \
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

/* The vector at v times k in xyz. */
static __inline__ vu0_q scaled(const vu0_q *v, f32 k) {
    vu0_q r = *v;
    vu0_q scale = vu0_float_x(k);

    vu0_scale_onto(r, scale);
    return r;
}

/* v without its part k along up. */
static __inline__ vu0_q flat(vu0_q v, const vu0_q *up, f32 k) {
    return vu0_sub_xyz(v, scaled(up, k));
}

static __inline__ void copy_to(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* The cross product a x b. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* The cross product a x b, made in a copy of b. */
static __inline__ vu0_q cross_over(vu0_q a, vu0_q b) {
    vu0_cross_onto(&b, a);
    return b;
}

/* Moves a following camera for the frame: eases the length of its arm, its height angle and its swing around the
 * up axis, then pushes the camera out of collisions and moves the follow points by the same amount. */
void camera_follow_move(Camera *camera) {
    f32 rate, drag;
    View *view = &player_camera_views[camera->player];
    Hero *hero = &player_camera_views[camera->player].hero;
    CameraFollowData *follow = camera->follow;
    CameraArm *arm = &follow->arm;
    Point *point = (Point *)follow->look_point;
    f32 length, target, rise, target_rise, tilt, target_tilt, swing, both;
    vu0_q now, goal, turned, start, way, next, before, move;
    s32 i, moved;

    follow->f0 = vu0_add_xyz(follow->pivot, arm->offset);
    camera_arm_length_spring_params(camera, &rate, &drag);
    length = length_of(follow->arm.smoothed_offset);
    target = length_of(arm->offset);
    length = camera_spring_value(length, target, &arm->length_velocity, rate, drag, 0.0f);
    rise = dot(arm->smoothed_offset, view->up);
    target_rise = dot(arm->offset, view->up);
    if (fabs_asm(length) < 0.0001f) {
        tilt = 0.0f;
    } else {
        tilt = asin_clamped_ratio(rise, length);
    }
    if (fabs_asm(target) < 0.0001f) {
        target_tilt = 0.0f;
    } else {
        target_tilt = asin_clamped_ratio(target_rise, target);
    }
    tilt = camera_spring_angle(&arm->tilt_velocity, tilt, target_tilt, 0.015f, 0.2f, 0.0f);
    rate = 0.015f;
    drag = 0.2f;
    if (hero->f126 != 0 && hero->f100 != 0x7D) {
        rate = 0.2f;
    }
    now = flat(arm->smoothed_offset, &view->up, rise);
    goal = flat(arm->offset, &view->up, target_rise);
    start = now;
    both = length_of(now) * length_of(goal);
    if (both < 0.0001f) {
        swing = 0.0f;
    } else {
        swing = 1.5707964f - fast_asin(dot(now, goal) / both);
    }
    swing = camera_spring_angle(&arm->swing_velocity, 0.0f, swing, rate, drag, 0.0f);
    turn_onto(&turned, start, cross(goal, now), -swing);
    way = cross_over(view->up, turned);
    next = turned;
    turn_onto(&turned, next, way, -tilt);
    arm->smoothed_offset = vu0_resize_copy(turned, length);
    camera->pos = vu0_add_xyz(vu0_add_xyz(vu0_scale_xyz(view->up, vu0_load_x(arm->height)), point->f60), arm->smoothed_offset);
    if ((current_level[0] == 5 || current_level[0] == 0x19) && vec_z(camera->pos) < 620.0f) {
        camera->pos = vu0_set_z(camera->pos, vu0_const_x(0x441B0000));
    }
    copy_to(&before, &camera->pos);
    moved = 0;
    for (i = 0; i < 3; i++) {
        if (coll_sphere_push(&camera->pos, 0x1026, 0, 0.25f)) {
            camera->pos = coll_push_point[0];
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
