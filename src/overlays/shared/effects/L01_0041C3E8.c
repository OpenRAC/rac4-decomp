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
    u8 p0[0x18];
    u8 *f18;
    u8 p1C[0x30 - 0x1C];
    f32 f30;
    u8 p34[0x38 - 0x34];
    s32 f38;
    f32 f3C;
    u8 p40[0x50 - 0x40];
    vu0_q f50;
} Vars;

typedef struct {
    u8 p0[0x10];
    vu0_q pos;
    u8 f20;
    u8 p21[0xAC - 0x21];
    Vars *vars;
} Obj;

extern u8 quad_corners[4];
extern vu0_q camera_position;
s32 D_00221088 = 0x17;
s32 D_0022108C = 0x2C;
extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);
extern void func_L01_0055B1C0(Quad *, s32, s32, s32);

/* Draws a ray: a scrolling, fading ribbon in two halves that narrows toward the far point, and a second, narrower one over it. */
void func_L01_0041C3E8(Obj *tracer) {
    Vars *vars = tracer->vars;
    Quad quad;
    vu0_q view, half, end, side, tail;
    f32 alpha;
    s32 i, n;

    if (tracer == 0 || tracer->f20 == 0xFE || tracer->f20 == 0xFD) {
        return;
    }
    if (vars == 0) {
        return;
    }
    for (n = 3; n != -1; n--) {
    }
    alpha = (f32)vars->f38 * vars->f3C;
    func_L01_0055B1C0(&quad, D_00221088, 1, 0x80);
    quad.color[1] = ((s32)(alpha * 128.0f) << 24) | 0x4080FF;
    quad.color[0] = ((s32)(alpha * 128.0f) << 24) | 0x4080FF;
    quad.color[3] = ((s32)(alpha * 128.0f) << 24) | 0x909090;
    quad.color[2] = ((s32)(alpha * 128.0f) << 24) | 0x909090;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i * 2] = quad.uv[i * 2] + vars->f30;
        if (7.0f <= quad.uv[i * 2]) {
            quad.uv[i * 2] = quad.uv[i * 2] - 7.0f;
        }
    }
    vars->f30 = vars->f30 + 0.1f;
    if (4.0f <= vars->f30) {
        vars->f30 = vars->f30 - 4.0f;
    }
    view = vu0_sub_xyz(tracer->pos, camera_position);
    half = vu0_sub_xyz(vars->f50, tracer->pos);
    half = vu0_scale_xyz(half, vu0_const_x(0x3F000000));
    end = vu0_add_xyz(tracer->pos, half);
    side = vu0_cross_xyz(view, half, view);
    side = vu0_resize_at(&side, 1.4f);
    quad.v[0] = vu0_add_xyz(tracer->pos, side);
    quad.v[1] = vu0_sub_xyz(tracer->pos, side);
    side = vu0_resize_at(&side, 0.6f);
    quad.v[2] = vu0_add_xyz(end, side);
    quad.v[3] = vu0_sub_xyz(end, side);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    quad.color[0] = quad.color[2];
    quad.color[1] = quad.color[3];
    quad.color[3] = 0x804020;
    quad.color[2] = 0x804020;
    quad.v[0] = quad.v[2];
    quad.v[1] = quad.v[3];
    quad.v[2] = vu0_add_xyz(quad.v[2], half);
    quad.v[3] = vu0_add_xyz(quad.v[3], half);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    func_L01_0055B1C0(&quad, D_0022108C, 1, 0x80);
    quad.color[1] = ((s32)(alpha * 64.0f) << 24) | 0x40FF;
    quad.color[0] = ((s32)(alpha * 64.0f) << 24) | 0x40FF;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    quad.color[3] = 0x40FF;
    quad.color[2] = 0x40FF;
    side = vu0_resize_at(&side, 0.6f);
    quad.v[0] = vu0_add_xyz(tracer->pos, side);
    quad.v[1] = vu0_sub_xyz(tracer->pos, side);
    tail = vu0_add_xyz(tracer->pos, half);
    tail = vu0_add_xyz(tail, half);
    quad.v[2] = vu0_add_xyz(tail, side);
    quad.v[3] = vu0_sub_xyz(tail, side);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
}
