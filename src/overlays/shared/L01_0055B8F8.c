/* cflags: @divpad -mvu0-use-vf0-vf13 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[8];
    vu0_q f70[2];
} BoltQuad;

extern u8 quad_corners[4];
extern vu0_q camera_position;
extern s32 random_next_int(void);
extern f32 rand_range(f32, f32);
extern void gfx_draw_textured_quad(void *, BoltQuad *, vu0_q *, s32);
extern void quad_set_texture_state(BoltQuad *, s32, s32, s32);

static __inline__ vu0_q turn(vu0_q v, const vu0_q *m, s32 *acc) {
    vu0_q out[1], r;

    r = vu0_turn4_acc(v, m, acc);
    out[0] = r;
    return r;
}

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ vu0_q edge(f32 z) {
    return join(vu0_pair_const_q(0, 0), vu0_pair_mixed(z, 1.0f));
}

static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ vu0_q back(vu0_q v) {
    return vu0_scale_xyz(v, vu0_const_x(0xBF800000));
}

static __inline__ vu0_q narrower(vu0_q v) {
    return vu0_scale_z(v, vu0_const_x(0x3F400000));
}

static __inline__ vu0_q minus(vu0_q a, const vu0_q *b) {
    return vu0_sub_xyz(a, *b);
}

/*
 * Draws a bolt from the start through the points as two ribbons that face the
 * camera, a core and a wider, fainter halo, narrower with each piece.
 */
