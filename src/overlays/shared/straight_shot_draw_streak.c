/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q direction;
    u8 pad10[0x3B - 0x10];
    u8 level;
    u8 pad3C[0x9C - 0x3C];
    u32 color;
} StraightShotVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[3];
    u8 alpha;
    u8 pad24[0xAC - 0x24];
    StraightShotVars *vars;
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

/* A vector in memory times a factor. */
static __inline__ vu0_q scaled(const vu0_q *v, vu0_q factor) {
    vu0_q r = *v;
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(r) : "j"(factor));
    return r;
}

/* Draws a flat streak between two points that faces the camera. */
static __inline__ void draw_streak(vu0_q from, vu0_q to, s32 color, s32 texture, f32 width) {
    vu0_q saved[2];

    if (color >> 24 == 0) {
        return;
    }
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
    gs_set_texture(&quad_corners, texture);
    gs_set_blend_mode(&quad_corners, 2, 1, 1);
    copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
    {
        vu0_q *from_ = &from, *to_ = &to;
        f32 height = 0.0f;
        vu0_q eye = vu0_sub_xyz(camera_position, from);
        vu0_q along = vu0_sub_xyz(to, from);
        vu0_q lift, side, near_side, far_side, t;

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

/* Sets both ends of a line. */
static __inline__ void set_ends(vu0_q *from, vu0_q *to, const vu0_q *start, const vu0_q *end) {
    *from = *start;
    *to = *end;
}

/* Draws the streak behind a shot: white, orange, or in the shot's own colour. */
void straight_shot_draw_streak(Moby *moby, f32 width, f32 length) {
    StraightShotVars *vars = moby->vars;
    vu0_q from, to, start, end;

    start = vu0_add_xyz(moby->position, scaled(&vars->direction, vu0_lit_x(0.7f)));
    end = vu0_sub_xyz(start, scaled(&vars->direction, vu0_float_x(length)));
    set_ends(&from, &to, &start, &end);
    if (vars->level == 0) {
        draw_streak(from, to, 0x7FFFFFFF, 0x3F, width);
    } else if (vars->color == 0) {
        draw_streak(from, to, (moby->alpha << 24) | 0xFFB040, 0x3F, width);
    } else {
        draw_streak(from, to, (moby->alpha << 24) | (vars->color & 0xFFFFFF), 0x3F, width);
    }
}
