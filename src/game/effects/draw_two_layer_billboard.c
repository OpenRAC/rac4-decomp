/* cflags: @divpad -mvu0-use-vf0-vf12 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "vu0_axis.h"
#include "names/game.h"
#include "names/game_data.h"

/* Texture coordinates of a corner. */
typedef struct {
    f32 u, v;
} TexCoord;

/* A matrix. */
typedef struct {
    vu0_q row[4];
} Matrix;

/* The camera. */
typedef struct {
    vu0_q position;
    u8 pad10[0x40 - 0x10];
    vu0_q up;
} Camera;

/* The points of a strip and their colours. */
extern struct {
    vu0_q *points;
    u32 *colors;
} D_00221270;
extern TexCoord *ribbon_strip_uvs;
extern Camera camera_position;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern void draw_arrays_submit(void *, s32, const void *, const void *, const void *, s32, s32);
extern void matrix_make_rotation_x_affine(vu0_q *, f32);
extern void matrix_make_rotation_x(vu0_q *, f32);

/* Turns a matrix about its own x axis. */
static __inline__ void turn_axis(vu0_q *m, s32 axis, f32 angle) {
    vu0_q rot[4];
    vu0_q x, y, z;
    s32 state, acc;

    x = m[0];
    y = m[1];
    z = m[2];
    vu0_store_unit(&rot[3]);
    vu0_quat_rows(rot, vu0_axis_quat_of(axis, angle), state, acc);
    m[0] = vu0_quat_row_by(27, x, y, z, state, acc);
    m[1] = vu0_quat_row_by(28, x, y, z, state, acc);
    m[2] = vu0_quat_row_by(29, x, y, z, state, acc);
}

/* A point by a matrix. */
static __inline__ vu0_q place_by(vu0_q v, Matrix m) {
    vu0_q saved[1];

    saved[0] = vu0_turn4(v, m.row);
    return saved[0];
}

/* A point by a matrix. */
static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q saved[1];

    saved[0] = vu0_turn4(v, m);
    return saved[0];
}

/* A vector of length 1. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* The same, its steps on one source line: the disc stores the sum behind vrsqrt here. */
static __inline__ vu0_q unit_line(vu0_q v) {
    vu0_normalize_line(&v);
    return v;
}

/* A vector times a scale. */
static __inline__ vu0_q scaled(vu0_q v, const vu0_q *scale) {
    return vu0_scale_xyz(v, *scale);
}

/* A point moved on. */
static __inline__ vu0_q moved(vu0_q v, const vu0_q *way) {
    return vu0_add_xyz(v, *way);
}

/* A point on the other side: its lanes times those of flip. */
static __inline__ vu0_q flipped(vu0_q v, const vu0_q *flip) {
    return vu0_mul_xyz(v, *flip);
}

/*
 * One corner of the strip: its place and its colour in both textures. The texture coordinates are y and z of the spoke,
 * made smaller and moved to the middle of the texture; the second texture's are turned as well. from is the caller's.
 */
#define CORNER(spoke)                                                                               \
    {                                                                                               \
        vu0_q spot, second, way;                                                                    \
                                                                                                    \
        {                                                                                           \
            *points = place_by(spoke, m);                                                           \
        }                                                                                           \
        points++;                                                                                   \
        *colors = 0x80808080;                                                                       \
        *tints = color;                                                                             \
        colors++;                                                                                   \
        way = scaled(spoke, &half);                                                                 \
        spot = moved(way, &centre);                                                                 \
        from = (f32 *)&spot;                                                                        \
        *spots = *(TexCoord *)(from + 1);                                                           \
        second = turned(way, ring);                                                                 \
        from = (f32 *)&second;                                                                      \
        *others = *(TexCoord *)(from + 1);                                                          \
        spots++;                                                                                    \
        others++;                                                                                   \
        tints++;                                                                                    \
    }

/* Draws a disc that faces the camera, once in each of two textures: the second is turned and has a colour of its own. */
void draw_two_layer_billboard(void *unused, const vu0_q *place, s32 texture, s32 tint, u32 color, f32 size, f32 zoom, f32 unused2,
                   f32 angle, f32 spin, f32 depth, s32 add) {
    vu0_q step[3];
    Matrix m;

    {
        vu0_q spot = *place;
        vu0_q up = camera_position.up;
        vu0_q x = unit_line(vu0_sub_xyz(camera_position.position, spot));
        vu0_q side;
        s32 acc;

        side = unit(vu0_cross_acc(x, up, x, acc));
        m.row[1] = side;
        m.row[2] = vu0_cross_acc(side, x, side, acc);
        m.row[0] = x;
        m.row[3] = spot;
    }
    matrix_make_rotation_x(step, -0.3926991f);
    if (angle != 0.0f) {
        turn_axis(m.row, 0, angle);
    }
    {
        vu0_q ring[4];
        vu0_q half = vu0_float_here(1.0f / zoom * 0.5f);
        vu0_q wide = vu0_float_here(size);
        vu0_q ones = vu0_pair_const_q(0x3F800000, 0x3F800000);
        vu0_q flip = vu0_lower_pair(ones, vu0_pair_const_q(0x3F800000, 0xBF800000));
        vu0_q spoke = vu0_join(vu0_pair_const(0, 0), ones);
        vu0_q near = vu0_pair_const_q(0, 0x3F000000);
        vu0_q centre = vu0_join(near, vu0_pair_const_q(0x3F000000, 0x3F800000));
        vu0_q ahead = vu0_scale_xyz(m.row[0], vu0_float_here(depth));
        vu0_q *points;
        u32 *colors, *tints;
        TexCoord *spots, *others;
        s32 i;

        m.row[3] = vu0_add_xyz(m.row[3], ahead);
        m.row[1] = vu0_scale_xyz(m.row[1], wide);
        m.row[2] = vu0_scale_xyz(m.row[2], wide);
        matrix_make_rotation_x_affine(ring, spin);
        ring[3] = centre;
        points = D_00221270.points;
        spots = ribbon_strip_uvs;
        colors = D_00221270.colors;
        tints = colors + 32;
        others = spots + 32;
        {
            f32 *from;

            CORNER(spoke);
        }
        spoke = vu0_turn_self(spoke, step);
        for (i = 0; i < 7; i++) {
            vu0_q other;
            f32 *from;

            CORNER(spoke);
            other = flipped(spoke, &flip);
            CORNER(other);
            spoke = vu0_turn_self(spoke, step);
        }
        {
            f32 *from;

            CORNER(spoke);
        }
    }
    gs_set_texture(&D_00221270, texture);
    gs_set_blend_mode(&D_00221270, 8, 2, 1);
    draw_buffers_submit(&D_00221270, 16, 1, 1);
    gs_set_texture(&D_00221270, tint);
    if (add) {
        gs_set_blend_mode(&D_00221270, 10, 1, 1);
    } else {
        gs_set_blend_mode(&D_00221270, 9, 1, 1);
    }
    draw_arrays_submit(&D_00221270, 16, D_00221270.points, D_00221270.colors + 32, ribbon_strip_uvs + 32, 1, 1);
}
