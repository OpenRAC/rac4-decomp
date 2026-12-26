/* cflags: @divpad -mvu0-use-vf0-vf8 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    f32 u, v;
} TexCoord;

/* One player's camera axes; the entries are 0x470 bytes apart. */
typedef struct {
    vu0_q rows[4];
    u8 pad40[0x470 - 0x40];
} Axes;

/* The camera's position. */
extern vu0_q camera_position;
extern Axes D_00230450[];
extern s32 current_view;

/* The quad that is being drawn: its corners, then their colours and texture coordinates. */
extern vu0_q *quad_corners;
extern struct {
    s32 *colors;
    TexCoord *texcoords;
} quad_colors;

/* The corners of a unit square. */
extern const union {
    vu0_q point;
    f32 f[4];
} unit_square_corners[4];

/* The table of texture coordinates, 0x20 bytes an entry. */
extern u8 strip_texcoord_sets[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit_quad(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void view_project_points(void *, void *, s32);

/* Entry i of a table of texture coordinates. */
static __inline__ const u8 *entry(const u8 *table, s32 i) {
    return table + i * 0x20;
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* A corner of the sheet, turned and moved by a matrix. */
static __inline__ void put_corner(vu0_q *out, s32 i, const vu0_q *matrix) {
    vu0_q point[1];

    point[0] = vu0_turn4(unit_square_corners[i].point, matrix);
    out[i] = point[0];
}

/* The matrix of a square that faces along a direction, moved along it by a distance. */
static __inline__ void face(vu0_q *m, vu0_q way, const vu0_q *up, const vu0_q *place, f32 size, f32 nearer) {
    vu0_q front = way;
    vu0_q side, top;
    s32 acc;

    side = vu0_cross_acc(front, *up, front, acc);
    top = vu0_cross_acc(side, front, side, acc);
    side = vu0_resize_at_acc2(&side, size, &acc);
    top = vu0_resize_at_acc2(&top, size, &acc);
    way = vu0_resize_at_acc2(&way, nearer, &acc);
    set_rows(m, front, side, top, vu0_set_w(vu0_add_xyz(way, *place), vu0_w_const(0x3F80)));
}

/* The corners of a square that faces the camera, moved towards it by a distance. */
static __inline__ void put_corners(const vu0_q *place, f32 size, f32 nearer) {
    vu0_q matrix[4];
    vu0_q way = vu0_sub_xyz(camera_position, *place);
    s32 i;

    face(matrix, way, &D_00230450[current_view].rows[0], place, size, nearer);
    for (i = 0; i < 4; i++) {
        put_corner(quad_corners, i, matrix);
    }
}

/* The four corners' colour. */
static __inline__ void set_colors(s32 color) {
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
}

/* How far two points are apart. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(way, way), vu0_ones()), saved));
}

/* Draws a square that faces the camera: once with the glow's texture, then with given texture coordinates, or else with
 * what stands behind it on the screen, spread by an amount that falls with the distance. */
void effect_draw_refracting_glow(const vu0_q *place, s32 alpha, f32 size, f32 spread, f32 nearer, TexCoord **coords) {
    s32 i;

    put_corners(place, size, nearer);
    set_colors(alpha << 24 | 0x808080);
    gs_set_texture(&quad_corners, 0x3B);
    gs_set_blend_mode(&quad_corners, 8, 1, 1);
    copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
    draw_buffers_submit_quad(&quad_corners, 1);
    gs_set_texture(&quad_corners, -1);
    gs_set_blend_mode(&quad_corners, 10, 2, 1);
    if (coords != 0) {
        for (i = 0; i < 4; i++) {
            quad_colors.texcoords[i].u = coords[i]->u;
            quad_colors.texcoords[i].v = coords[i]->v;
        }
    } else {
        spread *= 1.0f / (distance(*place, camera_position) + 1.0f);
        spread = spread > 0.03f ? 0.03f : spread;
        spread = spread < -0.03f ? -0.03f : spread;
        view_project_points(quad_corners, quad_colors.texcoords, 4);
        for (i = 0; i < 4; i++) {
            f32 across = unit_square_corners[i].f[1] * spread;
            f32 down = unit_square_corners[i].f[2] * spread;

            quad_colors.texcoords[i].u += across;
            quad_colors.texcoords[i].v += down;
        }
    }
    draw_buffers_submit_quad(&quad_corners, 1);
}
