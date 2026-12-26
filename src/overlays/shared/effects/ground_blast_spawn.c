/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Shot {
    vu0_q start;
    u8 pad10[0x20 - 0x10];
    u8 has_effects;
    u8 f21;
    u8 pad22[0x34 - 0x22];
    f32 damage;
    u8 pad38[0x3C - 0x38];
    s32 f3C;
    s32 owner;
    u8 pad44[0x50 - 0x44];
    vu0_q dir;
} Shot;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[0x32 - 0x31];
    s16 f32_;
    u16 mode_flags;
    u8 pad36[0xAC - 0x36];
    Shot *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
} Moby;

extern Moby *moby_spawn(s32, s32);
extern f32 math_cos(f32);
extern f32 math_sin(f32);

/* Turns the three rows of m by the quaternion q. */
static __inline__ void spin_basis(vu0_q *m, vu0_q q) {
    vu0_q rows[3];
    vu0_q x, y, z;
    s32 state, acc;

    vu0_quat_rows(rows, q, state, acc);
    x = m[0];
    y = m[1];
    z = m[2];
    m[0] = vu0_quat_turn_row(x, state, acc);
    m[1] = vu0_quat_turn_row(y, state, acc);
    m[2] = vu0_quat_turn_row(z, state, acc);
}

/* Creates a class 0x2562 blast moby at pos, storing the start vector, owner values, damage,
   direction and two flags, and turns its basis so that the third row points against dir. Returns
   0 when there is no free moby. */
Moby *ground_blast_spawn(vu0_q *pos, vu0_q *start, s32 value_3c, s32 owner, f32 damage, vu0_q *dir, s32 with_effects, s32 flag_21) {
    Moby *moby = moby_spawn(0x2562, 0x80);
    Shot *vars;
    vu0_q *m;
    vu0_q unit, up, back, axis, x, y, z;
    f32 half;
    s32 acc;

    if (moby == 0) {
        return 0;
    }
    moby->state = 0;
    moby->mode_flags |= 0x100;
    moby->f32_ = 0xFF;
    moby->f30 = 0xFF;
    vars = moby->vars;
    moby->pos = *pos;
    vars->start = *start;
    vars->dir = *dir;
    vars->f3C = value_3c;
    vars->owner = owner;
    vars->damage = damage;
    vars->has_effects = with_effects;
    vars->f21 = flag_21;
    z = vu0_rotated_axis();
    y = vu0_rotate_lanes(z);
    x = vu0_rotate_lanes(y);
    moby->basis[0] = x;
    moby->basis[2] = z;
    moby->basis[1] = y;
    unit = *dir;
    vu0_normalize(&unit);
    m = moby->basis;
    up = m[2];
    back = vu0_scale_xyz(unit, vu0_const_x(0xBF800000));
    axis = vu0_cross_acc(up, back, up, acc);
    {
        vu0_q saved[2];
        vu0_q sum = vu0_sum_acc(vu0_mul(up, back), vu0_ones(), acc);

        saved[0] = sum;
        half = vu0_read_x(sum) * 0.5f;
    }
    axis = vu0_scale_xyz(axis, vu0_float_x(math_sin(half)));
    axis = vu0_set_w(axis, vu0_w_float(math_cos(half)));
    spin_basis(m, axis);
    return moby;
}
