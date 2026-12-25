/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q points[15];
    u8 padF0;
    u8 count;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    void *texcoords;
} quad_colors;
extern u8 strip_texcoord_sets[];
extern vu0_q camera_position;

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Draws a streak from near an object to each of its points. */
void point_streaks_draw(Moby *moby, f32 near, f32 fade) {
    Vars *vars;
    vu0_q saved[2];
    struct {
        vu0_q from;
        vu0_q to;
    } line;
    s32 color;
    s32 i;
    f32 width;

    if (near == 0.0f || fade == 0.0f) {
        return;
    }
    vars = moby->vars;
    color = ((s32)(fade * 53.0f) << 24) | 0x9FAEBD;
    width = (1.0f - near) * 0.10000001f + 0.2f;
    for (i = 0; i < vars->count; i++) {
        line.from = vu0_add_xyz(vu0_scale_lit(vu0_sub_xyz(vars->points[i], moby->position), 0.1f), moby->position);
        line.to = vars->points[i];
        if (color >> 24 == 0) {
            continue;
        }
        quad_colors.colors[0] = 0x40F0;
        quad_colors.colors[1] = 0x40F0;
        quad_colors.colors[2] = color;
        quad_colors.colors[3] = color;
        gs_set_texture(&quad_corners, 0x10);
        gs_set_blend_mode(&quad_corners, 0, 1, 1);
        copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
        {
            vu0_q *from_ = &line.from, *to_ = &line.to;
            f32 height = 0.0f;
            vu0_q eye = vu0_sub_xyz(camera_position, line.from);
            vu0_q along = vu0_sub_xyz(line.to, line.from);
            vu0_q t, lift, side, near_side, far_side;

            t = vu0_cross_xyz(along, eye, along);
            t = vu0_resize_in(t, width, saved);
            side = t;
            set_vec(&t, &eye);
            lift = vu0_resize_copy_in(t, -height, saved);
            t = side;
            t = vu0_add_xyz(t, lift);
            near_side = t;
            far_side = vu0_sub_xyz(lift, side);
            quad_corners[0] = vu0_add_xyz(*from_, near_side);
            quad_corners[1] = vu0_add_xyz(*from_, far_side);
            quad_corners[2] = vu0_add_xyz(*to_, near_side);
            quad_corners[3] = vu0_add_xyz(*to_, far_side);
            draw_buffers_submit_quad(&quad_corners, 1);
        }
    }
}
