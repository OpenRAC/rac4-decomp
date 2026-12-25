/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[8];
    vu0_q f70[2];
} Quad;

typedef struct {
    vu0_q f0;
    u8 p10[0x28 - 0x10];
    f32 f28;
} Vars;

typedef struct {
    u8 p0[0x10];
    vu0_q pos;
    u8 p20[0xAC - 0x20];
    Vars *vars;
} Moby;

f32 D_002221F4 = 0.2f;
f32 D_002221F8 = 0.4f;
f32 D_002221FC = 0.1f;
f32 D_00222200 = 0.3f;
s32 D_00222204 = 0x13;
s32 D_00222208 = 0x2F;
s32 D_0022220C = 0x29;
s32 D_00222218 = 0x60204080;
s32 D_0022221C = 0xFF;
s32 D_00222220 = 0xFF;
s32 D_00222224 = 0xFF;
s32 D_00222228 = 0xFF;
s32 D_0022222C = 0xFF;
s32 D_00222230 = 0xFF;
s32 D_00222234 = 0xFF;
s32 D_00222238 = 0x40;
s32 D_0022223C = 0x96;
s32 D_00222240 = 0x20;
s32 D_00222244 = 10;
s32 D_00222248 = 0x40;
s32 D_0022224C = 0x20;
s32 D_00222250 = 0x14;
s32 D_00222254 = 0x20;
s32 D_00222258 = 0x20;
extern u8 D_00222910[4];
extern const vu0_q D_0022D100;

extern void func_004FB980(Quad *);
extern void func_L01_0055B1C0(Quad *, s32, s32, s32);
extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);
extern f32 rand_angle(void);
extern void draw_billboard(void *, s32, u32, s32, f32, f32, f32);

static inline vu0_q sum(const vu0_q *a, const vu0_q *b) {
    return vu0_add_xyz(*a, *b);
}

static inline vu0_q cross(const vu0_q *a, const vu0_q *b) {
    return vu0_cross_xyz(*b, *a, *b);
}

static inline void set_edge(vu0_q *v, const vu0_q *at, const vu0_q *side) {
    v[0] = vu0_add_xyz(*at, *side);
    v[1] = vu0_sub_xyz(*at, *side);
}

/* Draws a shot as a layered streak: a scrolling ribbon in two halves along its direction, four narrower ones over it,
   and a glow at its position. */
void func_L05_004DCA00(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, Moby *shot) {
    Quad quad;
    vu0_q view, beam, near, far, side, offset, start, way, edge, rim;
    Vars *vars = shot->vars;
    s32 i, n;

    for (n = 3; n != -1; n--) {
    }
    func_004FB980(&quad);
    func_L01_0055B1C0(&quad, D_00222208, 0, 0x80);
    quad.color[0] = quad.color[1] = (D_00222228 << 24) | (D_00222224 << 16) | (D_00222220 << 8) | D_0022221C;
    quad.color[2] = quad.color[3] = (D_00222238 << 24) | (D_00222234 << 16) | (D_00222230 << 8) | D_0022222C;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i * 2] -= vars->f28;
        if (quad.uv[i * 2] <= 7.0f) {
            quad.uv[i * 2] += 7.0f;
        }
    }
    vars->f28 += 0.1f;
    if (vars->f28 >= 4.0f) {
        vars->f28 -= 4.0f;
    }
    side = vu0_resize_at(&vars->f0, -0.17f);
    offset = shot->pos;
    start = vu0_add_xyz(offset, side);
    view = vu0_sub_xyz(offset, D_0022D100);
    side = vu0_resize_at_slot(&vars->f0, -4.0f);
    beam = side;
    offset = beam;
    side = cross(&offset, &view);
    far = sum(&start, &offset);
    way = vu0_resize_at(&side, D_002221FC);
    side = way;
    set_edge(&quad.v[0], &shot->pos, &side);
    set_edge(&quad.v[2], &far, &side);
    gfx_draw_textured_quad(D_00222910, &quad, 0, 0);
    quad.color[0] = quad.color[2];
    quad.color[1] = quad.color[3];
    quad.color[2] = quad.color[3] = 0x801010;
    quad.v[0] = quad.v[2];
    quad.v[1] = quad.v[3];
    quad.v[2] = vu0_add_xyz(quad.v[2], beam);
    quad.v[3] = vu0_add_xyz(quad.v[3], beam);
    gfx_draw_textured_quad(D_00222910, &quad, 0, 0);
    func_L01_0055B1C0(&quad, D_0022220C, 1, 0x80);
    quad.color[0] = quad.color[1] = (D_00222248 << 24) | (D_00222244 << 16) | (D_00222240 << 8) | D_0022223C;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    quad.color[2] = quad.color[3] = (D_00222244 << 16) | (D_00222240 << 8) | D_0022223C;
    way = vu0_resize_at(&side, D_002221F4);
    side = way;
    set_edge(&quad.v[0], &shot->pos, &side);
    far = vu0_add_xyz(shot->pos, beam);
    far = vu0_add_xyz(far, beam);
    set_edge(&quad.v[2], &far, &side);
    gfx_draw_textured_quad(D_00222910, &quad, 0, 0);
    quad.color[0] = quad.color[1] = (D_00222248 << 24) | (D_00222244 << 16) | (D_00222240 << 8) | D_0022223C;
    quad.color[2] = quad.color[3] = (D_00222244 << 16) | (D_00222240 << 8) | D_0022223C;
    way = vu0_resize_at(&side, D_002221F8);
    side = way;
    way = vu0_resize_at(&vars->f0, -0.1f);
    near = way;
    near = vu0_add_xyz(shot->pos, near);
    set_edge(&quad.v[0], &near, &side);
    far = vu0_add_xyz(near, beam);
    far = vu0_add_xyz(far, beam);
    set_edge(&quad.v[2], &far, &side);
    gfx_draw_textured_quad(D_00222910, &quad, 0, 0);
    quad.color[0] = quad.color[1] = (D_00222258 << 24) | (D_00222254 << 16) | (D_00222250 << 8) | D_0022223C;
    quad.color[2] = quad.color[3] = (D_00222254 << 16) | (D_00222250 << 8) | D_0022224C;
    way = vu0_resize_at(&side, D_002221F8);
    edge = way;
    way = vu0_resize_at(&vars->f0, -0.1f);
    near = way;
    near = vu0_add_xyz(shot->pos, near);
    set_edge(&quad.v[0], &near, &edge);
    far = vu0_add_xyz(near, beam);
    far = vu0_add_xyz(far, beam);
    set_edge(&quad.v[2], &far, &edge);
    gfx_draw_textured_quad(D_00222910, &quad, 0, 0);
    quad.color[0] = quad.color[1] = 0x40FFFFFF;
    quad.color[2] = quad.color[3] = (D_00222244 << 16) | (D_00222240 << 8) | D_0022223C;
    way = vu0_resize_at(&edge, D_002221F4);
    rim = way;
    set_edge(&quad.v[0], &shot->pos, &rim);
    way = vu0_resize_at(&vars->f0, -0.6f);
    offset = way;
    far = vu0_add_xyz(shot->pos, offset);
    far = vu0_add_xyz(far, offset);
    set_edge(&quad.v[2], &far, &rim);
    gfx_draw_textured_quad(D_00222910, &quad, 0, 0);
    draw_billboard(&shot->pos, D_00222204, D_00222218, 1, D_00222200, 0.08f, rand_angle());
}
