/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* An area: the turn and size of its box, and its middle. */
typedef struct {
    vu0_q rows[3];
    vu0_q middle;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    f32 u, v;
} Place;

typedef struct {
    u8 pad00[0x5C];
    s32 sides;
    u8 pad60[4];
    f32 alpha;
    s32 color;
    u8 pad6C[0x78 - 0x6C];
    f32 radius;
    u8 pad7C[2];
    u8 round;
    u8 pad7F;
    s32 area;
} HillWallVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    HillWallVars *vars;
} Moby;

extern s32 game_frame_count;
extern vu0_q hill_wall_box_corners[];
vu0_q *hill_wall_box_corners_ptr = hill_wall_box_corners;
extern vu0_q *quad_corners;
extern s32 *quad_colors;
extern f32 *quad_uvs;
extern s32 draw_camera;
extern Cuboid *level_cuboids;
extern vu0_q camera_eye_position[];
extern s32 effect_sphere_is_visible(void *, const vu0_q *, f32, f32);
extern s32 lerp_int(s32, s32, f32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(a, b);

    saved[1] = vu0_sqrt_in_slot(vu0_sum_xyz(vu0_square(way), vu0_ones()), saved);
    return vu0_read_x(saved[1]);
}

/* How well something is seen: 1 up to 52 units, then less until 64. */
static __inline__ f32 fade_of(f32 far) {
    f32 fade;

    if (far < 52.0f) {
        fade = 1.0f;
    } else {
        register f32 range __asm__("$f2") = 12.0f; /* FAKEMATCH: a pin; local-alloc gives the shorter-lived 12.0f $f0 before the two bounds. */
        register f32 one __asm__("$f0") = 1.0f; /* FAKEMATCH: a pin; with 12.0f in $f2, 0.0f would come first and take $f0. */

        fade = (far - 52.0f) / range;
        fade = fmin_asm(fade, one);
        fade = fmax_asm(fade, 0.0f);
        fade = one - fade;
    }
    return fade;
}

/* A direction made of three numbers. */
static __inline__ vu0_q row_of(f32 x, f32 y, f32 z) {
    vu0_q xy = vu0_quad_floats(x, y);

    return vu0_join(xy, vu0_z_and_zero(z));
}

/* The direction up. */
static __inline__ vu0_q up_axis(void) {
    vu0_q r[1];

    r[0] = vu0_rotated_axis();
    return r[0];
}

/* The matrix of a turn round an axis. */
static __inline__ void spin_matrix(vu0_q *m, vu0_q axis, f32 angle) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes;
    f32 x, y, z, s, c, xx, yy, zz;
    vu0_q a, b, d;

    lanes = vu0_call_c60(angle, vf15);
    pair[0] = s = vec_x(lanes);
    pair[1] = c = vec_x(__builtin_prot3w(lanes));
    x = vec_x(axis);
    y = vec_y(axis);
    z = vec_z(axis);
    xx = x * x;
    yy = y * y;
    zz = z * z;
    m[0] = row_of(xx + (1.0f - xx) * c, x * y * (1.0f - c) + z * s, x * z * (1.0f - c) - y * s);
    m[1] = row_of(x * y * (1.0f - c) - z * s, yy + (1.0f - yy) * c, y * z * (1.0f - c) + x * s);
    m[2] = row_of(x * z * (1.0f - c) + y * s, y * z * (1.0f - c) - x * s, zz + (1.0f - zz) * c);
}

static __inline__ void put_sum(vu0_q *out, vu0_q a, vu0_q b) {
    *out = vu0_add_xyz(a, b);
}

/* Draws the wall of light round an area, a circle or a box: a strip that goes up from its edge and one that goes down. */
void hill_draw_wall(Moby *moby) {
    HillWallVars *vars = moby->vars;
    Cuboid *area = level_cuboids + vars->area;
    f32 scroll, fade, step, far;
    s32 color;
    s32 n, i, count;

    if (effect_sphere_is_visible(&draw_camera, &moby->position, 64.0f, vars->radius) == -1) {
        return;
    }
    scroll = (f32)(game_frame_count % 120) / 120.0f;
    fade = fade_of(distance(camera_eye_position[0], moby->position) - vars->radius);
    color = (vars->color & 0xFFFFFF) | (lerp_int(0, 0x40, vars->alpha * fade) << 24);
    gs_set_texture(&quad_corners, 0x20);
    gs_set_blend_mode(&quad_corners, 0, 1, 1);
    if (vars->round) {
        vu0_q m[3];
        vu0_q point;

        n = vars->sides;
        point = area->rows[0];
        spin_matrix(m, up_axis(), 6.2831855f / (f32)n);
        step = 16.0f / (f32)n;
        for (i = 0; i < n; i++) {
            put_sum(&quad_corners[i * 2], point, area->middle);
            quad_colors[i * 2] = color;
            quad_uvs[i * 4] = step * (f32)i + -8.0f;
            quad_uvs[i * 4 + 1] = scroll;
            point = vu0_turn_self(point, m);
        }
    } else {
        n = 4;
        step = 4.0f;
        for (i = 0; i < 4; i++) {
            s32 acc;

            quad_corners[i * 2] = vu0_turn_point_acc(hill_wall_box_corners_ptr[i], area->rows[0], area->rows[1], area->rows[2], area->middle, acc);
            quad_colors[i * 2] = color;
            quad_uvs[i * 4] = step * (f32)i + -8.0f;
            quad_uvs[i * 4 + 1] = scroll;
        }
    }
    quad_corners[n * 2] = quad_corners[0];
    quad_colors[n * 2] = quad_colors[0];
    *(Place *)&quad_uvs[n * 4] = *(Place *)&quad_uvs[n * 4 - 4];
    quad_uvs[n * 4] += step;
    count = (n + 1) * 2;
    for (i = 0; i < n; i++) {
        vu0_q up = vu0_scale_xyz(up_axis(), vu0_const_x(0x40400000));

        quad_corners[i * 2 + 1] = vu0_add_xyz(quad_corners[i * 2], up);
        quad_colors[i * 2 + 1] = color & 0xFFFFFF;
        quad_uvs[i * 4 + 2] = quad_uvs[i * 4];
        quad_uvs[i * 4 + 3] = quad_uvs[i * 4 + 1] + -0.4f;
    }
    quad_corners[n * 2 + 1] = quad_corners[1];
    quad_colors[n * 2 + 1] = quad_colors[1];
    *(Place *)&quad_uvs[n * 4 + 2] = *(Place *)&quad_uvs[n * 4 - 2];
    quad_uvs[n * 4 + 2] += step;
    draw_buffers_submit(&quad_corners, count, 1, 1);
    for (i = 0; i < n; i++) {
        vu0_q up = vu0_scale_xyz(up_axis(), vu0_const_x(0x3FC00000));

        quad_corners[i * 2 + 1] = vu0_sub_xyz(quad_corners[i * 2], up);
        quad_colors[i * 2 + 1] = color & 0xFFFFFF;
        quad_uvs[i * 4 + 2] = quad_uvs[i * 4];
        quad_uvs[i * 4 + 3] = quad_uvs[i * 4 + 1] + 0.4f;
    }
    quad_corners[n * 2 + 1] = quad_corners[1];
    quad_colors[n * 2 + 1] = quad_colors[1];
    *(Place *)&quad_uvs[n * 4 + 2] = *(Place *)&quad_uvs[n * 4 - 2];
    quad_uvs[n * 4 + 2] += step;
    draw_buffers_submit(&quad_corners, count, 1, 1);
}
