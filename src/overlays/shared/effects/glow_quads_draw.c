/* cflags: @divpad -G16 -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q *corners;
    s32 *colors;
    s32 tex;
} Square;

extern Square quad_corners;
extern vu0_q camera_basis[];
extern u8 strip_texcoord_sets[];
extern vu0_q unit_square_corners[];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit_quad(void *, s32);
extern void copy_aligned(s32, void *, s32);

static __inline__ u32 address(u32 base, u32 offset) {
    return base + offset;
}

/* The camera's axes made to a size, a little in front of a point. */
static __inline__ void face(const vu0_q *position, vu0_q *out, f32 size, f32 back) {
    vu0_q x = camera_basis[0], y = camera_basis[1], z = camera_basis[2];
    s32 acc;

    y = vu0_scale_xyz(y, vu0_float_x(size));
    z = vu0_scale_xyz(z, vu0_float_x(size));
    out[3] = vu0_set_w(vu0_add_xyz(vu0_resize_acc(x, -back, acc), *position), vu0_w_bits(0x3F800000));
    out[1] = y;
    out[2] = z;
    out[0] = x;
}

static __inline__ void put(vu0_q *points, s32 i, vu0_q v, const vu0_q *m) {
    vu0_q point[1];

    point[0] = vu0_turn4(v, m);
    points[i] = point[0];
}

/* Draws glows of one size that face the camera, each with its own colour. */
void glow_quads_draw(s32 count, vu0_q *points, s32 *colors, f32 size, f32 back) {
    s32 last = -1;
    s32 i, j;

    gs_set_texture(&quad_corners, 0xB);
    gs_set_blend_mode(&quad_corners, 0, 1, 1);
    copy_aligned(quad_corners.tex, (void *)address((u32)strip_texcoord_sets, 0x60), 0x20);
    for (i = 0; i < count; i++) {
        vu0_q m[4];
        s32 color = colors[i];

        if (color != last) {
            quad_corners.colors[0] = color;
            quad_corners.colors[1] = color;
            quad_corners.colors[2] = color;
            quad_corners.colors[3] = color;
            last = colors[i];
        }
        face(&points[i], m, size, back);
        for (j = 0; j < 4; j++) {
            put(quad_corners.corners, j, unit_square_corners[j], m);
        }
        draw_buffers_submit_quad(&quad_corners, 1);
    }
}
