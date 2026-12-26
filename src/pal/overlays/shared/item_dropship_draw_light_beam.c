/* cflags: @divpad -mvu0-use-vf0-vf12 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"


typedef struct {
    f32 u;
    f32 v;
} Uv;

/* One ring of the drawn body. */
typedef struct {
    s32 color;
    f32 x;
    f32 y;
    f32 z;
    Uv from;
    Uv to;
    s32 f20[3];
} Ring;

typedef struct {
    u8 pad00[0x23];
    u8 shown;
} Mark;

typedef struct {
    u8 pad0000[0x2662];
    u8 lit;
    u8 pad2663[0x2EF0 - 0x2663];
    Mark *mark;
} Owner;

typedef struct {
    u8 pad00[0x2C];
    s32 time;
    Owner *owner;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern s32 current_level;
extern s32 game_frame_count;
extern vu0_q *D_L00_00222350;
extern u32 *D_L00_00222354;
extern void *D_L00_00222358;
extern s32 D_00221388;
extern vu0_q camera_basis[];
extern u8 strip_texcoord_sets_pal[];
extern vu0_q unit_square_corners_pal[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void draw_buffers_submit_quad_pal(void *, s32);
extern void copy_aligned(void *, void *, s32);
extern u32 color_mix_pal(u32, u32, f32);
extern void draw_glow_tube(void *, vu0_q *, Ring *, s32, f32, f32, s32, s32, s32, s32);

/* An entry of a table of 0x20 byte entries. */
static __inline__ u8 *entry(u8 *table, s32 index) {
    return table + index * 0x20;
}

/* The second half of a vector with nothing in z and w. */
static __inline__ vu0_q no_height(void) {
    return vu0_z_const(0);
}

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The matrix of a beam: a moby's axes turned a quarter about y, at a point a little to its side. */
static __inline__ void beam_matrix(vu0_q *out, vu0_q *angle, const vu0_q *basis, const vu0_q *position) {
    vu0_q turn[4];
    vu0_q x, y, z, w;
    s32 acc;

    out[0] = basis[0];
    out[1] = basis[1];
    out[2] = basis[2];
    out[3] = vu0_unit_r();
    angle[0] = vu0_join(vu0_xy_const(0, 0x3FC90FDB), no_height());
    x = out[0];
    y = out[1];
    z = out[2];
    w = out[3];
    vu0_store_unit(&turn[3]);
    {
        f32 sc[2];
        s32 vf15;
        f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
        vu0_q lanes;

        lanes = vu0_call_c60(((const f32 *)angle)[0], vf15);
        sc[0] = vec_x(lanes);
        sc[1] = vec_x(__builtin_prot3w(lanes));
        sx = sc[0];
        cx = sc[1];
        lanes = vu0_call_c60(((const f32 *)angle)[1], vf15);
        sc[0] = vec_x(lanes);
        sc[1] = vec_x(__builtin_prot3w(lanes));
        sy = sc[0];
        cy = sc[1];
        lanes = vu0_call_c60(((const f32 *)angle)[2], vf15);
        sc[0] = vec_x(lanes);
        sc[1] = vec_x(__builtin_prot3w(lanes));
        sz = sc[0];
        cz = sc[1];
        sxsy = sx * sy;
        cxsy = cx * sy;
        turn[0] = make_row(cy * cz, cy * sz, -sy);
        turn[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
        turn[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
    }
    out[0] = vu0_turn4_row(turn[0], x, y, z, w, acc);
    out[1] = vu0_turn4_row(turn[1], x, y, z, w, acc);
    out[2] = vu0_turn4_row(turn[2], x, y, z, w, acc);
    out[3] = vu0_turn4_row(turn[3], x, y, z, w, acc);
    out[3] = vu0_join(vu0_xy_const(0, 0xBE99999A), no_height());
    out[3] = vu0_turn_acc(out[3], basis, acc);
    out[3] = vu0_add_xyz(out[3], *position);
}

/* The camera's axes, scaled, and put a little in front of a point. */
static __inline__ void face(const vu0_q *position, vu0_q *out, vu0_q size, f32 distance) {
    vu0_q x, y, z;
    s32 acc;

    x = camera_basis[0];
    y = camera_basis[1];
    z = camera_basis[2];
    y = vu0_scale_xyz(y, size);
    z = vu0_scale_xyz(z, size);
    out[3] = vu0_set_w(vu0_add_xyz(vu0_resize_acc(x, distance, acc), *position), vu0_w_bits(0x3F800000));
    out[1] = y;
    out[2] = z;
    out[0] = x;
}

/* A corner of the unit square. */
static __inline__ vu0_q corner(s32 i) {
    return unit_square_corners_pal[i];
}

/* A point turned and moved by a matrix, whose first row is given apart. */
static __inline__ void place_point(vu0_q *out, vu0_q v, vu0_q first, const vu0_q *m) {
    vu0_q point[1];
    s32 acc;

    point[0] = vu0_turn4_row(v, first, m[1], m[2], m[3], acc);
    *out = point[0];
}

/* Draws a square at a point, turned to the camera. */
static __inline__ void draw_square(const vu0_q *position, vu0_q size, f32 distance) {
    vu0_q m[4];
    s32 i;

    face(position, m, size, distance);
    for (i = 0; i < 4; i++) {
        const vu0_q *rows = m;

        place_point(&D_L00_00222350[i], corner(i), rows[0], rows);
    }
    draw_buffers_submit_quad_pal(&D_L00_00222350, 1);
}

/* Sets the colour of the square's four corners. */
static __inline__ void set_color(u32 color) {
    D_L00_00222354[0] = color;
    D_L00_00222354[1] = color;
    D_L00_00222354[2] = color;
    D_L00_00222354[3] = color;
}

/* Draws the glow in front of a point, which fades with the beam. */
static __inline__ void draw_glow(const vu0_q *place, const Vars *vars) {
    vu0_q at, flat;

    copy_aligned(D_L00_00222358, entry(strip_texcoord_sets_pal, 3), 0x20);
    gs_set_texture_pal(&D_L00_00222350, 0x31);
    gs_set_blend_mode(&D_L00_00222350, 1, 1, 1);
    set_color(color_mix_pal(0xFF208020, 0x208020, vars->time / 15.0f));
    flat = vu0_xy_const(0, 0);
    at = vu0_add_xyz(*place, vu0_join(flat, vu0_z_const(0xC0E00000)));
    draw_square(&at, vu0_const_x(0x3F800000), -0.1f);
}

/* Draws a beam's body in one of its phases. */
void item_dropship_draw_light_beam(Moby *moby) {
    Uv from, to;
    vu0_q m[4];
    vu0_q angle[1];
    Vars *vars;

    if (current_level != 1 && current_level != 0x15) {
        return;
    }
    vars = moby->vars;
    from.u = 0.0f;
    from.v = 0.0f;
    to.u = 5.0f;
    to.v = 5.0f;
    beam_matrix(m, angle, moby->basis, &moby->position);
    {
        Ring rings[2];
        s32 time;

        rings[0].y = rings[0].z = 0.1f;
        rings[0].x = 6.4f;
        rings[0].color = 0xFF208020;
        rings[0].f20[0] = 0;
        rings[0].f20[2] = 0;
        rings[0].f20[1] = 0;
        rings[0].from = from;
        rings[0].to = to;
        rings[1].y = rings[1].z = 4.1f;
        rings[1].x = 15.0f;
        rings[1].color = 0x208020;
        rings[1].f20[0] = 0;
        rings[1].f20[2] = 0;
        rings[1].f20[1] = 0;
        rings[1].from = from;
        rings[1].to = to;
        time = vars->time;
        if (time > 0x78) {
            return;
        }
        if (time > 0x74) {
            return;
        }
        if (time > 0x64 || time == -0x50) {
            rings[0].color = color_mix_pal(0xFF208020, 0x208020, (abs_asm(time) - 100.0f) / 40.0f);
        } else if (time > 0x3C) {
            rings[0].color = 0xFF208020;
            rings[1].color = color_mix_pal(0xFF208020, 0x208020, (vars->time - 60.0f) / 40.0f);
        } else if (time > 0xF) {
            vars->owner->mark->shown = 0;
            vars->owner->lit = 1;
            rings[0].color = 0xFF208020;
            rings[1].color = 0xFF208020;
            rings[1].z -= (1.0f - (vars->time - 15.0f) / 45.0f) * 4.0f;
            rings[1].y = rings[1].z;
        } else if (time > 1) {
            vars->owner->lit = 1;
            rings[0].color = 0xFF208020;
            rings[1].color = 0xFF208020;
            rings[1].z = 0.1f;
            rings[1].y = 0.1f;
            rings[1].x = 15.0f - (1.0f - vars->time / 15.0f) * 8.6f;
            draw_glow(&m[3], vars);
        } else if (time == 1) {
            if (vars->owner != 0) {
                vars->owner->lit = 1;
                rings[0].color = 0xFF208020;
                rings[1].color = 0xFF208020;
                rings[1].z = 0.1f;
                rings[1].y = 0.1f;
                rings[1].x = 15.0f - (1.0f - vars->time / 15.0f) * 8.6f;
                draw_glow(&m[3], vars);
            }
        }
        draw_glow_tube(&D_00221388, m, rings, 2, (game_frame_count % 60) / 60.0f, 0.0f, 0x20, 1, 0x10, 1);
    }
}
