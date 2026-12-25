/* Not matching yet: SIZE ours 1700 / disc 1664 (tools/try_func.py func_00523B40 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad000[0xB0];
    f32 angle[4];
    u8 pad0C0[0x250 - 0xC0];
    vu0_q ground;
} Player;

extern f32 func_004539F0(f32, f32);

static __inline__ void euler_matrix(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q q;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    q = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sx = sc[0];
    cx = sc[1];
    q = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sy = sc[0];
    cy = sc[1];
    q = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    m[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    m[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
    vu0_store_axis(&m[3]);
}

static __inline__ vu0_q at_angle(f32 angle) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(pair[1], pair[0]), vu0_pair_const_q(0, 0));
}

static __inline__ vu0_q turn_by(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

static __inline__ vu0_q turn_acc(vu0_q v, const vu0_q *m, s32 *acc) {
    vu0_q r[1];

    r[0] = vu0_turn4_acc(v, m, acc);
    return r[0];
}

static __inline__ s32 is_tilted(vu0_q v) {
    s32 tilted = 0;

    if (vec_x(v) != 0.0f || vec_y(v) != 0.0f) {
        tilted = 1;
    }
    return (u8)tilted;
}

/* The heading of a player: the way it faces, laid flat along the ground it stands on when that is not level. */
f32 func_00523B40(Player *player) {
    vu0_q m[4];
    vu0_q start;
    vu0_q heading;
    vu0_q forward;
    s32 acc;

    start = vu0_set_xyz(start, at_angle(0.0f));
    euler_matrix(m, player->angle);
    forward = turn_acc(start, m, &acc);
    heading = forward;
    if (is_tilted(player->ground)) {
        f32 turn[4];
        f32 tilt[4];
        vu0_q ground;
        vu0_q east;

        ground = player->ground;
        qzero(turn);
        qzero(tilt);
        turn[2] = -func_004539F0(vec_x(ground), vec_y(ground));
        euler_matrix(m, turn);
        east = turn_acc(forward, m, &acc);
        ground = turn_acc(ground, m, &acc);
        tilt[1] = -func_004539F0(vec_z(ground), vec_z(ground));
        euler_matrix(m, tilt);
        east = turn_by(east, m);
        turn[2] = -turn[2];
        euler_matrix(m, turn);
        heading = turn_by(east, m);
    }
    return func_004539F0(vec_x(heading), vec_y(heading));
}
