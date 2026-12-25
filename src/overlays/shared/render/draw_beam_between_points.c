/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    f32 u;
    f32 v;
} TexCoord;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit_quad(void *, s32);
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    TexCoord *texcoords;
} quad_colors;
extern u8 strip_texcoord_sets[];
extern s32 strip_blend_modes[];
extern vu0_q camera_position;

/* An entry of a table of 0x20 byte entries. */
static __inline__ const TexCoord *entry(const u8 *table, s32 index) {
    return (const TexCoord *)(table + index * 0x20);
}

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

static __inline__ void set_texcoords(const TexCoord *base, f32 u) {
    s32 i;

    for (i = 0; i < 4; i++) {
        quad_colors.texcoords[i].u = base[i].u + u;
        quad_colors.texcoords[i].v = base[i].v + 0.0f;
    }
}

static __inline__ void set_colors(u32 a, u32 b, u32 c, u32 d) {
    quad_colors.colors[0] = a;
    quad_colors.colors[1] = b;
    quad_colors.colors[2] = c;
    quad_colors.colors[3] = d;
}

/* The four corners of a strip between two points that faces the camera; taper scales the width at the far end. */
static __inline__ void strip(const vu0_q *from_, const vu0_q *to_, f32 width, f32 height, f32 taper) {
    vu0_q saved[2];
    vu0_q eye = vu0_sub_xyz(camera_position, *from_);
    vu0_q along = vu0_sub_xyz(*to_, *from_);
    vu0_q t, lift, side, near_side, far_side;

    near_side = vu0_cross_xyz(along, eye, along);
    t = vu0_resize_in(near_side, width, saved);
    side = t;
    set_vec(&t, &eye);
    lift = vu0_resize_copy_in(t, -height, saved);
    far_side = vu0_sub_xyz(lift, side);
    near_side = side;
    near_side = vu0_add_xyz(near_side, lift);
    quad_corners[0] = vu0_add_xyz(*from_, near_side);
    quad_corners[1] = vu0_add_xyz(*from_, far_side);
    near_side = vu0_scale_xyz(near_side, vu0_float_x(taper));
    far_side = vu0_scale_xyz(far_side, vu0_float_x(taper));
    quad_corners[2] = vu0_add_xyz(*to_, near_side);
    quad_corners[3] = vu0_add_xyz(*to_, far_side);
}

/* Draws a textured strip that faces the camera from one point to another, with its own width factor at the far end, four corner colors and a scrolling texture. */
void draw_beam_between_points(vu0_q from, vu0_q to, s32 texture, s32 blend, u32 color0, u32 color1, u32 color2, u32 color3,
                       f32 width, f32 taper, f32 scroll) {
    gs_set_texture(&quad_corners, texture);
    gs_set_blend_mode(&quad_corners, strip_blend_modes[blend], 1, 1);
    set_texcoords(entry(strip_texcoord_sets, 3), scroll);
    set_colors(color0, color1, color2, color3);
    strip(&from, &to, width, 0.0f, taper);
    draw_buffers_submit_quad(&quad_corners, 1);
}
