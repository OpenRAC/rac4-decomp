/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_06.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x5D];
    u8 texture;
    u8 pad5E[0x68 - 0x5E];
    s32 color;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q front;
} Moby;

extern vu0_q *quad_corners;
extern struct {
    s32 *colors;
    void *texcoords;
} quad_colors;
extern vu0_q moby_front_glow_corners[4];
extern u8 quad_texcoord_sets[];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit_quad(void *, s32);
extern void copy_aligned(void *, const void *, u32);

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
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

/* Draws a flat textured glow square across the moby's front direction, in the color and texture
   from its private data. */
void moby_draw_front_glow_l06(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q up[1];
    vu0_q matrix[4];
    const vu0_q *place = &moby->position;
    vu0_q front = moby->front;
    vu0_q scale, side;
    vu0_q *out;
    s32 color;
    s32 i;

    up[0] = vu0_rotated_axis();
    if (fabs_asm(vec_z(front)) < 0.9f) {
        axes_from(matrix, front, up[0]);
    } else {
        axes_from(matrix, front, join(vu0_xy_const(0xBF800000, 0), vu0_z_const(0)));
    }
    side = matrix[1];
    scale = vu0_const_x(0x3EB33333);
    matrix[1] = vu0_scale_xyz(side, scale);
    matrix[2] = vu0_scale_xyz(matrix[2], scale);
    matrix[3] = vu0_set_w(*place, vu0_w_const(0x3F80));
    for (i = 0; i < 4; i++) {
        out = quad_corners;
        up[0] = vu0_turn4(moby_front_glow_corners[i], matrix);
        out[i] = up[0];
    }
    copy_aligned(quad_colors.texcoords, entry(quad_texcoord_sets, 3), 0x20);
    color = vars->color;
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
    gs_set_texture(&quad_corners, vars->texture);
    gs_set_blend_mode(&quad_corners, 2, 1, 1);
    draw_buffers_submit_quad(&quad_corners, 1);
}
