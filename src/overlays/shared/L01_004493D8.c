/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

/* An object: where it is and the axes it is turned by. */
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q axes[3];
} Moby;

/* What a puff of smoke keeps for itself. */
typedef struct {
    u8 pad00[4];
    s32 kind;
    u8 pad08[2];
    u8 alpha;
    u8 time;
} SmokeData;

/* A puff of smoke. */
typedef struct {
    u8 pad00[2];
    u8 texture;
    u8 blend;
    s32 color;
    u8 pad08;
    u8 kind;
    s16 life;
    u8 pad0C[0x14];
    SmokeData data;
    u8 pad2C[4];
    vu0_q speed;
} Smoke;

/* The camera; `camera_position`[0] is where it stands. */
extern vu0_q camera_position[];

/* The state that the random directions are made from. */
extern s32 D_002239D0[2];

/* The textures of the effects, one entry a kind. */
extern u8 *particle_texture_table[];

extern f32 math_atan2(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 rand_int(s32, s32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern Smoke *particle_spawn_drifting_smoke(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, s32, s32);

/* The angle on the ground from one point to another. */
static __inline__ f32 yaw_to(const vu0_q *from, vu0_q to) {
    return math_atan2(vec_x(to) - vec_x(*from), vec_y(to) - vec_y(*from));
}

/* Stores a vector. */
static __inline__ void copy_to(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* A vector scaled by the x lane of another. */
static __inline__ void scale_to(vu0_q *out, const vu0_q *v, const vu0_q *x) {
    *out = vu0_scale_xyz(*v, *x);
}

/* Puts the cosine into w. */
static __inline__ void set_w(vu0_q *out, const vu0_q *x) {
    *out = vu0_sub_y_w(*out, vu0_clear(), *x);
}

/* The quaternion of a turn about a unit axis; x has the sine and the cosine of half the angle. */
static __inline__ void quat_to(vu0_q *quat, const vu0_q *unit, const vu0_q *x) {
    vu0_q v;

    scale_to(&v, unit, x);
    set_w(&v, x);
    *quat = v;
}

/* A quaternion times the root of 2, as the turn wants it. */
static __inline__ void root2_to(vu0_q *out, const vu0_q *quat) {
    *out = vu0_scale_root2(*quat);
}

/* A vector turned by a quaternion that is scaled already. */
static __inline__ void spun_to(vu0_q *out, const vu0_q *v, const vu0_q *quat) {
    *out = vu0_spin_back(*v, *quat);
}

/* A vector turned by a quaternion. */
static __inline__ void spin_to(vu0_q *out, const vu0_q *v, const vu0_q *quat) {
    vu0_q q;

    root2_to(&q, quat);
    spun_to(out, v, &q);
}

/* The sine and the cosine of an angle. */
static __inline__ void sin_cos_to(vu0_q *out, f32 angle) {
    s32 vf15;

    *out = vu0_c60_apart(angle, vf15);
}

/* The quaternion of a turn about a unit axis. */
static __inline__ void unit_quat(vu0_q *quat, const vu0_q *unit, f32 angle) {
    vu0_q lanes, q;

    sin_cos_to(&lanes, angle * 0.5f);
    quat_to(&q, unit, &lanes);
    *quat = q;
}

/* Puts a value into z. */
static __inline__ void set_z(vu0_q *v, vu0_q z) {
    *v = vu0_set_z(*v, z);
}

/*
 * A point by the axes of an object, and then around another axis. The first
 * turn is stored in *out before the second one starts; both of them and the
 * length of the axis share one accumulator.
 */
static __inline__ void turn_both(vu0_q *out, const vu0_q *m, vu0_q axis, f32 angle) {
    vu0_q quat, unit, turned, in;
    vu0_q *to = &quat;
    s32 acc;

    turned = vu0_turn_acc(*out, m, acc);
    copy_to(out, &turned);
    in = vu0_copy(turned);
    copy_to(&unit, &axis);
    vu0_normalize_sum(&unit, vu0_sum_acc(vu0_mul(unit, unit), vu0_ones(), acc));
    unit_quat(to, &unit, angle);
    spin_to(out, &in, &quat);
}

/*
 * The z axis, the one that the four puffs are
 * spread around.
 */
static __inline__ vu0_q up_axis(void) {
    vu0_q xy = vu0_xy_const(0, 0);
    vu0_q zw = vu0_z_const(0x3F800000);

    return vu0_join(xy, zw);
}

/* A slow drift upwards. */
static __inline__ vu0_q drift(void) {
    vu0_q xy = vu0_xy_const(0, 0);
    vu0_q zw = vu0_z_const(0x3D4CCCCD);

    return vu0_join(xy, zw);
}

/* FAKEMATCH: the disc saves $s7, which holds the word of the root of 2, with sq. The word is a 32-bit variable (daddu copies, its place in the
 * register order), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void platform_burst_smoke_spawn(Moby *moby, f32 size) __attribute__((register_precision(s7, 128)));

/*
 * Throws four puffs of smoke from the sides of an object towards the camera.
 * place is read before it is set, as on the disc (lqc2 of its slot in front of
 * the first vaddx): each lane is put in by itself, and its w is what was there.
 */
void platform_burst_smoke_spawn(Moby *moby, f32 size) {
    vu0_q center;
    vu0_q place, speed, away;
    s32 i;

    center = moby->position;
    for (i = 0; i < 4; i++) {
        s32 turn = 1;
        f32 yaw = yaw_to(&center, camera_position[0]);
        f32 side, force, pitch;
        s32 time;
        Smoke *smoke;

        /* A point on the side of the object. */
        place = vu0_set_x(place, vu0_const_x(0x3F99999A));
        side = rand_range_signed(size * -0.8f, size * 0.8f);
        place = vu0_set_y(place, vu0_float_x(side));
        set_z(&place, vu0_const_x(0xBF333333));
        turn_both(&place, moby->axes, up_axis(), (f32)i * 1.5707964f);
        place = vu0_add(place, center);

        /* Away from the camera, and a little up. */
        force = rand_range(size * 0.5f * 0.016666668f, size * 0.016666668f);
        pitch = rand_range_signed(0.0f, 1.3962634f);
        yaw = angle_add(yaw, rand_range_signed(0.0f, 1.5707964f));
        away = vector_from_angles(D_002239D0, force, yaw, pitch);
        speed = away;
        speed = vu0_add_xyz(speed, drift());
        turn = -turn;
        smoke = particle_spawn_drifting_smoke(&place, 0.0f, 1.0f, 1.01f, size * 0.5f * 210000.0f, turn, &speed, 0x307F7F7F, 0);
        if (smoke != 0) {
            SmokeData *data;

            smoke->color = 0x40404040;
            smoke->blend = 0x48;
            smoke->kind = 0x34;
            smoke->life = rand_int(0x14, 0x28);
            data = &smoke->data;
            time = rand_int(1, 10);
            smoke->speed = vu0_set_w(smoke->speed, vu0_w_float((f32)time));
            data->kind = 3;
            data->alpha = 0x7F;
            data->time = smoke->life;
            smoke->texture = *particle_texture_table[0x5B];
        }
    }
}
