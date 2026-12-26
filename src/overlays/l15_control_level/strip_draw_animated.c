/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

extern void draw_buffers_submit_quad(void *, s32);
extern s32 D_002202F8;
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    f32 *texcoords;
} quad_colors;
extern vu0_q camera_eye_position;

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Draws a strip from start to end that faces the camera, a little in front of its place. */
static __inline__ void draw_strip(const vu0_q *start, const vu0_q *end, f32 width, f32 bias) {
    vu0_q saved[2];
    vu0_q eye, along, t, lift, side, near_side, far_side;

    eye = vu0_sub_xyz(camera_eye_position, *start);
    along = vu0_sub_xyz(*end, *start);
    t = vu0_cross_xyz(along, eye, along);
    t = vu0_resize_in(t, width, saved);
    side = t;
    set_vec(&t, &eye);
    lift = vu0_resize_copy_in(t, -bias, saved);
    t = side;
    t = vu0_add_xyz(t, lift);
    near_side = t;
    far_side = vu0_sub_xyz(lift, side);
    quad_corners[0] = vu0_add_xyz(*start, near_side);
    quad_corners[1] = vu0_add_xyz(*start, far_side);
    quad_corners[2] = vu0_add_xyz(*end, near_side);
    quad_corners[3] = vu0_add_xyz(*end, far_side);
    D_002202F8 |= 1;
    draw_buffers_submit_quad(&quad_corners, 1);
}

/* Draws an animated strip between two points, blending the current frame into the next. */
void strip_draw_animated(s32 frame_rate, vu0_q start, vu0_q end, f32 anim_time, f32 width) {
    u32 sheet_color = quad_colors.colors[0];
    u32 rgb = sheet_color & 0xFFFFFF;
    s32 alpha = sheet_color >> 24;
    f32 frame_position = anim_time * 16.0f * frame_rate;
    s32 frame_step = frame_position;
    f32 blend = frame_position - frame_step;
    s32 frame = frame_step & 0xF;
    s32 next = (frame + 1) % 16;
    u32 *colors;
    f32 *texcoords;
    f32 u, v, right, bottom;

    {
        u32 shade = rgb | ((s32)(alpha * (1.0f - blend)) << 24);

        u = (frame % 4) * 0.25f;
        v = (frame >> 2) * 0.25f;
        right = u + 0.25f;
        bottom = v + 0.25f;
        colors = quad_colors.colors;
        *colors++ = shade;
        *colors++ = shade;
        *colors++ = shade;
        *colors++ = shade;
        texcoords = quad_colors.texcoords;
        *texcoords++ = right;
        *texcoords++ = v;
        *texcoords++ = right;
        *texcoords++ = bottom;
        *texcoords++ = u;
        *texcoords++ = v;
        *texcoords++ = u;
        *texcoords++ = bottom;
        draw_strip(&start, &end, width, 0.0f);
    }
    {
        u32 shade = rgb | ((s32)(alpha * blend) << 24);

        u = (next % 4) * 0.25f;
        v = (next >> 2) * 0.25f;
        right = u + 0.25f;
        bottom = v + 0.25f;
        colors = quad_colors.colors;
        *colors++ = shade;
        *colors++ = shade;
        *colors++ = shade;
        *colors++ = shade;
        texcoords = quad_colors.texcoords;
        *texcoords++ = right;
        *texcoords++ = v;
        *texcoords++ = right;
        *texcoords++ = bottom;
        *texcoords++ = u;
        *texcoords++ = v;
        *texcoords++ = u;
        *texcoords++ = bottom;
        draw_strip(&start, &end, width, 0.0001f);
    }
}
