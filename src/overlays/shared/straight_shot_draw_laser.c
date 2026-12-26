/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q direction;
    u8 pad10[0x2C - 0x10];
    f32 length;
    u8 pad30[6];
    u8 f36;
    u8 pad37[3];
    u8 f3A;
    u8 f3B;
    u8 pad3C[0x70 - 0x3C];
    vu0_q start_position;
    u8 pad80[0x9C - 0x80];
    u32 color;
} StraightShotVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    StraightShotVars *vars;
} Moby;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    f32 (*texcoords)[2];
} quad_colors;
extern u8 strip_texcoord_sets[];
extern vu0_q camera_position;
extern s32 D_00223B18[1];
s32 straight_shot_laser_texture = 0x17;
s32 straight_shot_laser_color = 0x55277CA;
s32 D_00220E78 = 0x10;
f32 straight_shot_laser_corner_width_scale = 0.3f;
f32 straight_shot_laser_short_length = 20.0f;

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

/* Puts the four corners of a flat streak between two points that faces the camera, and draws it. */
static __inline__ void draw_corners(const vu0_q *from_, const vu0_q *to_, f32 width, f32 height) {
    vu0_q saved[2];
    vu0_q eye = vu0_sub_xyz(camera_position, *from_);
    vu0_q along = vu0_sub_xyz(*to_, *from_);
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

/* Draws a flat streak between two points that faces the camera. */
static __inline__ void draw_streak(vu0_q from, vu0_q to, s32 color, s32 color2, s32 texture, f32 width, f32 height) {
    if (color >> 24 == 0 && color2 >> 24 == 0) {
        return;
    }
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color2;
    quad_colors.colors[3] = color2;
    gs_set_texture(&quad_corners, texture);
    gs_set_blend_mode(&quad_corners, 2, 1, 1);
    copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
    draw_corners(&from, &to, width, height);
}

/* The same in one colour, with no height. */
static __inline__ void draw_plain(vu0_q from, vu0_q to, s32 color, s32 texture, f32 width) {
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
    draw_corners(&from, &to, width, 0.0f);
}

/* The smaller of two numbers. */
static __inline__ f32 min(f32 a, f32 b) {
    return a < b ? a : b;
}

/* Copies a strip's texture coordinates, scaled and moved. */
static __inline__ void set_uv(const f32 (*uv)[2], f32 scale, f32 x, f32 y) {
    s32 i;

    for (i = 0; i < 4; i++) {
        quad_colors.texcoords[i][0] = uv[i][0] * scale + x;
        quad_colors.texcoords[i][1] = uv[i][1] + y;
    }
}

/* Draws the laser and the streak of a shot, in its own colours or white. */
void straight_shot_draw_laser(Moby *moby, f32 width) {
    StraightShotVars *vars = moby->vars;
    vu0_q from, to;
    f32 length, bright;
    s32 color, color2;

    if (vars->f3A != 0) {
        return;
    }
    bright = vars->f36 / 20.0f;
    length = min(50.0f, vars->length);
    if (vars->f3B == 0) {
        D_00223B18[0] = 0x10FFFFFF;
        straight_shot_laser_color = 0x55277CA;
    } else if (vars->color == 0) {
        D_00223B18[0] = 0x20FFFF00;
        straight_shot_laser_color = 0x10FFFF00;
    } else {
        D_00223B18[0] = vars->color & 0x20FFFFFF;
        straight_shot_laser_color = vars->color & 0x10FFFFFF;
    }
    straight_shot_laser_texture = 0x17;
    D_00220E78 = 0x10;
    straight_shot_laser_corner_width_scale = 0.3f;
    straight_shot_laser_short_length = 20.0f;
    if (length < straight_shot_laser_short_length) {
        f32 scale = length / straight_shot_laser_short_length;

        from = vars->start_position;
        to = moby->position;
        color = D_00223B18[0] & 0xFFFFFF;
        color2 = ((s32)(bright * 127.0f) << 24) | color;
        quad_colors.colors[0] = color;
        quad_colors.colors[1] = color;
        quad_colors.colors[2] = color2;
        quad_colors.colors[3] = color2;
        gs_set_texture(&quad_corners, straight_shot_laser_texture);
        if (vars->f3B == 0) {
            gs_set_blend_mode(&quad_corners, 2, 1, 1);
        } else {
            gs_set_blend_mode(&quad_corners, 1, 1, 1);
        }
        set_uv((const f32 (*)[2])entry(strip_texcoord_sets, 3), scale, 0.0f, 0.0f);
        draw_corners(&from, &to, width * straight_shot_laser_corner_width_scale, 0.0f);
    }
    length = min(length, 20.0f);
    from = vu0_sub_xyz(moby->position, scaled(&vars->direction, vu0_float_x(length)));
    to = moby->position;
    draw_streak(from, to, D_00223B18[0] & 0xFFFFFF, D_00223B18[0], 0x30, width, 0.0f);
    from = vars->start_position;
    draw_plain(from, to, straight_shot_laser_color, D_00220E78, width);
}
