/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    struct Vars *vars;
    u8 padB0[0x50];
} Moby;

typedef struct {
    u8 pad00[0xD0];
    vu0_q side;
    vu0_q up;
} View;

typedef struct Vars {
    s32 from;
    s32 to;
    View *view;
    f32 alpha;
} Vars;

extern vu0_q *quad_corners;
extern struct {
    s32 *colors;
    f32 (*uv)[2];
} quad_colors;
extern Moby *moby_array;
extern s32 game_frame_count;
extern u8 strip_texcoord_sets[];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);

/* An entry of a table of 0x20 byte entries. */
static __inline__ u8 *entry(u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Sets the four texture coordinates to those of a table entry, moved. */
static __inline__ void move_uv(f32 (*from)[2], f32 u, f32 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        quad_colors.uv[i][0] = from[i][0] + u;
        quad_colors.uv[i][1] = from[i][1] + v;
    }
}

/* Draws a band between two mobys twice, its picture running one way and the other. */
void fading_barrier_draw_band(Moby *moby) {
    Vars *vars = moby->vars;
    Moby *from = &moby_array[vars->from];
    Moby *to = &moby_array[vars->to];
    vu0_q xy, zw;
    vu0_q up, side, offset, middle;
    s32 color;
    f32 scroll;
    s32 period;

    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    gs_set_texture(&quad_corners, 0xD);
    color = ((s32)(vars->alpha * 200.0f) << 24) | 0xFF4010;
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
    copy_aligned(quad_colors.uv, entry(strip_texcoord_sets, 3), 0x20);
    xy = vu0_pair_const_q(0, 0);
    zw = vu0_pair_const_q(0x3E4CCCCD, 0);
    offset = vu0_join(xy, zw);
    up = vu0_resize_at_slot(&vars->view->up, 1.35f);
    side = vu0_resize_at_slot(&vars->view->side, 5.0f);
    middle = vu0_add_xyz(vu0_add_xyz(from->position, up), offset);
    quad_corners[0] = vu0_add_xyz(middle, side);
    quad_corners[1] = vu0_sub_xyz(middle, side);
    middle = vu0_add_xyz(vu0_sub_xyz(to->position, up), offset);
    quad_corners[2] = vu0_add_xyz(middle, side);
    quad_corners[3] = vu0_sub_xyz(middle, side);
    period = 180;
    scroll = (f32)(game_frame_count % period) / (f32)period;
    move_uv((f32 (*)[2])entry(strip_texcoord_sets, 3), scroll, 0.0f);
    draw_buffers_submit_quad(&quad_corners, 1);
    move_uv((f32 (*)[2])entry(strip_texcoord_sets, 4), -scroll, 0.0f);
    draw_buffers_submit_quad(&quad_corners, 1);
}
