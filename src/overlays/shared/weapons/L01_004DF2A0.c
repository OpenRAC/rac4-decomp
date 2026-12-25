/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    struct { f32 x, y; } uv[4];
    s64 f70;
    s64 f78[3];
} Quad;

typedef struct {
    vu0_q direction;
    u8 p10[0x1C - 0x10];
    f32 roll;
    u8 p20[0x28 - 0x20];
    f32 scroll;
} Vars;

typedef struct {
    u8 p0[0x10];
    vu0_q pos;
    u8 p20[0xAC - 0x20];
    Vars *vars;
} Obj;

f32 D_00222318 = 0.2f;
f32 D_0022231C = 0.1f;
f32 D_00222320 = 0.4f;
f32 D_00222324 = 0.2f;
s32 D_00222328 = 0x31;
f32 D_0022232C = 0.75f;
u32 D_00222330 = 0x20204080;
s32 D_00222334 = 0x5A;
s32 D_00222338 = 0x64;
s32 D_0022233C = 0x3C;
f32 D_00222340 = 10.0f;
f32 D_00222344 = 10.0f;
s32 D_00222348 = 0x35;
s32 D_0022234C[1] = { 0x38 };
s32 D_00222358 = 0xFF;
s32 D_0022235C = 0xFF;
s32 D_00222360 = 0xFF;
s32 D_00222364 = 0xFF;
s32 D_00222368 = 0x80;
s32 D_0022236C = 0x40;
s32 D_00222370 = 0x20;
s32 D_00222374 = 0x80;
s32 D_00222378 = 0x80;
s32 D_0022237C = 0x80;
s32 D_00222380 = 0x80;
s32 D_00222388 = 0x80;
s32 D_0022238C = 0x80;
s32 D_00222390 = 0x80;
f32 D_00222398 = 0.75f;
f32 D_0022239C = 0.0f;
extern f32 D_002223A4[];
extern s32 quad_corners[2];
extern vu0_q camera_position;
extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);
extern void func_L01_004DF178(Quad *);
extern void func_L01_0055B1C0(Quad *, s32, s32, s32);
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 rand_angle(void);
extern void draw_billboard(vu0_q *, s32, u32, s32, f32, f32, f32);

/* The point two steps ahead of from. */
static __inline__ vu0_q two_steps(vu0_q from, const vu0_q *step) {
    vu0_q to = vu0_add_xyz(from, *step);

    return vu0_add_xyz(to, *step);
}

/* The cross product of two vectors in memory. */
static __inline__ vu0_q cross_at(const vu0_q *a, const vu0_q *b) {
    return vu0_cross_xyz(*a, *b, *a);
}

/* A colour word from its four channels. */
static __inline__ u32 pack_color(s32 a, s32 b, s32 g, s32 r) {
    return (a << 24) | (b << 16) | (g << 8) | r;
}

/* Colours the two ends of a strip, corners 0 and 1 and corners 2 and 3. */
static __inline__ void set_ends(Quad *quad, s32 a, s32 b, s32 g, s32 r, s32 a2, s32 b2, s32 g2, s32 r2) {
    quad->color[0] = quad->color[1] = pack_color(a, b, g, r);
    quad->color[2] = quad->color[3] = pack_color(a2, b2, g2, r2);
}

/* Draws a streak shot: a trail of two scrolling strips behind it, four strips along its way that share a rolling texture
 * and widen or narrow from one to the next, and two glows. step and v hold the vector at hand; of the arguments only the
 * object is used. */
