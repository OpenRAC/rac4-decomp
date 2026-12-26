/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[8];
    vu0_q f70[2];
} BeamQuad;

typedef struct {
    u8 p0[0x330];
    f32 scroll_offset;
} Vars;

typedef struct {
    u8 p0[0x23];
    u8 f23;
    u8 p24[0xAC - 0x24];
    Vars *vars;
} Obj;

extern u8 quad_corners[4];
extern vu0_q camera_position;
extern s32 multiplayer_match_mode;
s32 flail_chain_first_color = 0xff202020;
s32 flail_chain_second_color = 0xff202020;
f32 D_00221658 = 0.06f;
f32 D_0022165C = 0.06f;
s32 flail_chain_texture_id = 0x11;
f32 flail_chain_taper_factor = 0.75f;
s32 D_00221668 = 1;
extern void gfx_draw_textured_quad(void *, BeamQuad *, vu0_q *, s32);
extern void quad_set_texture_state(BeamQuad *, s32, s32, s32);

/* Returns the vector scaled to length 1. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r = v;
    vu0_normalize(&r);
    return r;
}

/* Returns a minus b in x, y and z. */
static __inline__ vu0_q difference(const vu0_q *a, const vu0_q *b) {
    return vu0_sub_xyz(*a, *b);
}

/* Returns the vector scaled to the length; a zero vector stays zero. */
static __inline__ vu0_q resize(vu0_q v, f32 length) {
    vu0_q saved[2];
    return vu0_resize_in(v, length, saved);
}

/* resize for the far end: the sum of the squares has a slot of its own. */
static __inline__ vu0_q resize_far(vu0_q v, f32 length) {
    return vu0_resize_at_slot(&v, length);
}

/* Draws one segment of a beam between two points: a scrolling strip that faces the camera, and a second one over it with its own color
 * and width. */
void flail_chain_draw_segment(Obj *beam, vu0_q start, vu0_q end) {
    Vars *vars = beam->vars;
    BeamQuad quad;
    vu0_q along, along2, side, far_side, end_side, delta, offset, offset2;
    u32 color, color2;
    s32 i, n;

    /* The constructor loop of the strip's four corners, which are left as they are. */
    for (n = 3; n != -1; n--) {
    }
    if (D_00221668) {
        quad_set_texture_state(&quad, flail_chain_texture_id, 0, 0x80);
    } else {
        quad_set_texture_state(&quad, flail_chain_texture_id, 1, 0x80);
    }
    color = flail_chain_first_color;
    if (multiplayer_match_mode == 1) {
        color &= 0xFFFFFF;
        color |= beam->f23 * 0x1000000;
    }
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = color;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i * 2] = quad.uv[i * 2] - vars->scroll_offset;
        if (quad.uv[i * 2] <= 7.0f) {
            quad.uv[i * 2] = quad.uv[i * 2] + 7.0f;
        }
    }
    delta = difference(&start, &end);
    along = unit(delta);
    side = vu0_sub_xyz(start, camera_position);
    far_side = vu0_sub_xyz(end, camera_position);
    delta = along;
    side = vu0_cross_xyz(side, delta, side);
    end_side = resize(side, D_00221658);
    offset = end_side;
    end_side = vu0_cross_xyz(far_side, along, far_side);
    end_side = resize_far(end_side, D_0022165C);
    quad.v[0] = vu0_sub_xyz(start, offset);
    quad.v[1] = vu0_add_xyz(start, offset);
    quad.v[2] = vu0_sub_xyz(end, end_side);
    quad.v[3] = vu0_add_xyz(end, end_side);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    if (D_00221668) {
        quad_set_texture_state(&quad, flail_chain_texture_id, 0, 0x80);
    } else {
        quad_set_texture_state(&quad, flail_chain_texture_id, 1, 0x80);
    }
    color2 = flail_chain_second_color;
    if (multiplayer_match_mode == 1) {
        color2 &= 0xFFFFFF;
        color2 |= beam->f23 * 0x1000000;
    }
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = color2;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i * 2] = quad.uv[i * 2] - vars->scroll_offset;
        if (quad.uv[i * 2] <= 7.0f) {
            quad.uv[i * 2] = quad.uv[i * 2] + 7.0f;
        }
    }
    delta = difference(&start, &end);
    along2 = unit(delta);
    side = vu0_sub_xyz(start, camera_position);
    far_side = vu0_sub_xyz(end, camera_position);
    side = vu0_cross_xyz(side, along2, side);
    end_side = resize(side, D_00221658 * flail_chain_taper_factor);
    offset2 = end_side;
    end_side = vu0_cross_xyz(far_side, along2, far_side);
    end_side = resize_far(end_side, D_0022165C * flail_chain_taper_factor);
    quad.v[0] = vu0_sub_xyz(start, offset2);
    quad.v[1] = vu0_add_xyz(start, offset2);
    quad.v[2] = vu0_sub_xyz(end, end_side);
    quad.v[3] = vu0_add_xyz(end, end_side);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
}
