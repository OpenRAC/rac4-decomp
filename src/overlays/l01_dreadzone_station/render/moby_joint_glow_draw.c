/* cflags: @divpad -mvu0-use-vf0-vf14 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_frame_count;
extern s32 draw_camera;
extern void moby_joint_world_matrix(void *, s32, vu0_q *);
extern void moby_joint_world_position(void *, s32, vu0_q *);
extern void tube_draw(s32 *, vu0_q *, s32, s32, s32, s32, f32);

static __inline__ vu0_q row_of(f32 x, f32 y, f32 z) {
    vu0_q xy = vu0_quad_floats(x, y);

    return vu0_join(xy, vu0_z_and_zero(z));
}

/* The three rows of a turn about an axis. */
static __inline__ void spin_matrix(vu0_q *m, vu0_q axis, f32 angle) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes;
    f32 x, y, z, s, c;

    lanes = vu0_call_c60(angle, vf15);
    pair[0] = s = vec_x(lanes);
    pair[1] = c = vec_x(__builtin_prot3w(lanes));
    x = vec_x(axis);
    y = vec_y(axis);
    z = vec_z(axis);
    m[0] = row_of(x * x + (1.0f - x * x) * c, x * y * (1.0f - c) + z * s, x * z * (1.0f - c) - y * s);
    m[1] = row_of(x * y * (1.0f - c) - z * s, y * y + (1.0f - y * y) * c, y * z * (1.0f - c) + x * s);
    m[2] = row_of(x * z * (1.0f - c) + y * s, y * z * (1.0f - c) - x * s, z * z + (1.0f - z * z) * c);
}

/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q unit, f32 angle) {
    vu0_q vf15;
    vu0_q lanes = vu0_c60_apart_vf(angle * 0.5f, vf15);

    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q local[1];

    local[0] = vu0_turn4(v, m);
    return local[0];
}

/* Draws the flat glow behind the object, a little below its first joint. */
void moby_joint_glow_draw(u8 *moby) {
    vu0_q m[4];
    vu0_q spin[4];
    vu0_q pos;
    vu0_q small;
    vu0_q quat;
    vu0_q *turn;
    vu0_q *row;
    vu0_q dir;
    vu0_q front;
    u64 none;
    s32 acc;
    f32 angle;

    moby_joint_world_matrix(moby, 0, m);
    moby_joint_world_position(moby, 0, &pos);
    pos = vu0_add_xyz(turned(vu0_pack(vu0_pair_const(0, 0xBDCCCCCD), vu0_pair_const(0xBF8147AE, 0)), m), pos);
    pos = vu0_set_w(pos, vu0_w_bits(0x3F800000));
    moby_joint_world_matrix(moby, 0, m);
    none = vu0_pair_const(0, 0);
    angle = 0.0f;
    spin_matrix(spin, vu0_pack(vu0_pair_const(0x3F800000, 0), none), angle);
    vu0_store_unit(&spin[3]);
    small = vu0_const_x(0x3E99999A);
    m[0] = vu0_scale_xyz(m[0], small);
    m[1] = vu0_scale_xyz(m[1], small);
    m[2] = vu0_scale_xyz(m[2], vu0_const_x(0x3F800000));
    m[3] = pos;
    {
        vu0_q x = m[0], y = m[1], z = m[2], w = m[3];

        front = vu0_turn4_row(spin[0], x, y, z, w, acc);
        m[0] = front;
        m[1] = vu0_turn4_row(spin[1], x, y, z, w, acc);
        m[2] = vu0_turn4_row(spin[2], x, y, z, w, acc);
        m[3] = vu0_turn4_row(spin[3], x, y, z, w, acc);
    }
    row = &m[0];
    turn = &quat;
    dir = vu0_pack(vu0_pair_const(0, 0x3F800000), none);
    vu0_normalize_sum(&dir, vu0_sum_acc(vu0_mul(dir, dir), vu0_ones(), acc));
    axis_quat(turn, dir, 0.0f);
    *row = vu0_spin_back(front, vu0_scale(quat, vu0_root2_x()));
    tube_draw(&draw_camera, m, 0x20, 0xFFC06020, 2, 0, (f32)(((s32)moby + game_frame_count) % 120) / 120.0f);
}
