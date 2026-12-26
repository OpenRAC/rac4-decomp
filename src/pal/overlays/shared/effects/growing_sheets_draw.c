/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

/* A record that names its player. */
typedef struct {
    u8 pad0000[0x26E4];
    s32 player;
} Owner;

/* What the object keeps for itself: the timer goes from 0 to 7. */
typedef struct {
    u8 pad00[0x24];
    f32 angle;
    u8 pad28[0x2C - 0x28];
    u8 active;
    u8 timer;
    u8 pad2E[0x34 - 0x2E];
    Owner *owner;
} Vars;

/* An object. */
typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

/* The axes of a camera. */
typedef struct {
    vu0_q rows[4];
    u8 pad40[0x470 - 0x40];
} Axes;

/* The direction the sheets face. */
extern vu0_q ground_sheet_normal_full[];
vu0_q *ground_sheet_normal_ptr_full = ground_sheet_normal_full;

/* The camera's place, the axes of every camera and the camera in use. */
extern vu0_q camera_position[];
extern Axes D_00230550[];
extern s32 current_view;

/* Flags of what was drawn. */
extern struct { s32 n; } D_002204F8;

/* The quad that is being drawn: its corners, then their colours and texture coordinates. */
extern vu0_q *quad_corners;
extern struct {
    s32 *colors;
    void *texcoords;
} quad_colors;

/* The corners of a unit square. */
extern vu0_q unit_square_corners[4];

/* The table of texture coordinates, 0x20 bytes an entry. */
extern u8 strip_texcoord_sets[];

/* Sets the blend mode of a quad. */
extern void gs_set_blend_mode(void *, s32, s32, s32);

/* Sets the texture of a quad. */
extern void gs_set_texture_pal(void *, s32);

/* Draws a quad. */
extern void draw_buffers_submit_quad_pal(void *, s32);

/* Copies bytes. */
extern void copy_aligned(void *, const void *, u32);

/* A number that a player has for a kind of thing. */
extern s32 weapon_get_level_pal(s32, s32);

/* Two pairs of words as a quadword. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Entry i of a table of texture coordinates. */
static __inline__ const u8 *entry(const u8 *table, s32 i) {
    return table + i * 0x20;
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
    *point = vu0_turn4(unit_square_corners[i], matrix);
    out[i] = *point;
}

/* The four corners' colour. */
static __inline__ void set_colors(s32 color) {
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
}

/* v turned by a unit quaternion. */
#define TURN(v, quat, acc) vu0_spin_acc(v, vu0_scale(quat, vu0_root2_q()), acc)

/* Draws the quad whose corners are set. */
static __inline__ void finish(s32 color) {
    set_colors(color);
    copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    gs_set_texture_pal(&quad_corners, 0x29);
    draw_buffers_submit_quad_pal(&quad_corners, 1);
}

/* Makes the matrix of a square sheet that faces a direction, turned about it by an angle. */
static __inline__ void turn_sheet(vu0_q *up, vu0_q *matrix, const vu0_q *place, const vu0_q *normal, f32 size,
                                  f32 angle) {
    s32 vf15;
    vu0_q lanes, front, quat, scale, side, x, y, z;
    s32 acc;

    up[0] = vu0_rotated_axis();
    front = *normal;
    lanes = vu0_c60_apart_out(angle * 0.5f, vf15);
    quat = vu0_axis_xyz(front, lanes);
    quat = vu0_sub_y_w(quat, vu0_clear(), lanes);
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
}

/* Cross product of a and b with the caller's ACC variable; w comes from old. */
static __inline__ vu0_q cross(vu0_q old, vu0_q a, vu0_q b, s32 *acc) {
    old = vu0_cross_acc(old, a, b, *acc);
    return old;
}

/* The four rows of a matrix. */
static __inline__ void set_rows4(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* Makes the matrix of a square sheet that faces the camera. */
static __inline__ void face(vu0_q *m, const vu0_q *place, f32 size) {
    vu0_q view, eye, side, up, right, high, base, row;
    s32 acc;

    eye = vu0_sub_xyz(camera_position[0], *place);
    row = D_00230550[current_view].rows[0];
    view = eye;
    side = cross(view, row, view, &acc);
    up = cross(side, view, side, &acc);
    right = vu0_resize_at_acc(&side, size, &acc);
    high = vu0_resize_at_acc(&up, size, &acc);
    vu0_resize_into(base, eye, 0.0f);
    eye = vu0_add_xyz(base, *place);
    base = eye;
    base = vu0_set_w(base, vu0_w_const(0x3F80));
    set_rows4(m, view, right, high, base);
}

/* The point at v turned and moved by m. */
static __inline__ void put_at(vu0_q *out, const vu0_q *v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*v, m);
    *out = r[0];
}

/* Draws two growing sheets at a place: one turned about the vertical, one that faces the camera. */
void growing_sheets_draw(Moby *moby, vu0_q place) {
    Vars *vars = moby->vars;
    vu0_q up[1];
    vu0_q turned[4];
    vu0_q matrix[4];
    vu0_q *rows;
    s32 i, j;

    if (vars->active) {
        f32 time = (f32)vars->timer / 6.0f;

        if (time != 0.0f) {
            f32 grow;
            s32 color = 0xFF001FFF;

            if (weapon_get_level_pal(vars->owner->player, 0xA) >= 9) {
                color = 0xFFFF1F00;
            }
            D_002204F8.n |= 1;
            turn_sheet(up, turned, &place, ground_sheet_normal_ptr_full, time * 5.0f, vars->angle);
            for (i = 0; i < 4; i++) {
                put_corner(quad_corners, i, up, turned);
            }
            finish(color);
            grow = 1.7f;
            /* FAKEMATCH: a test that leaves no code. Its label ends the block, so the first scheduler does not see the
             * constant 1.7 beside the product (local-alloc moves it there), and the length goes to $a1. */
            if (!color) {
                i = 0;
                j = 0;
            }
            D_002204F8.n |= 1;
            rows = matrix;
            face(rows, &place, time * grow);
            for (j = 0; j < 4; j++) {
                const vu0_q *m = matrix;

                put_at(&quad_corners[j], &unit_square_corners[j], m);
            }
            finish(color);
        }
    }
}
