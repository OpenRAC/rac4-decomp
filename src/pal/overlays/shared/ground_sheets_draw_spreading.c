/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

/* What the object keeps for itself: the timer goes from 0 to 12. */
typedef struct {
    u8 pad00[0x22];
    u8 timer;
    u8 pad23[0x2C - 0x23];
    u8 active;
} Vars;

/* An object. */
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern vu0_q ground_sheet_normal[];
extern vu0_q ground_sheet_lift_axis[];

/* The direction the sheets face. */
vu0_q *ground_sheet_normal_ptr = ground_sheet_normal;

/* The direction in which they are lifted off the ground. */
vu0_q *ground_sheet_lift_axis_ptr = ground_sheet_lift_axis;

/* The quad that is being drawn: its corners, then their colours and texture coordinates. */
extern vu0_q *D_L00_00222350;
extern struct {
    s32 *colors;
    void *texcoords;
} D_L00_00222354;

/* The corners of a unit square. */
extern vu0_q unit_square_corners_pal[4];

/* The table of texture coordinates, 0x20 bytes an entry. */
extern u8 strip_texcoord_sets_pal[];

/* Sets the blend mode of a quad. */
extern void gs_set_blend_mode(void *, s32, s32, s32);

/* Sets the texture of a quad. */
extern void gs_set_texture_pal(void *, s32);

/* Draws a quad. */
extern void draw_buffers_submit_quad_pal(void *, s32);

/* Copies bytes. */
extern void copy_aligned(void *, const void *, u32);

/* A colour between two others. */
extern s32 color_mix_pal(s32, s32, f32);

/* Two pairs of words as a quadword. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Entry i of a table of texture coordinates. */
static __inline__ const u8 *entry(const u8 *table, s32 i) {
    return table + i * 0x20;
}

/* A point a part of the way along a vector. */
static __inline__ vu0_q along(const vu0_q *from, const vu0_q *way, vu0_q part) {
    vu0_q step = vu0_scale_xyz(*way, part);

    return vu0_add_xyz(*from, step);
}

/* Three axes with the first along a direction; the second is square to it and to another one. */
static __inline__ void axes_from(vu0_q *axes, vu0_q front, vu0_q up) {
    s32 acc;

    axes[0] = front;
    axes[1] = vu0_cross_acc(front, up, front, acc);
    axes[2] = vu0_cross_acc(axes[1], front, axes[1], acc);
}

/* The first three rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
}

/* A corner of the sheet, turned and moved by a matrix. */
static __inline__ void put_corner(vu0_q *out, s32 i, vu0_q *point, const vu0_q *matrix) {
    *point = vu0_turn4(unit_square_corners_pal[i], matrix);
    out[i] = *point;
}

/* The four corners' colour. */
static __inline__ void set_colors(s32 color) {
    D_L00_00222354.colors[0] = color;
    D_L00_00222354.colors[1] = color;
    D_L00_00222354.colors[2] = color;
    D_L00_00222354.colors[3] = color;
}

/* v turned by a unit quaternion. */
#define TURN(v, quat, acc) \
    vu0_spin_acc(v, vu0_scale(quat, vu0_root2_q()), acc)

/* Draws a square sheet that faces a direction, turned about it by an angle. */
static __inline__ void draw_sheet(const vu0_q *place, const vu0_q *normal, f32 size, f32 angle, s32 color) {
    vu0_q up[1];
    vu0_q matrix[4];
    vu0_q front, quat, scale, side, x, y, z;
    s32 i, acc;

    up[0] = vu0_rotated_axis();
    front = *normal;
    quat = vu0_axis_quat(front, angle * 0.5f);
    if (fabs_asm(vec_z(front)) < 0.9f) {
        axes_from(matrix, front, up[0]);
    } else {
        axes_from(matrix, front, join(vu0_xy_const(0xBF800000, 0), vu0_z_const(0)));
    }
    side = matrix[1];
    scale = vu0_float_x(size);
    matrix[1] = vu0_scale_xyz(side, scale);
    matrix[2] = vu0_scale_xyz(matrix[2], scale);
    x = matrix[0];
    x = TURN(x, quat, acc);
    y = matrix[1];
    y = TURN(y, quat, acc);
    z = matrix[2];
    z = TURN(z, quat, acc);
    matrix[3] = vu0_set_w(*place, vu0_w_const(0x3F80));
    set_rows(matrix, x, y, z);
    for (i = 0; i < 4; i++) {
        put_corner(D_L00_00222350, i, up, matrix);
    }
    set_colors(color);
    draw_buffers_submit_quad_pal(&D_L00_00222350, 1);
}

/* Draws the two fading sheets that spread and turn on the ground under an object. */
void ground_sheets_draw_spreading(Moby *moby) {
    Vars *vars = moby->vars;

    if (vars->active) {
        f32 time = (f32)vars->timer / 12.0f;
        f32 fade = 1.0f - time;
        f32 turned, wide;
        s32 tint;
        vu0_q place = along(&moby->position, ground_sheet_lift_axis_ptr, vu0_const_x(0x3E99999A));

        gs_set_texture_pal(&D_L00_00222350, 0x27);
        copy_aligned(D_L00_00222354.texcoords, entry(strip_texcoord_sets_pal, 3), 0x20);
        gs_set_blend_mode(&D_L00_00222350, 1, 1, 1);
        turned = time * 0.5f;
        wide = fade * 2.0f;
        tint = color_mix_pal(0xFF0000FF, 0xFF0000FF, fade);
        draw_sheet(&place, ground_sheet_normal_ptr, wide, turned, tint);
        turned = time * -0.5f;
        wide = time * 2.0f + 2.0f;
        tint = color_mix_pal(0xFFFF, 0xFF0000FF, fade);
        draw_sheet(&place, ground_sheet_normal_ptr, wide, turned, tint);
    }
}
