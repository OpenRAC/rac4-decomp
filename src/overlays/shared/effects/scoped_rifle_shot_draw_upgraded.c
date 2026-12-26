/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad00[0x4C];
    s32 (*view)(Hero *);
} Methods;

struct Hero {
    u8 pad00[0x14];
    Methods *methods;
    u8 pad18[0x266D - 0x18];
    u8 is_local;
};

typedef struct {
    u8 pad00[0x10];
    vu0_q near;
    vu0_q far;
    u8 pad30[0x41 - 0x30];
    u8 power;
    u8 pad42[0x60 - 0x42];
    f32 fade;
    Hero *owner;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern s32 color_cycle_get(s32);
extern s32 current_view;
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    void *texcoords;
} quad_colors;
extern u8 strip_texcoord_sets[];
extern vu0_q camera_position;

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Gives two corners of the quad one colour and the other two another. */
static __inline__ void set_colors(u32 near, u32 far) {
    quad_colors.colors[0] = near;
    quad_colors.colors[1] = near;
    quad_colors.colors[2] = far;
    quad_colors.colors[3] = far;
}

/* Puts the four corners of a quad along a line, turned to the camera. */
static __inline__ void place_beam(const vu0_q *from, const vu0_q *to, f32 width, f32 height) {
    vu0_q saved[2];
    vu0_q eye = vu0_sub_xyz(camera_position, *from);
    vu0_q along = vu0_sub_xyz(*to, *from);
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
    quad_corners[0] = vu0_add_xyz(*from, near_side);
    quad_corners[1] = vu0_add_xyz(*from, far_side);
    quad_corners[2] = vu0_add_xyz(*to, near_side);
    quad_corners[3] = vu0_add_xyz(*to, far_side);
}

/* Draws a beam from a point to an object and on from there, each with a black border that fades out. */
void scoped_rifle_shot_draw_upgraded(Moby *moby, vu0_q end, f32 width) {
    vu0_q from, to;
    Vars *vars = moby->vars;
    u32 color = 0x70FF60;
    u32 dim;
    u32 black = (s32)(vars->fade * 127.0f) << 24;

    if (vars->power == 2) {
        color = color_cycle_get(0x80);
    }
    color = ((s32)(vars->fade * 127.0f) << 24) | (color & 0xFFFFFF);
    from = end;
    to = moby->position;
    copy_aligned(quad_colors.texcoords, strip_texcoord_sets, 0x20);
    gs_set_texture(&quad_corners, 0xE);
    gs_set_blend_mode(&quad_corners, 2, 1, 1);
    place_beam(&from, &to, width, 0.0f);
    set_colors(black, black);
    place_beam(&from, &to, width * 1.2f, 0.0f);
    draw_buffers_submit_quad(&quad_corners, 1);
    set_colors(color, color);
    place_beam(&from, &to, width, 0.0f);
    draw_buffers_submit_quad(&quad_corners, 1);
    if (vars->owner != 0 && vars->owner->is_local != 0 && vars->owner->methods->view(vars->owner) == current_view) {
        from = vars->near;
    } else {
        from = vars->far;
    }
    to = end;
    dim = color & 0xFFFFFF;
    copy_aligned(quad_colors.texcoords, strip_texcoord_sets, 0x20);
    gs_set_texture(&quad_corners, 0xE);
    gs_set_blend_mode(&quad_corners, 2, 1, 1);
    set_colors(0, black);
    place_beam(&from, &to, width, 0.0f);
    draw_buffers_submit_quad(&quad_corners, 1);
    set_colors(dim, color);
    place_beam(&from, &to, width * 1.2f, 0.0f);
    draw_buffers_submit_quad(&quad_corners, 1);
}
