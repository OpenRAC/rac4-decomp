/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

extern void func_0044DAB0(void *, s32);
extern s32 D_002202F8;
extern vu0_q *D_00222490;
extern struct {
    u32 *colors;
    f32 *texcoords;
} D_00222494;
extern vu0_q D_0022CCC0;

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Draws a strip from start to end that faces the camera, a little in front of its place. */
static __inline__ void draw_strip(const vu0_q *start, const vu0_q *end, f32 width, f32 bias) {
    vu0_q saved[2];
    vu0_q eye, along, t, lift, side, near_side, far_side;

    eye = vu0_sub_xyz(D_0022CCC0, *start);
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
    D_00222490[0] = vu0_add_xyz(*start, near_side);
    D_00222490[1] = vu0_add_xyz(*start, far_side);
    D_00222490[2] = vu0_add_xyz(*end, near_side);
    D_00222490[3] = vu0_add_xyz(*end, far_side);
    D_002202F8 |= 1;
    func_0044DAB0(&D_00222490, 1);
}

/* Draws an animated strip between two points, blending the current frame into the next. */
void func_L15_004DDEB8(s32 time, vu0_q start, vu0_q end, f32 rate, f32 width) {
    u32 first = D_00222494.colors[0];
    u32 color = first & 0xFFFFFF;
    s32 alpha = first >> 24;
    f32 place = rate * 16.0f * time;
    s32 whole = place;
    f32 part = place - whole;
    s32 frame = whole & 0xF;
    s32 next = (frame + 1) % 16;
    u32 *colors;
    f32 *texcoords;
    f32 u, v, right, bottom;

    {
        u32 shade = color | ((s32)(alpha * (1.0f - part)) << 24);

        u = (frame % 4) * 0.25f;
        v = (frame >> 2) * 0.25f;
        right = u + 0.25f;
        bottom = v + 0.25f;
        colors = D_00222494.colors;
        *colors++ = shade;
        *colors++ = shade;
        *colors++ = shade;
        *colors++ = shade;
        texcoords = D_00222494.texcoords;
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
        u32 shade = color | ((s32)(alpha * part) << 24);

        u = (next % 4) * 0.25f;
        v = (next >> 2) * 0.25f;
        right = u + 0.25f;
        bottom = v + 0.25f;
        colors = D_00222494.colors;
        *colors++ = shade;
        *colors++ = shade;
        *colors++ = shade;
        *colors++ = shade;
        texcoords = D_00222494.texcoords;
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
