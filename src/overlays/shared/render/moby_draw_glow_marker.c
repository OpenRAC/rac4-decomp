/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

extern s32 game_frame_count[1];
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    s32 uvs;
} quad_colors;

extern vu0_q camera_basis[];
extern u8 strip_texcoord_sets[];
extern vu0_q unit_square_corners[];
extern f32 math_sin(f32);
extern s32 color_mix(s32, s32, f32);
extern void gs_set_texture_by_lookup(void *, s32, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void draw_buffers_submit_quad(void *, s32);
extern void copy_aligned(s32, void *, s32);

/* Adds an offset to an address. */
static __inline__ u32 address(u32 base, u32 offset) {
    return base + offset;
}

/* A point 2.2 above another one. */
static __inline__ void above(vu0_q *out, const vu0_q *point) {
    *out = *point;
    *out = vu0_add_z(*out, vu0_const_x(0x400CCCCD));
}

/* A row made 0.4 times as long. */
static __inline__ vu0_q shrink(vu0_q v) {
    return vu0_scale_xyz(v, vu0_const_x(0x3ECCCCCD));
}

/* The camera's axes, made smaller, put a little in front of a point. */
static __inline__ void face(const vu0_q *position, vu0_q *out, f32 depth) {
    vu0_q x = camera_basis[0], y = camera_basis[1], z = camera_basis[2];
    vu0_q saved[2];

    y = shrink(y);
    z = shrink(z);
    out[3] = vu0_set_w(vu0_add_xyz(vu0_resize_in(x, -depth, saved), *position), vu0_w_bits(0x3F800000));
    out[1] = y;
    out[2] = z;
    out[0] = x;
}

/* Stores `v` transformed by the matrix as point `i`. */
static __inline__ void put(vu0_q *points, s32 i, vu0_q v, const vu0_q *m) {
    vu0_q point[1];

    point[0] = vu0_turn4(v, m);
    points[i] = point[0];
}

/* Draws a glow above a point that faces the camera and pulses between two colours, four times a second. */
void moby_draw_glow_marker(Moby *moby) {
    vu0_q m[4];
    vu0_q position;
    f32 depth = 0.0f;
    s32 color;
    s32 i;

    above(&position, &moby->position);
    color = color_mix(0x20204020, 0x80408040, (math_sin((f32)(game_frame_count[0] % 15) / 15.0f * 6.2831855f - 3.1415927f) + 1.0f) * 0.5f + depth);
    gs_set_texture_by_lookup(&quad_corners, 0x7565, 0);
    gs_set_blend_mode(&quad_corners, 0, 1, 1);
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
    copy_aligned(quad_colors.uvs, (void *)address((u32)strip_texcoord_sets, 0x60), 0x20);
    face(&position, m, depth);
    for (i = 0; i < 4; i++) {
        put(quad_corners, i, unit_square_corners[i], m);
    }
    draw_buffers_submit_quad(&quad_corners, 1);
}
