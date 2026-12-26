/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct Sway {
    u8 pad0[0x10];
    vu0_q spin;
    vu0_q target;
    vu0_q *points;
    u8 pad34[0x4C - 0x34];
    f32 rate;
    u8 pad50[0x59 - 0x50];
    u8 first;
    u8 second;
    u8 pad5B;
    u8 kind;
} Sway;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xAC - 0x20];
    Sway *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
} Moby;

extern vu0_q gravity_get_direction(vu0_q, s32);
extern void quat_add_limited_spin(Moby *, vu0_q *, vu0_q *);
extern void quaternion_keep_twist_about_axis(Moby *, vu0_q *, vu0_q *);

/* v scaled to length 1. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The cross product of two vectors, given by address. */
static __inline__ void cross_at(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q x = *a, y = *b;

    *out = vu0_cross_xyz(y, x, y);
}

/* A vector in memory of its own. */
typedef struct Vector {
    vu0_q q;
} Vector;

/* Swings a moby about its hold point towards its target and keeps that point in place. With two hold points the point
   is the middle between them, and the moby also turns about the line that joins them. The address of the basis is a
   number there: the disc loads its second row only behind the store to the stack. */
void moby_debris_swing_about_hold(Moby *moby) {
    Sway *vars = moby->vars;
    vu0_q pivot, before, after, up;
    vu0_q dir;
    Vector side;
    Vector axis;
    s32 acc;

    if (vars->kind >= 2) {
        u32 where;
        vu0_q *m;
        vu0_q *points = vars->points;
        vu0_q to = points[vars->second], from = points[vars->first];

        pivot = vu0_lerp_acc(from, to, vu0_const_x(0x3F000000), acc);
        axis.q = vu0_sub_xyz(from, to);
        where = (u32)moby->basis;
        m = (vu0_q *)where;
        axis.q = vu0_turn_acc(axis.q, m, acc);
    } else {
        pivot = vars->points[vars->first];
    }
    before = vu0_turn_acc(pivot, moby->basis, acc);
    up = gravity_get_direction(moby->pos, 1);
    dir = vu0_sub_xyz(pivot, vars->target);
    dir = vu0_turn_self(dir, moby->basis);
    dir = unit_of(dir);
    cross_at(&side.q, &up, &dir);
    side.q = vu0_resize_at(&side.q, vars->rate);
    quat_add_limited_spin(moby, &vars->spin, &side.q);
    if (vars->kind >= 2) {
        quaternion_keep_twist_about_axis(moby, &vars->spin, &axis.q);
    }
    {
        vu0_q *m = moby->basis;
        vu0_q rows[3];
        vu0_q x, y, z;

        vu0_quat_rows_held(rows, vars->spin, acc);
        x = m[0];
        y = m[1];
        z = m[2];
        m[0] = vu0_turn_row(x, rows[0], rows[1], rows[2], acc);
        m[1] = vu0_turn_row(y, rows[0], rows[1], rows[2], acc);
        m[2] = vu0_turn_row(z, rows[0], rows[1], rows[2], acc);
    }
    after = vu0_turn_acc(pivot, moby->basis, acc);
    moby->pos = vu0_sub_xyz(moby->pos, vu0_sub_xyz(after, before));
}
