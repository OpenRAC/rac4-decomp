/* cflags: @divpad -G16 -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q *corners;
    u32 *colors;
    void *tex;
} Square;

typedef struct {
    u8 pad0[0x1B0];
    vu0_q spots[24];
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern Square quad_corners;
extern vu0_q camera_basis[];
extern vu0_q unit_square_corners[];
extern u8 strip_texcoord_sets[];
s32 piece_burst_mark_texture = 0x39;
f32 piece_burst_mark_size = 0.5f;
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);

/* The squared length of v, which also stays in sum. */
static __inline__ f32 length_squared(const vu0_q *v, vu0_q *sum) {
    sum[0] = vu0_sum_lo_xyz(vu0_square(*v), vu0_ones());
    return vu0_read_x(sum[0]);
}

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
static __inline__ vu0_q scaled(vu0_q v, f32 size) {
    return vu0_scale_here(v, vu0_float_x(size));
}

/* The point at, moved along a direction. */
static __inline__ vu0_q moved(const vu0_q *at, vu0_q way, f32 length) {
    return vu0_add_xyz(resized(way, length), *at);
}

/* The three rows scaled by size and placed at a point, moved towards the camera. */
static __inline__ void place_square(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, const vu0_q *at, f32 size) {
    set_rows(m, x, scaled(y, size), scaled(z, size), moved(at, x, -size));
}

/* Corner i of the square. */
static __inline__ vu0_q corner(s32 i) {
    return unit_square_corners[i];
}

/* A point through a matrix. */
static __inline__ void turn(vu0_q *out, vu0_q v, vu0_q first, const vu0_q *m) {
    vu0_q r[1];
    s32 acc;

    r[0] = vu0_turn4_row(v, first, m[1], m[2], m[3], acc);
    *out = r[0];
}

/* The four corners of the square through a matrix. */
static __inline__ void set_corners(const vu0_q *m) {
    s32 i;

    for (i = 0; i < 4; i++) {
        const vu0_q *p = m;

        turn(&quad_corners.corners[i], corner(i), p[0], p);
    }
}

/* Draws one textured square, turned to the camera, at every point of the moby's list that is not zero. */
void piece_burst_draw_marks(Moby *moby) {
    Vars *vars = moby->vars;
    s32 i;

    if (vars) {
        for (i = 0; i < 24; i++) {
            vu0_q sum[1];

            if (length_squared(&vars->spots[i], sum) != 0.0f) {
                vu0_q m[4];
                vu0_q *rows;

                gs_set_texture(&quad_corners, piece_burst_mark_texture);
                gs_set_blend_mode(&quad_corners, 0, 1, 1);
                quad_corners.colors[0] = 0xFF808080;
                quad_corners.colors[1] = 0xFF808080;
                quad_corners.colors[2] = 0xFF808080;
                quad_corners.colors[3] = 0xFF808080;
                copy_aligned(quad_corners.tex, entry(strip_texcoord_sets, 3), 0x20);
                rows = m;
                place_square(rows, camera_basis[0], camera_basis[1], camera_basis[2], &vars->spots[i], piece_burst_mark_size);
                set_corners(m);
                draw_buffers_submit_quad(&quad_corners, 1);
            }
        }
    }
}
