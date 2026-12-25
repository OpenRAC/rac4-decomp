/* Not matching yet: SIZE ours 2240 / disc 2264 (tools/try_func.py func_L05_004DCA00 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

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

f32 D_002221F4 = 1.0f;
f32 D_002221F8 = 1.0f;
f32 D_002221FC = 1.0f;
f32 D_00222200 = 1.0f;
s32 D_00222204 = 1;
s32 D_00222208 = 1;
s32 D_0022220C = 1;
s32 D_00222218 = 1;
s32 D_0022221C = 1;
s32 D_00222220 = 1;
s32 D_00222224 = 1;
s32 D_00222228 = 1;
s32 D_0022222C = 1;
s32 D_00222230 = 1;
s32 D_00222234 = 1;
s32 D_00222238 = 1;
s32 D_0022223C = 1;
s32 D_00222240 = 1;
s32 D_00222244 = 1;
s32 D_00222248 = 1;
s32 D_0022224C = 1;
s32 D_00222250 = 1;
s32 D_00222254 = 1;
s32 D_00222258 = 1;
extern u8 D_00222910[4];
extern vu0_q D_0022D100;

extern void func_004FB980(Quad *);
extern void func_L01_0055B1C0(Quad *, s32, s32, s32);
extern void func_0044DB58(void *, Quad *, vu0_q *, s32);
extern f32 func_00472690(void);
extern void func_00452E98(void *, s32, u32, s32, f32, f32, f32);

/* Draws a shot as a layered streak: a scrolling ribbon in two halves along its direction, four narrower ones over it,
   and a glow at its position. */
void func_L05_004DCA00(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, Moby *moby) {
    Quad quad;
    vu0_q view, beam, near, far, side, last, start, end, tip, middle;
    Vars *vars = moby->vars;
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
    start = vu0_resize_at(&vars->f0, -0.17f);
    start = vu0_add_xyz(moby->pos, start);
    view = vu0_sub_xyz(moby->pos, D_0022D100);
    beam = vu0_resize_copy(vars->f0, -4.0f);
    end = vu0_add_xyz(start, beam);
    side = view; side = vu0_cross_xyz(side, beam, view);
    side = vu0_resize_copy(side, D_002221FC);
    quad.v[0] = vu0_add_xyz(moby->pos, side);
    quad.v[1] = vu0_sub_xyz(moby->pos, side);
    quad.v[2] = vu0_add_xyz(end, side);
    quad.v[3] = vu0_sub_xyz(end, side);
    func_0044DB58(D_00222910, &quad, 0, 0);
    quad.color[0] = quad.color[2];
    quad.color[1] = quad.color[3];
    quad.color[2] = quad.color[3] = 0x801010;
    quad.v[0] = quad.v[2];
    quad.v[1] = quad.v[3];
    quad.v[2] = vu0_add_xyz(quad.v[2], beam);
    quad.v[3] = vu0_add_xyz(quad.v[3], beam);
    func_0044DB58(D_00222910, &quad, 0, 0);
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
    side = vu0_resize_at(&side, D_002221F4);
    quad.v[0] = vu0_add_xyz(moby->pos, side);
    quad.v[1] = vu0_sub_xyz(moby->pos, side);
    far = vu0_add_xyz(moby->pos, beam);
    far = vu0_add_xyz(far, beam);
    quad.v[2] = vu0_add_xyz(far, side);
    quad.v[3] = vu0_sub_xyz(far, side);
    func_0044DB58(D_00222910, &quad, 0, 0);
    quad.color[0] = quad.color[1] = (D_00222248 << 24) | (D_00222244 << 16) | (D_00222240 << 8) | D_0022223C;
    quad.color[2] = quad.color[3] = (D_00222244 << 16) | (D_00222240 << 8) | D_0022223C;
    side = vu0_resize_at(&side, D_002221F8);
    near = vu0_resize_at(&vars->f0, -0.1f);
    near = vu0_add_xyz(moby->pos, near);
    quad.v[0] = vu0_add_xyz(near, side);
    quad.v[1] = vu0_sub_xyz(near, side);
    far = vu0_add_xyz(near, beam);
    far = vu0_add_xyz(far, beam);
    quad.v[2] = vu0_add_xyz(far, side);
    quad.v[3] = vu0_sub_xyz(far, side);
    func_0044DB58(D_00222910, &quad, 0, 0);
    quad.color[0] = quad.color[1] = (D_00222258 << 24) | (D_00222254 << 16) | (D_00222250 << 8) | D_0022223C;
    quad.color[2] = quad.color[3] = (D_00222254 << 16) | (D_00222250 << 8) | D_0022224C;
    side = vu0_resize_at(&side, D_002221F8);
    near = vu0_resize_at(&vars->f0, -0.1f);
    near = vu0_add_xyz(moby->pos, near);
    quad.v[0] = vu0_add_xyz(near, side);
    quad.v[1] = vu0_sub_xyz(near, side);
    far = vu0_add_xyz(near, beam);
    far = vu0_add_xyz(far, beam);
    quad.v[2] = vu0_add_xyz(far, side);
    quad.v[3] = vu0_sub_xyz(far, side);
    func_0044DB58(D_00222910, &quad, 0, 0);
    quad.color[0] = quad.color[1] = 0x40FFFFFF;
    quad.color[2] = quad.color[3] = (D_00222244 << 16) | (D_00222240 << 8) | D_0022223C;
    side = vu0_resize_at(&side, D_002221F4);
    quad.v[0] = vu0_add_xyz(moby->pos, side);
    quad.v[1] = vu0_sub_xyz(moby->pos, side);
    last = vu0_resize_at(&vars->f0, -0.6f);
    far = vu0_add_xyz(moby->pos, last);
    far = vu0_add_xyz(far, last);
    quad.v[2] = vu0_add_xyz(far, side);
    quad.v[3] = vu0_sub_xyz(far, side);
    func_0044DB58(D_00222910, &quad, 0, 0);
    func_00452E98(&moby->pos, D_00222204, D_00222218, 1, D_00222200, 0.08f, func_00472690());
}
