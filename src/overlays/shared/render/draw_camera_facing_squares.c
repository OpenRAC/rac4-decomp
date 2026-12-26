/* cflags: @divpad -G16 -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    vu0_q *corners;
    s32 *colors;
    void *tex;
} Square;

extern Square quad_draw_context_full;
extern vu0_q camera_basis[];
extern vu0_q facing_square_corners[];
extern u8 quad_texcoord_sets[];
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);

/* A vector scaled to a length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

/* Entry i of a table of 32 bytes each. */
static __inline__ u8 *entry(u8 *table, s32 i) {
    return table + i * 0x20;
}

/* Sets the rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q at) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = vu0_set_w(at, vu0_w_const(0x3F80));
}

/* A vector times a number. */
static __inline__ vu0_q scaled(vu0_q v, vu0_q size) {
    return vu0_scale_xyz(v, size);
}

/* The point at, moved along a direction. */
static __inline__ vu0_q moved(const vu0_q *at, vu0_q way, f32 length) {
    return vu0_add_xyz(resized(way, length), *at);
}

/* Corner i of the square. */
static __inline__ vu0_q corner(s32 i) {
    return facing_square_corners[i];
}

/* A point through a matrix. */
static __inline__ void turn(vu0_q *out, vu0_q v, const vu0_q *m) {
    vu0_q r[1];
    s32 acc;

    r[0] = vu0_turn4_row(v, m[0], m[1], m[2], m[3], acc);
    *out = r[0];
}

static __inline__ void place_square2(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q size, const vu0_q *at, f32 length) {
    set_rows(m, x, scaled(y, size), scaled(z, size), moved(at, x, length));
}

/* Draws count squares, turned to the camera, each at its point with its own color, size and offset towards the camera. */
void draw_camera_facing_squares(s32 count, vu0_q *positions, s32 *colors, f32 *sizes, f32 *depths) {
    s32 last = -1;
    s32 i;

    gs_set_texture(&quad_draw_context_full, 0xB);
    gs_set_blend_mode(&quad_draw_context_full, 0, 1, 1);
    copy_aligned(quad_draw_context_full.tex, entry(quad_texcoord_sets, 3), 0x20);
    for (i = 0; i < count; i++) {
        vu0_q m[4];
        s32 j;
        s32 color;
        vu0_q size;

        color = colors[i];
        if (color != last) {
            quad_draw_context_full.colors[0] = color;
            quad_draw_context_full.colors[1] = color;
            quad_draw_context_full.colors[2] = color;
            quad_draw_context_full.colors[3] = color;
            last = colors[i];
        }
        size = vu0_load_x(sizes[i]);
        place_square2(m, camera_basis[0], camera_basis[1], camera_basis[2], size, &positions[i], -depths[i]);
        for (j = 0; j < 4; j++) {
            turn(&quad_draw_context_full.corners[j], corner(j), m);
        }
        draw_buffers_submit_quad(&quad_draw_context_full, 1);
    }
}
