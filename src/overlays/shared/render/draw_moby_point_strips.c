/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    f32 u;
    f32 v;
} TexCoord;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q axes[3];
} Moby;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void quad_draw_transformed(void *, vu0_q *, s32);
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    TexCoord *texcoords;
} quad_colors;
extern u8 strip_texcoord_sets[];
extern vu0_q camera_position;

/* An entry of a table of 0x20 byte entries. */
static __inline__ const TexCoord *entry(const u8 *table, s32 index) {
    return (const TexCoord *)(table + index * 0x20);
}

/* The strip's texture coordinates, scrolled. */
static __inline__ void set_texcoords(const TexCoord *base, f32 u) {
    s32 i;

    for (i = 0; i < 4; i++) {
        quad_colors.texcoords[i].u = base[i].u + u;
        quad_colors.texcoords[i].v = base[i].v + 0.0f;
    }
}

/* The colours of the four corners. */
static __inline__ void set_colors(u32 a, u32 b, u32 c, u32 d) {
    quad_colors.colors[0] = a;
    quad_colors.colors[1] = b;
    quad_colors.colors[2] = c;
    quad_colors.colors[3] = d;
}

/* A corner of the strip: x and z, 0 in y and w. */
static __inline__ vu0_q corner(f32 x, f32 z) {
    vu0_q low = vu0_pair_mixed(x, 0);
    vu0_q high = vu0_pair_mixed(z, 0);

    return vu0_join(low, high);
}

/* The strip's four corners; their w stays. */
static __inline__ void set_corners(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        f32 x = i < 2 ? 0.0f : 1.0f;
        f32 z = (i & 1) ? 1.0f : -1.0f;

        quad_corners[i] = vu0_set_xyz(quad_corners[i], corner(x, z));
    }
}

/* A point turned by an object's axes and moved to its position. */
static __inline__ vu0_q placed(vu0_q v, vu0_q first, const vu0_q *axes, vu0_q origin) {
    s32 acc;

    v = vu0_turn4_row(v, first, axes[1], axes[2], vu0_unit_r(), acc);
    v = vu0_add_xyz(v, origin);
    return vu0_set_w(v, vu0_unit_r());
}

/* Draws one textured strip that faces the camera at each of an object's points. */
void draw_moby_point_strips(Moby *moby, const vu0_q *points, s32 count, u32 near_color, u32 far_color, s32 texture,
                       f32 width, f32 height, f32 scroll) {
    vu0_q m[4];
    vu0_q eye, axis, side, upright;
    s32 acc;
    s32 i;

    axis = vu0_scale_xyz(moby->axes[0], vu0_const_x(0xBF800000));
    eye = vu0_sub_xyz(camera_position, moby->position);
    side = vu0_cross_acc(eye, axis, eye, acc);
    /* The axis made as long as the strip is high. */
    {
        vu0_q r, ones, sum, saved[2];
        s32 nonzero, q;

        ones = vu0_ones();
        sum = vu0_sum_acc(vu0_mul(axis, axis), ones, acc);
        saved[0] = sum;
        /* On one line: the assembler puts nops before a vrsqrt that starts one. */
        r = axis; nonzero = vu0_resize_test(height, sum, q);
        if (nonzero) {
            vu0_resize_product(axis, r, q);
        } else {
            axis = vu0_clear_xyz(axis);
        }
    }
    upright = axis;
    axis = vu0_resize_at_acc(&side, width, &acc);
    m[0] = upright;
    m[1] = eye;
    m[2] = axis;
    m[3] = vu0_zero_r();
    ((f32 *)&m[0])[3] = 0.0f;
    ((f32 *)&m[1])[3] = 0.0f;
    ((f32 *)&m[2])[3] = 0.0f;
    gs_set_texture(&quad_corners, texture);
    gs_set_blend_mode(&quad_corners, 0, 1, 1);
    set_texcoords(entry(strip_texcoord_sets, 3), scroll);
    set_colors(near_color, near_color, far_color, far_color);
    set_corners();
    for (i = 0; i < count; i++) {
        const vu0_q *axes = moby->axes;

        m[3] = placed(points[i], moby->axes[0], axes, moby->position);
        quad_draw_transformed(&quad_corners, m, 1);
    }
}
