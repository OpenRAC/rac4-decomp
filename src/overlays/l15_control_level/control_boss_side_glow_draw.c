/* cflags: @divpad -mvu0-use-vf0-vf12 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x108];
    Moby *body;
    u8 pad10C[0x2D8];
    s32 left;
} Vars;

struct Moby {
    u8 pad0[0xAC];
    Vars *vars;
};

extern s32 game_frame_count;
extern s32 D_002224A8;
extern u8 control_boss_side_glow_shell_params[];
extern void draw_sphere(void *, vu0_q *, s32, f32, u32, s32, s32, f32, f32);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern s32 rand_below(s32);
extern void round_shell_draw(void *, vu0_q *, void *, s32, f32);

/* A row of a matrix from its three numbers. */
static __inline__ vu0_q row_of(f32 x, f32 y, f32 z) {
    vu0_q xy = vu0_quad_floats(x, y);

    return vu0_join(xy, vu0_z_and_zero(z));
}

/* The three rows of a turn by three angles. */
static __inline__ void set_turn(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    vu0_q vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q x, y, z, lanes;

    lanes = vu0_call_c60_vf(angle[0], vf15);
    sc[0] = sx = vec_x(lanes);
    sc[1] = cx = vec_x(__builtin_prot3w(lanes));
    lanes = vu0_call_c60_vf(angle[1], vf15);
    sc[0] = sy = vec_x(lanes);
    sc[1] = cy = vec_x(__builtin_prot3w(lanes));
    lanes = vu0_call_c60_vf(angle[2], vf15);
    sc[0] = sz = vec_x(lanes);
    sc[1] = cz = vec_x(__builtin_prot3w(lanes));
    sxsy = sx * sy;
    cxsy = cx * sy;
    x = row_of(cy * cz, cy * sz, -sy);
    y = row_of(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    z = row_of(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
    m[0] = x;
    m[1] = y;
    m[2] = z;
}

/* Moves a point by a vector. */
static __inline__ void move_by(vu0_q *to, vu0_q v) {
    vu0_q local[1];

    local[0] = v;
    *to = vu0_add(*to, local[0]);
}

/* Draws the flickering muzzle glow of one of a vehicle's two sides. */
void control_boss_side_glow_draw(Moby *moby) {
    vu0_q m[4];
    f32 angle[4];
    vu0_q turn[4];
    Vars *vars = moby->vars;
    f32 reach;
    f32 depth;
    f32 pulse;
    vu0_q away;
    vu0_q ten;
    s32 acc;

    moby_joint_world_matrix(vars->body, vars->left ? 9 : 8, m);
    if (vars->left) {
        depth = -20.0f;
        reach = 19.3f;
    } else {
        depth = 20.0f;
        reach = -19.3f;
    }
    angle[0] = -1.62f;
    angle[1] = (f32)(game_frame_count % 60) * 6.0f * 0.017453292f;
    angle[2] = 0.0f;
    angle[3] = 0.0f;
    vu0_store_unit(&turn[3]);
    {
        vu0_q x, y, z, w;

        set_turn(turn, angle);
        x = m[0];
        y = m[1];
        z = m[2];
        w = m[3];
        m[0] = vu0_turn4_row(turn[0], x, y, z, w, acc);
        m[1] = vu0_turn4_row(turn[1], x, y, z, w, acc);
        m[2] = vu0_turn4_row(turn[2], x, y, z, w, acc);
        m[3] = vu0_turn4_row(turn[3], x, y, z, w, acc);
    }
    away = vu0_join(vu0_xy_const(0, 0), vu0_z_float(reach));
    away = vu0_turn4_row(away, m[0], m[1], m[2], m[3], acc);
    move_by(&m[3], away);
    pulse = -(f32)(game_frame_count % 20) / 20.0f;
    ten = vu0_const_x(0x41200000);
    m[0] = vu0_scale_xyz(m[0], ten);
    m[1] = vu0_scale_xyz(m[1], ten);
    m[2] = vu0_scale_xyz(m[2], vu0_float_x(depth));
    draw_sphere(&D_002224A8, m, 43, pulse, rand_below(5) == 0 ? 0xFF123030 : 0xFF082020, 4, 0, 0.3f, 2.0f);
    round_shell_draw(&D_002224A8, m, control_boss_side_glow_shell_params, 4, 0.0f);
}
