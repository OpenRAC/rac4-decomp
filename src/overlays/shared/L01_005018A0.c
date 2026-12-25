/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct Moby Moby;
typedef struct Vars {
    u8 pad0[0x1D8];
    Moby *f1D8;
} Vars;
struct Moby {
    vu0_q f0;
    vu0_q pos;
    u8 f20;
    u8 pad21[0x48];
    u8 f69;
    u8 pad6A[0x42];
    Vars *fAC;
    u8 padB0[0x48];
    f32 fF8;
};

typedef struct Data {
    u8 pad0[0x10];
    Moby *f10;
} Data;

typedef struct Player {
    u8 pad0[0x2EF0];
    Moby *f2EF0;
    s32 f2EF4;
} Player;

extern Player *hero_pointers[];
Data *func_0047BBD8(Moby *);
void func_L00_005F1778(Moby *, vu0_q *, s32);
f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
f32 math_atan2(f32, f32);
f32 angle_sub(f32, f32);

/* Stores a vector. */
static __inline__ void set_to(vu0_q *out, vu0_q v) {
    *out = v;
}

/* A vector scaled to length 1, by value. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    set_to(&r, v);
    vu0_normalize(&r);
    return r;
}

/* The quaternion of a turn about a unit axis; x has the sine and the cosine of half the angle. */
static __inline__ void quat_to(vu0_q *quat, const vu0_q *unit, const vu0_q *x) {
    *quat = vu0_sub_y_w(vu0_scale_xyz(*unit, *x), vu0_clear(), *x);
}

/* The quaternion of a turn about an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    quat_to(quat, &unit, &lanes);
}

/* A vector turned by a quaternion. */
static __inline__ void spin_to(vu0_q *out, const vu0_q *v, const vu0_q *quat) {
    *out = vu0_spin_back(*v, vu0_scale(*quat, vu0_root2_x()));
}

/* A vector turned about an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;

    axis_quat(&quat, axis, angle);
    spin_to(out, &in, &quat);
}

/* FAKEMATCH: the disc saves $s1, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
s32 func_L01_005018A0(Moby *moby, f32 *blend, vu0_q *out) __attribute__((register_precision(s1, 128)));

/* Where a gunner's shot goes: the target's place, turned around the vertical by the vehicle's own turn. */
s32 func_L01_005018A0(Moby *moby, f32 *blend, vu0_q *out) {
    vu0_q up[1];
    vu0_q target;
    vu0_q delta;
    Vars *vars;
    Data *data;
    vu0_q turned;
    f32 heading;
    s32 i;
    Player *player;

    if (moby->f69 != 3 || moby->f20 != 6) {
        return 0;
    }
    vars = moby->fAC;
    data = func_0047BBD8(vars->f1D8);
    if (blend != 0) {
        *blend = 0.5f;
    }
    func_L00_005F1778(data->f10, &target, 0);
    for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
        if (player != 0 && player->f2EF0 == data->f10 && player->f2EF4 == 0) {
            f32 height = collision_ground_height(target, 0, 0, 0.5f, 32.0f);

            if (height > 0.0f) {
                target = vu0_set_z(target, vu0_float_x(height + 0.1f));
            }
            break;
        }
    }
    delta = vu0_sub_xyz(target, moby->pos);
    heading = math_atan2(vec_x(delta), vec_y(delta));
    heading = angle_sub(vars->f1D8->fF8, heading);
    up[0] = vu0_rotated_axis();
    turn_about(&turned, delta, up[0], heading);
    *out = vu0_add_xyz(moby->pos, turned);
    return 1;
}
