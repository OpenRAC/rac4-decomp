/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0xC0];
    vu0_q basis[3];
} Moby;

typedef struct {
    vu0_q f0[4];
    u8 pad40[0x94 - 0x40];
    s32 player_index;
} Camera;

typedef struct {
    f32 yaw;
    f32 pitch;
    f32 distance;
    s32 frames_left;
    f32 f10;
    s32 f14;
    u8 pad18[8];
    vu0_q f20;
    vu0_q f30;
    vu0_q rotation;
    vu0_q position;
    vu0_q f60;
} CameraOrbitBlend;

typedef struct {
    u8 pad0[0x40];
    vu0_q f40;
    u8 pad50[0x80 - 0x50];
    vu0_q f80;
    u8 pad90[0xF0 - 0x90];
    Moby *moby;
    u8 padF4[0x100 - 0xF4];
} CameraSeat;

typedef struct {
    vu0_q position;
    u8 pad10[0x150 - 0x10];
    CameraSeat seat;
    u8 pad250[0x2B2 - 0x250];
    u8 f2B2;
    u8 pad2B3[0x390 - 0x2B3];
    vu0_q f390[3];
    u8 pad3C0[0x470 - 0x3C0];
} PlayerCamera;

typedef struct {
    f32 x, y, z;
} Orbit;

extern PlayerCamera cameras[];

extern f32 math_lerp_cosine(f32, f32, f32);
extern void camera_get_orbit_angles(Orbit *, vu0_q *, vu0_q *, vu0_q *, vu0_q *, vu0_q *);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_asin(f32);
extern void matrix_to_quaternion(vu0_q *, vu0_q *);
extern s32 timer_tick(s32 *);