void func_L01_004DF2A0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, Obj *shot) {
    Quad quad;
    Vars *vars = shot->vars;
    vu0_q u, step, view, trail, tail, side, half, edge, v, at_end;
    f32 roll, c, s;
    s32 i, k, n;

    /* the empty constructor of the four corners */
    for (n = 3; n != -1; n--) {
    }
    func_L01_004DF178(&quad);
    func_L01_0055B1C0(&quad, D_00222348, 1, 0x80);
    set_ends(&quad, D_00222364, D_00222360, D_0022235C, D_00222358, D_00222374, D_00222370, D_0022236C, D_00222368);
    quad.uv[0].x = 0.0f;
    quad.uv[0].y = 0.0f;
    quad.uv[1].x = 0.0f;
    quad.uv[1].y = 1.0f;
    quad.uv[2].x = 1.0f;
    quad.uv[2].y = 0.0f;
    quad.uv[3].x = 1.0f;
    quad.uv[3].y = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i].x = quad.uv[i].x - vars->scroll;
        if (quad.uv[i].x <= 7.0f) {
            quad.uv[i].x = quad.uv[i].x + 7.0f;
        }
    }
    vars->scroll = vars->scroll + 0.1f;
    if (4.0f <= vars->scroll) {
        vars->scroll = vars->scroll - 4.0f;
    }
    view = vu0_sub_xyz(shot->pos, camera_position);
    trail = step = vu0_resize_at(&vars->direction, -D_00222344);
    v = trail;
    tail = vu0_add_xyz(shot->pos, v);
    step = cross_at(&view, &v);
    side = step = vu0_resize_at(&step, D_00222324);
    step = vu0_resize_copy(vars->direction, D_002223A4[0]);
    v = vu0_add_xyz(shot->pos, step);
    quad.v[0] = vu0_add_xyz(v, side);
    quad.v[1] = vu0_sub_xyz(v, side);
    quad.v[2] = vu0_add_xyz(tail, side);
    quad.v[3] = vu0_sub_xyz(tail, side);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    quad.color[0] = quad.color[2];
    quad.color[1] = quad.color[3];
    quad.color[2] = quad.color[3] = 0x801010;
    quad.v[0] = quad.v[2];
    quad.v[1] = quad.v[3];
    quad.v[2] = vu0_add_xyz(quad.v[2], trail);
    quad.v[3] = vu0_add_xyz(quad.v[3], trail);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    half = v = vu0_resize_at(&vars->direction, -4.0f);
    quad.uv[0].x = 0.0f;
    quad.uv[0].y = 0.0f;
    quad.uv[1].x = 0.0f;
    quad.uv[1].y = 1.0f;
    quad.uv[2].x = 1.0f;
    quad.uv[2].y = 0.0f;
    quad.uv[3].x = 1.0f;
    quad.uv[3].y = 1.0f;
    roll = vars->roll;
    c = math_cos(roll);
    s = math_sin(roll);
    for (k = 0; k < 4; k++) {
        f32 at[2];
        at[0] = quad.uv[k].x - 0.5f;
        at[1] = quad.uv[k].y - 0.5f;
        quad.uv[k].x = at[0] * c - at[1] * s;
        quad.uv[k].y = at[0] * s + at[1] * c;
        quad.uv[k].x += 0.5f;
        quad.uv[k].y += 0.5f;
    }
    vars->roll = angle_add(vars->roll, D_00222340 * 0.017453292f);
    func_L01_0055B1C0(&quad, D_0022234C[0], 1, 0x80);
    quad.f70 = 5;
    set_ends(&quad, D_00222334, D_00222380, D_0022237C, D_00222378, 0, D_00222390, D_0022238C, D_00222388);
    edge = v = vu0_resize_at(&side, D_00222318);
    u = vu0_resize_copy(vars->direction, D_002223A4[0]);
    v = vu0_add_xyz(shot->pos, u);
    quad.v[0] = vu0_add_xyz(v, edge);
    quad.v[1] = vu0_sub_xyz(v, edge);
    u = two_steps(v, &half);
    quad.v[2] = vu0_add_xyz(u, edge);
    quad.v[3] = vu0_sub_xyz(u, edge);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    set_ends(&quad, D_00222334, D_00222380, D_0022237C, D_00222378, 0, D_00222390, D_0022238C, D_00222388);
    edge = v = vu0_resize_at(&edge, D_0022231C);
    u = vu0_resize_copy(vars->direction, D_00222398);
    v = vu0_add_xyz(shot->pos, u);
    quad.v[0] = vu0_add_xyz(v, edge);
    quad.v[1] = vu0_sub_xyz(v, edge);
    u = two_steps(v, &half);
    quad.v[2] = vu0_add_xyz(u, edge);
    quad.v[3] = vu0_sub_xyz(u, edge);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    set_ends(&quad, D_0022233C, D_00222380, D_0022237C, D_00222378, 0, D_00222390, D_0022238C, D_00222388);
    edge = v = vu0_resize_at(&edge, D_00222320);
    u = vu0_resize_copy(vars->direction, D_00222398);
    v = vu0_add_xyz(shot->pos, u);
    quad.v[0] = vu0_add_xyz(v, edge);
    quad.v[1] = vu0_sub_xyz(v, edge);
    u = two_steps(v, &half);
    quad.v[2] = vu0_add_xyz(u, edge);
    quad.v[3] = vu0_sub_xyz(u, edge);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    set_ends(&quad, D_00222338, 0xFF, 0xFF, 0xFF, 0, D_00222390, D_0022238C, D_00222388);
    edge = u = vu0_resize_at(&edge, D_00222318);
    u = vu0_resize_copy(vars->direction, D_0022239C);
    at_end = vu0_add_xyz(shot->pos, u);
    quad.v[0] = vu0_add_xyz(at_end, edge);
    quad.v[1] = vu0_sub_xyz(at_end, edge);
    v = vu0_resize_copy(vars->direction, -0.6f);
    at_end = vu0_add_xyz(at_end, v);
    at_end = vu0_add_xyz(at_end, v);
    quad.v[2] = vu0_add_xyz(at_end, edge);
    quad.v[3] = vu0_sub_xyz(at_end, edge);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    draw_billboard(&shot->pos, D_00222328, D_00222330, 1, D_0022232C, 0.08f, rand_angle());
    draw_billboard(&shot->pos, D_00222328, 0x80808080, 1, D_0022232C * 0.4f, 0.08f, rand_angle());
}