void draw_lightning_bolt(vu0_q start, vu0_q *points, f32 u_offset, f32 u_step, u32 color, s32 count) {
    BoltQuad core;
    BoltQuad halo;
    vu0_q basis[4];
    vu0_q core_edge, halo_edge;
    vu0_q near_core, near_halo;
    f32 u0, u1;
    s32 i, spin_count;
    s32 acc;

    for (spin_count = 3; spin_count != -1; spin_count--) {
    }
    for (spin_count = 3; spin_count != -1; spin_count--) {
    }
    quad_set_texture_state(&core, 0x17, 1, 0x80);
    quad_set_texture_state(&halo, 0x17, 1, 0x80);
    core.color[0] = core.color[1] = color | 0x7F000000;
    halo.color[0] = halo.color[1] = color | 0x3F000000;
    {
        f32 size = rand_range(0.2f, 0.45f);

        near_core = edge(size);
        core_edge = near_core;
        near_halo = edge(size * 1.5f);
        halo_edge = near_halo;
    }
    if ((random_next_int() & 1) == 0) {
        f32 from = u_offset + 0.0f;
        f32 to = u_step + u_offset;

        core.uv[0] = from;
        core.uv[1] = 0.0f;
        core.uv[2] = from;
        core.uv[3] = 1.0f;
        core.uv[4] = to;
        core.uv[5] = 0.0f;
        core.uv[6] = to;
        core.uv[7] = 1.0f;
        halo.uv[0] = from;
        halo.uv[1] = 0.0f;
        halo.uv[2] = from;
        halo.uv[3] = 1.0f;
        halo.uv[4] = to;
        halo.uv[5] = 0.0f;
        halo.uv[6] = to;
        halo.uv[7] = 1.0f;
    } else {
        f32 from = u_offset + 0.0f;
        f32 to = u_step + u_offset;

        core.uv[0] = from;
        core.uv[1] = 1.0f;
        core.uv[2] = from;
        core.uv[3] = 0.0f;
        core.uv[4] = to;
        core.uv[5] = 1.0f;
        core.uv[6] = to;
        core.uv[7] = 0.0f;
        halo.uv[0] = from;
        halo.uv[1] = 1.0f;
        halo.uv[2] = from;
        halo.uv[3] = 0.0f;
        halo.uv[4] = to;
        halo.uv[5] = 1.0f;
        halo.uv[6] = to;
        halo.uv[7] = 0.0f;
    }
    {
        vu0_q along, side, across, view;

        view = camera_position;
        along = unit(vu0_sub_xyz(points[0], start));
        across = vu0_sub_xyz(view, start);
        across = vu0_cross_acc(across, along, across, acc);
        side = unit(across);
        basis[0] = along;
        basis[1] = vu0_cross_acc(along, side, along, acc);
        basis[2] = side;
        basis[3] = start;
    }
    core.v[0] = near_core;
    halo.v[0] = near_halo;
    core.v[1] = back(core.v[0]);
    halo.v[1] = back(halo.v[0]);
    core.v[0] = turn(core.v[0], basis, &acc);
    core.v[1] = turn(core.v[1], basis, &acc);
    halo.v[0] = turn(halo.v[0], basis, &acc);
    halo.v[1] = turn(halo.v[1], basis, &acc);
    for (i = 0; i < count - 1; i++) {
        vu0_q along, side, across, view, point, from, next;

        from = points[i];
        view = camera_position;
        next = points[i + 1];
        point = points[i];
        along = unit(vu0_sub_xyz(next, point));
        across = minus(view, &from);
        across = vu0_cross_acc(across, along, across, acc);
        side = unit(across);
        basis[0] = along;
        basis[1] = vu0_cross_acc(along, side, along, acc);
        basis[2] = side;
        core_edge = narrower(core_edge);
        halo_edge = vu0_set_z(halo_edge, vu0_float_x(vec_z(core_edge) * 1.5f));
        basis[3] = point;
        core.v[2] = core_edge;
        halo.v[2] = halo_edge;
        core.v[3] = back(core.v[2]);
        halo.v[3] = back(halo.v[2]);
        core.v[2] = turn(core.v[2], basis, &acc);
        core.v[3] = turn(core.v[3], basis, &acc);
        halo.v[2] = turn(halo.v[2], basis, &acc);
        halo.v[3] = turn(halo.v[3], basis, &acc);
        core.color[2] = core.color[3] = color | 0x7F000000;
        halo.color[2] = halo.color[3] = color | 0x3F000000;
        u0 = u_step * (i + 1);
        u1 = u0 + u_step;
        if (u0 >= 1.0f) {
            u0 -= 1.0f;
            u1 -= 1.0f;
        }
        u0 += u_offset;
        u1 += u_offset;
        core.uv[0] = u0;
        core.uv[2] = u0;
        core.uv[4] = u1;
        core.uv[6] = u1;
        halo.uv[0] = u0;
        halo.uv[2] = u0;
        halo.uv[4] = u1;
        halo.uv[6] = u1;
        gfx_draw_textured_quad(quad_corners, &core, 0, 0);
        gfx_draw_textured_quad(quad_corners, &halo, 0, 0);
        core.v[0] = core.v[2];
        core.v[1] = core.v[3];
        halo.v[0] = halo.v[2];
        halo.v[1] = halo.v[3];
    }
    basis[3] = points[count - 1];
    core_edge = narrower(core_edge);
    halo_edge = vu0_set_z(halo_edge, vu0_float_x(vec_z(core_edge) * 1.5f));
    core.v[2] = core_edge;
    halo.v[2] = halo_edge;
    core.v[3] = back(core.v[2]);
    halo.v[3] = back(halo.v[2]);
    core.v[2] = turn(core.v[2], basis, &acc);
    core.v[3] = turn(core.v[3], basis, &acc);
    halo.v[2] = turn(halo.v[2], basis, &acc);
    halo.v[3] = turn(halo.v[3], basis, &acc);
    core.color[2] = core.color[3] = color;
    halo.color[2] = halo.color[3] = color;
    u1 = u_step * (i + 1);
    u0 = u1 + u_step;
    if (u1 >= 1.0f) {
        u1 -= 1.0f;
        u0 -= 1.0f;
    }
    u1 += u_offset;
    u0 += u_offset;
    core.uv[0] = u1;
    core.uv[2] = u1;
    core.uv[4] = u0;
    core.uv[6] = u0;
    halo.uv[0] = u1;
    halo.uv[2] = u1;
    halo.uv[4] = u0;
    halo.uv[6] = u0;
    gfx_draw_textured_quad(quad_corners, &core, 0, 0);
    gfx_draw_textured_quad(quad_corners, &halo, 0, 0);
}