static __inline__ void copy(vu0_q *dst, const vu0_q *src) {
    *dst = *src;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The x lane of the sum of three products. */
static __inline__ f32 sum_of(vu0_q products) {
    vu0_q saved[1];
    vu0_q sum;
    s32 acc;

    sum = vu0_sum_acc(products, vu0_ones(), acc);
    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    return sum_of(vu0_mul(a, b));
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross_of(const vu0_q *a, const vu0_q *b) {
    vu0_q second = *b, first = *a;

    return vu0_cross_xyz(first, second, first);
}

static __inline__ vu0_q cross_with(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(a, b, a);
}

/* The quaternion of a turn about an axis of length 1. */
static __inline__ vu0_q unit_quat(vu0_q axis, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    return vu0_sub_y_w(vu0_scale_xyz(axis, lanes), vu0_clear(), lanes);
}

/* The quaternion of a turn about an axis of any length. */
static __inline__ void axis_quat(vu0_q *quat, const vu0_q *axis, f32 angle) {
    vu0_q unit;
    vu0_q *place = &unit;

    unit = *axis;
    vu0_normalize(place);
    *quat = unit_quat(unit, angle);
}

/* A vector turned by a quaternion. */
static __inline__ vu0_q spin(vu0_q v, vu0_q quat) {
    return vu0_spin_back(v, vu0_scale(quat, vu0_root2_x()));
}

/* A quaternion scaled for the turn. */
static __inline__ vu0_q scaled(const vu0_q *quat) {
    return vu0_scale(*quat, vu0_root2_x());
}

/* Turns the vector *v about an axis into *out. */
#define turn(out, v, axis, angle, acc)                                      \
    {                                                                       \
        vu0_q *out_ = (out);                                                \
        vu0_q in_ = *(v), quat_;                                            \
        axis_quat(&quat_, axis, angle);                                     \
        *out_ = vu0_spin_back_acc(in_, scaled(&quat_), acc);                     \
    }

/* FAKEMATCH: the disc saves $s0, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
s32 camera_update_orbit_blend(Camera *cam, CameraOrbitBlend *blend) __attribute__((register_precision(s0, 128)));

/* Moves a camera blend that circles its subject on by one frame: eases yaw, pitch and distance, places the camera and turns its axes. Returns 1 when no frames are left. */
s32 camera_update_orbit_blend(Camera *cam, CameraOrbitBlend *blend) {
    Orbit orbit;
    vu0_q centre, front, up, side, offset;
    PlayerCamera *view;
    CameraSeat *seat;
    f32 ease, yaw;
    s32 acc;

    if (blend->frames_left <= 0) {
        return 1;
    }
    view = &cameras[cam->player_index];
    seat = &view->seat;
    ease = 1.0f / math_lerp_cosine(1.0f, (f32)blend->f14, (f32)blend->frames_left * blend->f10);
    if (view->f2B2 == 2) {
        copy(&centre, &view->seat.f40);
        front = blend->f20;
        up = blend->f30;
        side = cross_of(&front, &up);
        camera_get_orbit_angles(&orbit, &cam->f0[3], &centre, &front, &side, &up);
    } else {
        copy(&centre, &cam->f0[3]);
        front = unit_of(seat->moby->basis[0]);
        up = unit_of(seat->moby->basis[2]);
        orbit.z = 0.0f;
        orbit.y = 0.0f;
        orbit.x = 3.1415927f;
    }
    yaw = angle_sub(orbit.x, blend->yaw);
    blend->yaw = angle_add(blend->yaw, yaw * ease);
    blend->pitch = angle_add(blend->pitch, angle_sub(orbit.y, blend->pitch) * ease);
    blend->distance += (orbit.z - blend->distance) * ease;
    offset = vu0_resize_at(&front, blend->distance);
    turn(&offset, &offset, &up, blend->yaw, acc);
    side = cross_of(&offset, &up);
    vu0_normalize(&side);
    turn(&offset, &offset, &side, blend->pitch, acc);
    blend->position = vu0_add_xyz(centre, offset);
    offset = vu0_resize_begin_acc(&front, orbit.z, acc);
    turn(&offset, &offset, &up, orbit.x, acc);
    side = cross_of(&offset, &up);
    { f32 tilt; vu0_normalize(&side); tilt = orbit.y; turn(&offset, &offset, &side, tilt, acc); }
    view->position = blend->position;
    {
        vu0_q basis[3];
        vu0_q flat, right, other, full, x, y, z;
        vu0_q *rows;
        f32 angle, sign, step;

        vu0_quat_rows_held(basis, blend->rotation, acc);
        flat = vu0_sub_xyz(cam->f0[0], vu0_scale_xyz(basis[2], vu0_float_x(sum_of(vu0_mul(basis[2], cam->f0[0])))));
        vu0_normalize(&flat);
        angle = 1.5707964f - fast_asin(dot(basis[0], flat));
        if (dot(flat, basis[1]) < 0.0f) {
            angle = -angle;
        }
        if (fabs_asm(yaw) > 1.5707964f && ((yaw >= 0.0f && angle < 0.0f) || (yaw < 0.0f && angle >= 0.0f))) {
            if (angle < 0.0f) {
                angle += 6.2831855f;
            } else {
                angle -= 6.2831855f;
            }
        }
        step = angle * ease;
        if (fabs_asm(step) < 0.00001f) {
            right = basis[0];
            other = basis[1];
        } else {
            vu0_q quat = unit_quat(basis[2], step);

            right = vu0_spin_back_acc(basis[0], vu0_scale(quat, vu0_root2_x()), acc);
            other = vu0_spin_back_acc(basis[1], vu0_scale(quat, vu0_root2_x()), acc);
        }
        if (fabs_asm(angle) < 0.00001f) {
            full = basis[0];
        } else {
            full = spin(basis[0], unit_quat(basis[2], angle));
        }
        angle = 1.5707964f - fast_asin(dot(full, cam->f0[0]));
        sign = dot(full, cam->f0[2]);
        if (sign >= 0.0f) {
            sign = 1.0f;
        } else {
            sign = -1.0f;
        }
        angle *= sign;
        angle *= ease;
        turn(&right, &right, &other, angle, acc);
        x = unit_of(right);
        y = cross_with(right, seat->f80);
        y = vu0_resize_at(&y, -1.0f);
        z = cross_with(y, right);
        rows = view->f390;
        rows[0] = x;
        rows[1] = y;
        rows[2] = z;
        matrix_to_quaternion(&blend->f60, view->f390);
        blend->rotation = blend->f60;
        timer_tick(&blend->frames_left);
    }
    return 0;
}
