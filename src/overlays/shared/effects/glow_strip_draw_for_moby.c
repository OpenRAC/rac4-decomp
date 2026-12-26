/* cflags: @divpad -G16 -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q up;
    u8 pad10[0x460];
} View;

/* What a strip is drawn from: its points, their colours and their places in the picture. */
typedef struct {
    vu0_q *points;
    u32 *colors;
    f32 (*places)[4];
} DrawContext;

typedef struct {
    u8 pad00[0x34];
    f32 share;
} GlowVars;

typedef struct {
    u8 pad00[0xAC];
    GlowVars *vars;
} Moby;

extern s32 current_view;
extern DrawContext quad_corners;
extern vu0_q camera_position[];
extern View D_00230450[];
extern f32 rand_angle(void);
extern void view_project_points(void *, void *, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* The matrix of an object at a point that looks to another point. */
static __inline__ void look(vu0_q *m, vu0_q from, vu0_q to, vu0_q up) {
    vu0_q front = unit_of(vu0_sub_xyz(to, from));
    vu0_q side = unit_of(cross(up, front));

    m[3] = from;
    m[0] = front;
    m[1] = side;
    m[2] = cross(front, side);
}

/* A direction made of three numbers. */
static __inline__ vu0_q row_of(f32 x, f32 y, f32 z) {
    vu0_q xy = vu0_quad_floats(x, y);

    return vu0_join(xy, vu0_z_and_zero(z));
}

/* The matrix of a turn round an axis. */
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

/* Turns the four rows of a matrix by another one. */
static __inline__ void turn_all(vu0_q *m, const vu0_q *by, s32 *acc) {
    vu0_q a = m[0], b = m[1], c = m[2], d = m[3];

    m[0] = vu0_turn_clear(a, by[0], by[1], by[2], *acc);
    m[1] = vu0_turn_clear(b, by[0], by[1], by[2], *acc);
    m[2] = vu0_turn_clear(c, by[0], by[1], by[2], *acc);
    m[3] = vu0_turn_clear(d, by[0], by[1], by[2], *acc);
}

/* Puts a matrix at a point. */
static __inline__ void set_place(vu0_q *m, vu0_q point) {
    m[3] = point;
    m[3] = vu0_set_w(m[3], vu0_vf0);
}

/* Builds the strip of a flat glow that faces the camera at a random turn: eleven points in two runs, their colours,
   of which two take the object's share of the light given, and their places in the picture, which it moves along. */
void glow_strip_draw_for_moby(Moby *moby, vu0_q position, f32 width, f32 height, s32 light, f32 shift) {
    vu0_q m[4];
    s32 acc;
    vu0_q point, x_axis, y_axis, z_axis;
    s32 i;
    f32 y;
    u32 dark, bright;

    GlowVars *vars = moby->vars;

    look(m, position, camera_position[0], D_00230450[current_view].up);
    {
        vu0_q spin[3];
        f32 angle = rand_angle();

        spin_matrix(spin, unit_of(vu0_sub_xyz(camera_position[0], position)), angle);
        turn_all(m, spin, &acc);
        m[1] = vu0_scale_xyz(m[1], vu0_float_x(width));
        m[2] = vu0_scale_xyz(m[2], vu0_float_x(height));
    }
    set_place(m, position);
    light = light * vars->share;
    dark = 0x808080;
    bright = (light << 24) | 0x6080C0;
    y = -2.0f;
    for (i = 0; i < 6; i++) {
        vu0_q r[1];

        if ((i ^ 1) & 1) {
            y += 1.0f;
        }
        point = vu0_join(vu0_quad_floats(width * 0.25f, y), vu0_pair_mixed((i & 1) ? 0.0f : 1.0f, 0x3F800000));
        x_axis = m[0];
        y_axis = m[1];
        z_axis = m[2];
        r[0] = vu0_turn4_row(point, x_axis, y_axis, z_axis, m[3], acc);
        quad_corners.points[i] = r[0];
    }
    for (; i < 11; i++) {
        vu0_q r[1];

        if (i & 1) {
            y -= 1.0f;
        }
        point = vu0_join(vu0_quad_floats(width * 0.25f, y), vu0_pair_mixed((i & 1) ? 0.0f : -1.0f, 0x3F800000));
        x_axis = m[0];
        y_axis = m[1];
        z_axis = m[2];
        r[0] = vu0_turn4_row(point, x_axis, y_axis, z_axis, m[3], acc);
        quad_corners.points[i] = r[0];
    }
    view_project_points(quad_corners.points, quad_corners.places, 11);
    for (i = 0; i < 11; i++) {
        quad_corners.colors[i] = dark;
    }
    quad_corners.places[1][2] += shift;
    quad_corners.places[3][2] += shift;
    quad_corners.colors[3] = bright;
    quad_corners.colors[7] = bright;
}
