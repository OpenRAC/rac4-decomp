/* cflags: @stackargs @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Target {
    u8 pad0[0xF0];
    f32 rot[3];
} Target;

typedef struct View {
    u8 pad0[0x390];
    vu0_q up;
} View;

typedef struct ShotOwner {
    s32 f0;
    u8 pad4[0x2EF0 - 4];
    Target *moby;
    u8 pad2EF4[0x2EFC - 0x2EF4];
    View *view;
} ShotOwner;

typedef struct Shot {
    vu0_q velocity;
    u8 pad10[0x20 - 0x10];
    u8 f20;
    u8 f21;
    u8 f22;
    u8 pad23[0x38 - 0x23];
    s32 f38;
    ShotOwner *owner;
    u8 pad40[4];
    s32 team;
    u8 pad48[0x50 - 0x48];
    vu0_q direction;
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
    u8 pad36[0x90 - 0x36];
    s32 owner;
    u8 pad94[0xAC - 0x94];
    Shot *vars;
    u8 padB0[0xB8 - 0xB0];
    Target *parent;
    u8 padBC[4];
    vu0_q basis[3];
} Moby;

extern Moby *moby_spawn(s32, s32);
extern f32 math_cos(f32);
extern f32 math_sin(f32);

/* Makes the three rows of the basis from the angles about x, y and z. */
static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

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

/* Makes the three rows of the basis from the third row and an up vector. */
static __inline__ void orient(Moby *part, vu0_q ahead, const ShotOwner *owner) {
    vu0_q *m = part->basis;

    m[2] = ahead;
    part->basis[1] = vu0_cross_xyz(m[2], owner->view->up, m[2]);
    ahead = m[2];
    part->basis[0] = vu0_cross_xyz(m[1], ahead, m[1]);
}

Moby *explosive_shot_spawn(vu0_q *pos, vu0_q *start, s32 a2, ShotOwner *owner, vu0_q *dir, s32 t1, s32 t2, s32 t3, s32 a8) STACK_ARGS;

/* Creates a shot at pos with its basis from the owner's target, turned so that the third row points against dir. */
Moby *explosive_shot_spawn(vu0_q *position, vu0_q *velocity, s32 a2, ShotOwner *hero, vu0_q *direction, s32 t1, s32 t2, s32 t3, s32 team) {
    Moby *moby = moby_spawn(0x108F, 0x80);
    Shot *shot;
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
    shot = moby->vars;
    moby->pos = *position;
    shot->velocity = *velocity;
    shot->direction = *direction;
    shot->f38 = a2;
    shot->f20 = t1;
    shot->f21 = t2;
    shot->f22 = t3;
    shot->owner = hero;
    shot->team = team;
    moby->owner = hero->f0;
    if (hero != 0) {
        moby->parent = hero->moby;
        euler_basis(moby, hero->moby->rot);
    } else {
        moby->parent = 0;
        z = vu0_rotated_axis();
        y = vu0_rotate_lanes(z);
        x = vu0_rotate_lanes(y);
        moby->basis[0] = x;
        moby->basis[2] = z;
        moby->basis[1] = y;
    }
    orient(moby, shot->velocity, hero);
    unit = *direction;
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
