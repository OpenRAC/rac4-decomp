/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

extern s32 lerp_int(s32, s32, f32);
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

/* Returns the dot product of two vectors and keeps the sum in saved. */
static __inline__ f32 dot(vu0_q a, vu0_q b, vu0_q *saved) {
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Draws the beam of a light along its first axis, brighter the more its third axis points along a direction. */
void charging_weapon_beam_draw(Moby *moby, vu0_q *frame, f32 near, vu0_q direction, f32 fade) {
    vu0_q product[1];
    vu0_q saved[2];
    struct {
        vu0_q from;
        vu0_q to;
    } line;
    s32 color;
    f32 width;
    vu0_q start;
    vu0_q end;
    f32 facing;
    f32 rest;

    if (near == 0.0f || fade == 0.0f) {
        return;
    }
    rest = 1.0f - near;
    facing = fabs_asm(dot(frame[2], direction, product));
    color = ((s32)(facing * fade * (f32)(lerp_int(0xFF, 0x50, facing) & 0xFF)) << 24) | 0x6080;
    width = rest * 0.0f + 2.0f;
    start = vu0_add_xyz(moby->position, vu0_scale_xyz(frame[0], vu0_const_x(0x3F000000)));
    end = vu0_add_xyz(moby->position, vu0_scale_xyz(frame[0], vu0_const_x(0x41400000)));
    line.from = start;
    line.to = end;
    if (color >> 24 == 0) {
        return;
    }
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
    gs_set_texture(&quad_corners, 0x3F);
    gs_set_blend_mode(&quad_corners, 2, 1, 1);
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
