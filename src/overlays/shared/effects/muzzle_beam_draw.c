/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xAC];
    vu0_q *frame;
} Moby;

extern f32 rand_range(f32, f32);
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

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Draws a short beam of random length and width from a position along the first axis of an object's frame. */
void muzzle_beam_draw(Moby *moby, vu0_q position) {
    vu0_q saved[2];
    struct {
        vu0_q from;
        vu0_q to;
    } line;
    u32 near_color = 0xB0903010;
    u32 far_color = 0x903010;
    f32 width;

    {
        vu0_q front = moby->frame[0];
        line.from = position;
        line.to = vu0_add_xyz(position, vu0_scale_xyz(front, vu0_float_x(rand_range(1.5f, 4.0f))));
    }
    width = rand_range(0.3f, 0.4f);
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
        far_side = vu0_sub_xyz(lift, side);
        t = side;
        near_side = vu0_add_xyz(t, lift);
        quad_corners[0] = vu0_add_xyz(*from_, near_side);
        quad_corners[1] = vu0_add_xyz(*from_, far_side);
        quad_corners[2] = vu0_add_xyz(*to_, near_side);
        quad_corners[3] = vu0_add_xyz(*to_, far_side);
    }
    copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
    quad_colors.colors[0] = near_color;
    quad_colors.colors[1] = near_color;
    quad_colors.colors[2] = far_color;
    quad_colors.colors[3] = far_color;
    gs_set_texture(&quad_corners, 0x11);
    gs_set_blend_mode(&quad_corners, 0, 1, 1);
    draw_buffers_submit_quad(&quad_corners, 1);
}
