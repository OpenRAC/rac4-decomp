/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    s32 f00;
    f32 charge;
} ChargeNodeVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    ChargeNodeVars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern vu0_q *quad_corners;
extern struct {
    s32 *colors;
    void *texcoords;
} quad_colors;
extern s32 draw_camera;
extern vu0_q billboard_corner_offsets[4];
extern u8 quad_uv_table[];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit_quad(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_disc_rim_band(void *, const vu0_q *, s32, s32, f32, f32, s32, f32, s32, s32);

/* Builds a quadword from a low pair (x, y) and a high pair (z, w). */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* A place at the height of the glow. */
static __inline__ vu0_q on_wall(vu0_q xy) {
    return join(xy, vu0_z_const(0x44269000));
}

/* Three axes with the first along a direction; the second is square to it and to another one. */
static __inline__ void axes_from(vu0_q *axes, vu0_q front, vu0_q up) {
    s32 acc;

    axes[0] = front;
    axes[1] = vu0_cross_acc(front, up, front, acc);
    axes[2] = vu0_cross_acc(axes[1], front, axes[1], acc);
}

/* Entry i of a table of texture coordinates. */
static __inline__ const u8 *entry(const u8 *table, s32 i) {
    return table + i * 0x20;
}

/* Puts the four corners of a flat quad that faces a direction; zero is a quadword of zeros. */
static __inline__ void place_sheet(const vu0_q *place, vu0_q front, vu0_q zero) {
    vu0_q up[1];
    vu0_q matrix[4];
    vu0_q scale, side;
    vu0_q *out;
    s32 i;

    up[0] = vu0_rotated_axis();
    if (fabs_asm(vec_z(front)) < 0.9f) {
        axes_from(matrix, front, up[0]);
    } else {
        axes_from(matrix, front, join(vu0_xy_const(0xBF800000, 0), zero));
    }
    side = matrix[1];
    scale = vu0_const_x(0x40200000);
    matrix[1] = vu0_scale_xyz(side, scale);
    matrix[2] = vu0_scale_xyz(matrix[2], scale);
    matrix[3] = vu0_set_w(*place, vu0_w_const(0x3F80));
    for (i = 0; i < 4; i++) {
        out = quad_corners;
        up[0] = vu0_turn4(billboard_corner_offsets[i], matrix);
        out[i] = up[0];
    }
}

/* Copies three axes. */
static __inline__ void set_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

/* Draws an object's rings and, once it is charged, the glow on the wall beside it. */
void charge_node_draw_l05(Moby *moby) {
    vu0_q rows[4];
    vu0_q place;
    vu0_q xy, zero, k;

    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    gs_set_texture(&quad_corners, 0x16);
    set_rows(rows, moby->basis);
    rows[3] = moby->position;
    k = vu0_const_x(0x3FCCCCCD);
    rows[0] = vu0_scale_xyz(rows[0], k);
    rows[1] = vu0_scale_xyz(rows[1], k);
    rows[2] = vu0_scale_xyz(rows[2], vu0_const_x(0x43160000));
    draw_disc_rim_band(&draw_camera, rows, 0x70404040, 0, 0.0f, 0.0f, 0x10, 1.0f, 0, 1);
    if (moby->vars->charge >= 1.0f) {
        place = vec_x(moby->position) < 475.0f
                    ? on_wall(vu0_xy_const(0x43EEDC29, 0x440C0000))
                    : on_wall(vu0_xy_const(0x4404AF5C, 0x440BF852));
        xy = vu0_xy_const(0, 0x3F800000);
        zero = vu0_z_const(0);
        place_sheet(&place, join(xy, zero), zero);
        gs_set_texture(&quad_corners, 0x2C);
        quad_colors.colors[0] = 0xFF808080;
        quad_colors.colors[1] = 0xFF808080;
        quad_colors.colors[2] = 0xFF808080;
        quad_colors.colors[3] = 0xFF808080;
        copy_aligned(quad_colors.texcoords, entry(quad_uv_table, 3), 0x20);
        draw_buffers_submit_quad(&quad_corners, 1);
    }
}
