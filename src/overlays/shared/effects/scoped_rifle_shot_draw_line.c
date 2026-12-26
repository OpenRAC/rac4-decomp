/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Owner Owner;

typedef struct {
    u8 pad00[0x4C];
    s32 (*level)(Owner *);
} OwnerClass;

struct Owner {
    u8 pad00[0x14];
    OwnerClass *type;
    u8 pad18[0x266D - 0x18];
    u8 active;
};

typedef struct {
    u8 pad00[0x10];
    vu0_q near_end;
    vu0_q far_end;
    u8 pad30[0x60 - 0x30];
    f32 bright;
    Owner *owner;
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
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    void *texcoords;
} quad_colors;
extern s32 current_view;
extern u8 strip_texcoord_sets[];
extern vu0_q camera_position;

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Draws a strip along a line that faces the camera, with the texture and colors of the context. */
static __inline__ void draw_line(const vu0_q *from, const vu0_q *to, f32 width) {
        f32 height = 0.0f;
    vu0_q saved[2];
    vu0_q eye, along;
    vu0_q t, lift, side, near_side, far_side;

    eye = vu0_sub_xyz(camera_position, *from);
    along = vu0_sub_xyz(*to, *from);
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
    draw_buffers_submit_quad(&quad_corners, 1);
}

/* Draws a beam from an object to a point and on to the end of its line, fading out at the far end. */
void scoped_rifle_shot_draw_line(Moby *moby, vu0_q mid, f32 width) {
    vu0_q from;
    vu0_q to;
    Vars *vars = moby->vars;
    Owner *owner;
    u32 color;

    from = mid;
    to = moby->position;
    color = ((s32)(vars->bright * 127.0f) << 24) | 0x4EFF;
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
    copy_aligned(quad_colors.texcoords, strip_texcoord_sets, 0x20);
    gs_set_texture(&quad_corners, 0xE);
    gs_set_blend_mode(&quad_corners, 2, 1, 1);
    draw_line(&from, &to, width);
    owner = vars->owner;
    if (owner != 0 && owner->active && owner->type->level(owner) == current_view) {
        from = vars->near_end;
    } else {
        from = vars->far_end;
    }
    to = mid;
    quad_colors.colors[0] = color & 0xFFFFFF;
    quad_colors.colors[1] = color & 0xFFFFFF;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
    copy_aligned(quad_colors.texcoords, strip_texcoord_sets, 0x20);
    gs_set_texture(&quad_corners, 0xE);
    gs_set_blend_mode(&quad_corners, 2, 1, 1);
    draw_line(&from, &to, width);
}
