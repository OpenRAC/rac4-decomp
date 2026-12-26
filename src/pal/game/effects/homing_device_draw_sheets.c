/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

/* What the object keeps for itself. */
typedef struct {
    u8 pad00[0x2C];
    s16 changing;
    u8 pad2E[0x30 - 0x2E];
    s16 timer;
    u8 pad32;
    u8 kind;
    f32 angles[2];
} Vars;

/* An object. */
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q normal;
} Moby;

/* The colour of every kind. */
extern s32 effect_team_colors[];

/* The quad that is being drawn: its corners, then their colours and texture coordinates. */
extern vu0_q *D_00221370;
extern struct {
    s32 *colors;
    void *texcoords;
} D_L00_00222354;

/* The corners of a unit square. */
extern vu0_q billboard_corner_offsets[4];

/* The table of texture coordinates, 0x20 bytes an entry. */
extern u8 billboard_texture_coords[];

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

/* A number between two others. */
extern f32 lerp_float_pal(f32, f32, f32);

/* A colour that changes with time. */
extern s32 color_cycle_get(s32);

/* One number over another. */
static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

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
    *point = vu0_turn4(billboard_corner_offsets[i], matrix);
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
        put_corner(D_00221370, i, up, matrix);
    }
    copy_aligned(D_L00_00222354.texcoords, entry(billboard_texture_coords, 3), 0x20);
    set_colors(color);
    gs_set_texture_pal(&D_00221370, 0x48);
    gs_set_blend_mode(&D_00221370, 1, 1, 1);
    draw_buffers_submit_quad_pal(&D_00221370, 1);
}

/* Draws two sheets under an object, square to its normal: both turn, the second is half as large and paler. */
void homing_device_draw_sheets(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q normal;
    s32 color = effect_team_colors[vars->kind];
    f32 from, part, size, half, edge;

    if (vars->changing != 0) {
        color = color_cycle_get(0x80);
    }
    color = (color_mix_pal(color, -1, 0.2f) & 0xFFFFFF) | 0xB0000000;
    normal = moby->normal;
    part = vars->timer;
    edge = 6.0f;
    if (part > edge) {
        from = 0.7f;
        edge = 33.0f;
        part = fabs_asm(ratio(part - edge, -27.0f));
    } else {
        from = 0.2f;
        part = ratio(part, edge);
    }
    size = lerp_float_pal(from, 2.0f, part);
    draw_sheet(&moby->position, &normal, size, vars->angles[0], color);
    half = size * 0.5f;
    draw_sheet(&moby->position, &normal, half, vars->angles[1], color_mix_pal(color, -1, 0.8f));
}
