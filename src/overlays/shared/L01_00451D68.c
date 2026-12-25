/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[8];
    vu0_q f70[2];
} Quad;

typedef struct {
    u8 p0[0x330];
    f32 f330;
} Vars;

typedef struct {
    u8 p0[0x23];
    u8 f23;
    u8 p24[0xAC - 0x24];
    Vars *vars;
} Obj;

extern u8 quad_corners[4];
extern vu0_q camera_position;
extern s32 D_0021E824;
s32 D_00221650 = 0xff202020;
s32 D_00221654 = 0xff202020;
f32 D_00221658 = 0.06f;
f32 D_0022165C = 0.06f;
s32 D_00221660 = 0x11;
f32 D_00221664 = 0.75f;
s32 D_00221668 = 1;
extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);
extern void func_L01_0055B1C0(Quad *, s32, s32, s32);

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
void func_L01_00451D68(Obj *beam, vu0_q start, vu0_q end) {
    Vars *vars = beam->vars;
    Quad quad;
    vu0_q along, along2, side, far_side, end_side, delta, offset, offset2;
    u32 color, color2;
    s32 i, n;

    /* The constructor loop of the strip's four corners, which are left as they are. */
    for (n = 3; n != -1; n--) {
    }
    if (D_00221668) {
        func_L01_0055B1C0(&quad, D_00221660, 0, 0x80);
    } else {
        func_L01_0055B1C0(&quad, D_00221660, 1, 0x80);
    }
    color = D_00221650;
    if (D_0021E824 == 1) {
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
        quad.uv[i * 2] = quad.uv[i * 2] - vars->f330;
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
        func_L01_0055B1C0(&quad, D_00221660, 0, 0x80);
    } else {
        func_L01_0055B1C0(&quad, D_00221660, 1, 0x80);
    }
    color2 = D_00221654;
    if (D_0021E824 == 1) {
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
        quad.uv[i * 2] = quad.uv[i * 2] - vars->f330;
        if (quad.uv[i * 2] <= 7.0f) {
            quad.uv[i * 2] = quad.uv[i * 2] + 7.0f;
        }
    }
    delta = difference(&start, &end);
    along2 = unit(delta);
    side = vu0_sub_xyz(start, camera_position);
    far_side = vu0_sub_xyz(end, camera_position);
    side = vu0_cross_xyz(side, along2, side);
    end_side = resize(side, D_00221658 * D_00221664);
    offset2 = end_side;
    end_side = vu0_cross_xyz(far_side, along2, far_side);
    end_side = resize_far(end_side, D_0022165C * D_00221664);
    quad.v[0] = vu0_sub_xyz(start, offset2);
    quad.v[1] = vu0_add_xyz(start, offset2);
    quad.v[2] = vu0_sub_xyz(end, end_side);
    quad.v[3] = vu0_add_xyz(end, end_side);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
}
