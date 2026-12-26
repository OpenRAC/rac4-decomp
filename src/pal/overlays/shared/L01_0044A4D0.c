/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

/* An object: where it is and the axes it is turned by. */
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q axes[3];
} Moby;

/* The camera; `camera_position`[0] is where it stands. */
extern vu0_q camera_position[];

/* The state that the random directions are made from. */
extern s32 D_00223AD0[2];

extern f32 math_atan2_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_range_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);

/*
 * The quaternion of a turn about a unit axis. The slots of the hoisted constants follow the lines of the vectors of zeros
 * and of ones and of the constants of the function below: check this file at its own path after a change.
 */
static __inline__ void unit_quat(vu0_q *quat, const vu0_q *unit, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);
    vu0_q v = vu0_scale_xyz(*unit, lanes);

    v = vu0_sub_y_w(v, vu0_clear_here(), lanes);
    *quat = v;
}

/* The angle on the ground from one point to another. */
static __inline__ f32 yaw_to(const vu0_q *from, vu0_q to) {
    return math_atan2_pal(vec_x(to) - vec_x(*from), vec_y(to) - vec_y(*from));
}

/* A vector of ones. */
static __inline__ vu0_q ones(void) {
    return vu0_ones_here();
}

/*
 * A point by the axes of an object, and then around another axis. The first
 * turn is stored in *out before the second one starts; both of them and the
 * length of the axis share one accumulator.
 */
static __inline__ void turn_both(vu0_q *out, const vu0_q *m, vu0_q axis, f32 angle) {
    vu0_q quat;
    vu0_q unit;
    vu0_q turned;
    vu0_q in;
    vu0_q *to = &quat;
    s32 acc;

    turned = vu0_turn_acc(*out, m, acc);
    *out = turned;
    in = vu0_copy(turned);
    unit = axis;
    vu0_normalize_sum(&unit, vu0_sum_acc(vu0_mul(unit, unit), ones(), acc));
    unit_quat(to, &unit, angle);
    *out = vu0_spin_back(in, vu0_scale_root2(quat));
}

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

/* The textures of the effects, one entry a kind. */
extern u8 *particle_texture_table[];

extern Smoke *particle_spawn_drifting_smoke(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, s32, s32);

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

/* FAKEMATCH: the disc saves $fp, which holds the word of the root of 2, with sq. The word is a 32-bit variable (daddu copies, its place in the
 * register order), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void platform_burst_smoke_spawn(Moby *moby, f32 size) __attribute__((register_precision(fp, 128)));

/*
 * Throws four puffs of smoke from the sides of an object towards the camera.
 * They start a quarter turn apart around its z axis, at a random height, and
 * each one flies off a little to the side of the line to the camera.
 * place is read before it is set, as on the disc (lqc2 of its slot in front of
 * the first vaddx): each lane is put in by itself, and its w is what was there.
 */
void platform_burst_smoke_spawn(Moby *moby, f32 size) {
    vu0_q center;
    vu0_q place;
    vu0_q speed;
    vu0_q away;
    s32 i;

    center = moby->position;
    for (i = 0; i < 4; i++) {
        s32 turn = 1;
        f32 yaw = yaw_to(&center, camera_position[0]);
        f32 side;
        f32 force;
        f32 pitch;
        s32 time;
        Smoke *smoke;

        /* A point on the side of the object. */
        place = vu0_set_x(place, vu0_const_x(0x3F99999A));
        side = rand_range_signed_pal(size * -0.8f, size * 0.8f);
        place = vu0_set_y(place, vu0_float_x(side));
        place = vu0_set_z(place, vu0_const_x(0xBF333333));
        turn_both(&place, moby->axes, up_axis(), (f32)i * 1.5707964f);
        place = vu0_add(place, center);

        /* Away from the camera, and a little up. */
        force = rand_range_pal(size * 0.5f * 0.020000001f, size * 0.020000001f);
        pitch = rand_range_signed_pal(0.0f, 1.3962634f);
        yaw = angle_add_pal(yaw, rand_range_signed_pal(0.0f, 1.5707964f));
        away = vector_from_angles_pal(D_00223AD0, force, yaw, pitch);
        speed = away;
        speed = vu0_add_xyz(speed, drift());
        turn = -turn;
        smoke = particle_spawn_drifting_smoke(&place, 0.0f, 1.0f, 1.01f, size * 0.5f * 210000.0f, turn, &speed, 0x307F7F7F, 0);
        if (smoke != 0) {
            SmokeData *data;

            smoke->color = 0x40404040;
            smoke->blend = 0x48;
            smoke->kind = 0x34;
            smoke->life = (rand_int_pal(0x14, 0x28) * 5 + 2) / 6;
            data = &smoke->data;
            time = (rand_int_pal(1, 10) * 5 + 2) / 6;
            smoke->speed = vu0_set_w(smoke->speed, vu0_w_float((f32)time));
            data->kind = 3;
            data->alpha = 0x7F;
            data->time = smoke->life;
            smoke->texture = *particle_texture_table[0x5B];
        }
    }
}
