/* cflags: @divpad -G16 -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    f32 slide_speed_a;
    f32 slide_speed_b;
    f32 slide_a;
    f32 slide_b;
    u8 pad20[0x38 - 0x20];
    u8 alpha_a;
    u8 alpha_b;
    u8 texture_a;
    u8 texture_b;
    u8 change_timer_a;
    u8 change_timer_b;
    u8 strip_a;
    u8 strip_b;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[4];
} Moby;

extern s32 timer_tick_byte_unclamped(void *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    void *texcoords;
} quad_colors;
extern u8 strip_texcoord_sets[][0x20];
extern vu0_q camera_position[];
f32 moby_joint_arc_length_scale = 0.60819f;
s32 moby_joint_arc_looks[4] = {1, 2, 6, 7};

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Puts the four corners of a flat streak between two points that faces the camera, and draws it. */
static __inline__ void draw_corners(const vu0_q *from_, const vu0_q *to_, f32 width, f32 height) {
    vu0_q saved[2];
    vu0_q eye = vu0_sub_xyz(camera_position[0], *from_);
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
static __inline__ void draw_streak(vu0_q from, vu0_q to, s32 color, s32 color2, s32 texture, s32 strip, f32 width) {
    if (color >> 24 == 0 && color2 >> 24 == 0) {
        return;
    }
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color2;
    quad_colors.colors[3] = color2;
    gs_set_texture(&quad_corners, texture);
    gs_set_blend_mode(&quad_corners, 2, 1, 1);
    copy_aligned(quad_colors.texcoords, strip_texcoord_sets[strip], 0x20);
    draw_corners(&from, &to, width, 0.0f);
}

/* A small random step along two axes. */
static __inline__ vu0_q jitter(vu0_q down, const vu0_q *right) {
    f32 low = -0.015f, high = 0.015f;
    vu0_q a, b;

    a = down;
    a = vu0_scale_xyz(a, vu0_float_x(rand_range(low, high)));
    b = *right;
    b = vu0_scale_xyz(b, vu0_float_x(rand_range(low, high) * 0.5f));
    return vu0_add_xyz(a, b);
}

/* Slides two arcs down between two points of an object, picks a new look for each now and then, and draws them. The third point is asked for and never used, as on the disc. */
void moby_draw_joint_arcs(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q joint6, joint8, joint7;
    vu0_q across, down;

    vars->slide_a += vars->slide_speed_a;
    vars->slide_b += vars->slide_speed_b;
    if (timer_tick_byte_unclamped(&vars->change_timer_a)) {
        vars->change_timer_a = 4;
        vars->strip_a = moby_joint_arc_looks[rand_below(4)];
        vars->texture_a = rand_below(2) ? 0x54 : 0x53;
        vars->alpha_a = rand_int(0x40, 0xFF);
    }
    if (timer_tick_byte_unclamped(&vars->change_timer_b)) {
        vars->change_timer_b = 0xC;
        vars->strip_b = moby_joint_arc_looks[rand_below(4)];
        vars->texture_b = rand_below(2) ? 0x54 : 0x53;
        vars->alpha_b = rand_int(0x40, 0xFF);
    }
    if (vars->slide_a >= 1.0f) {
        s16 frames = rand_int(0x26, 0x2A);

        vars->slide_a = rand_range(0.2f, 0.6f);
        vars->slide_speed_a = (1.0f - vars->slide_a) / frames;
    }
    if (vars->slide_b >= 1.0f) {
        s16 frames = rand_int(0x3A, 0x3E);

        vars->slide_b = rand_range(0.0f, 0.4f);
        vars->slide_speed_b = (1.0f - vars->slide_b) / frames;
    }
    moby_joint_world_position(moby, 6, &joint6);
    moby_joint_world_position(moby, 8, &joint8);
    across = vu0_sub_xyz(joint8, joint6);
    moby_joint_world_position(moby, 7, &joint7);
    down = vu0_scale_xyz(moby->basis[1], vu0_const_x(0xBF800000));
    {
        vu0_q start = joint6, step, noise, p0, p1;

        p0 = vu0_add_xyz(start, vu0_add_xyz(vu0_scale_xyz(down, vu0_float_x(moby_joint_arc_length_scale * vars->slide_a)), jitter(down, &moby->basis[0])));
        p1 = vu0_add_xyz(vu0_add_xyz(p0, across), jitter(down, &moby->basis[0]));
        step = vu0_scale_xyz(down, vu0_float_x(moby_joint_arc_length_scale * vars->slide_b));
        noise = jitter(down, &moby->basis[0]);
        {
            vu0_q p2, p3;

            p2 = vu0_add_xyz(start, vu0_add_xyz(step, noise));
            p3 = vu0_add_xyz(vu0_add_xyz(p2, across), jitter(down, &moby->basis[0]));
            draw_streak(p0, p1, (vars->alpha_a << 24) | 0x90FF, 0xFF0090FF, vars->texture_a, vars->strip_a, 0.05f);
            draw_streak(p2, p3, (vars->alpha_b << 24) | 0x90FF, 0xFF0090FF, vars->texture_b, vars->strip_b, 0.05f);
        }
    }
}
