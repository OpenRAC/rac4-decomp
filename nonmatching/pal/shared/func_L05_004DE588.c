/* cflags: @divpad -mvu0-use-vf0-vf8 */
/* PAL near miss. SIZE ours 2252 / disc 2264.
 * Check: python3 tools/check_func.py --version pal func_L05_004DE588 nonmatching/pal/shared/func_L05_004DE588.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 u;
    f32 v;
} Uv;

typedef struct {
    vu0_q v[4];
    u32 color[4];
    Uv uv[4];
    s64 regs[4];
} Quad;

typedef struct {
    vu0_q direction;
    u8 pad10[0x28 - 0x10];
    f32 scroll;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern u8 D_L00_00222350[4];
extern vu0_q D_L00_0022CAC0;
extern void func_0044E200(void *, Quad *, vu0_q *, s32);
extern void func_004536B8(void *, s32, u32, s32, f32, f32, f32);
extern f32 func_00472F70(void);
extern void func_004FC9F0(Quad *);
extern void func_L01_0055DDB0(Quad *, s32, s32, s32);

f32 D_L05_002222A4 = 0.2f;
f32 D_L05_002222A8 = 0.4f;
f32 D_L05_002222AC = 0.1f;
f32 D_L05_002222B0 = 0.3f;
s32 D_L05_002222B4 = 0x13;
s32 D_L05_002222B8 = 0x2F;
s32 D_L05_002222BC = 0x29;
u32 D_L05_002222C8 = 0x60204080;
s32 D_L05_002222CC = 0xFF;
s32 D_L05_002222D0 = 0xFF;
s32 D_L05_002222D4 = 0xFF;
s32 D_L05_002222D8 = 0xFF;
s32 D_L05_002222DC = 0xFF;
s32 D_L05_002222E0 = 0xFF;
s32 D_L05_002222E4 = 0xFF;
s32 D_L05_002222E8 = 0x40;
s32 D_L05_002222EC = 0x96;
s32 D_L05_002222F0 = 0x20;
s32 D_L05_002222F4 = 0xA;
s32 D_L05_002222F8 = 0x40;
s32 D_L05_002222FC = 0x20;
s32 D_L05_00222300 = 0x14;
s32 D_L05_00222304 = 0x20;
s32 D_L05_00222308 = 0x20;

/* Draws the streak of a shot: a scrolling strip behind the head, a second one that fades out, three strips in the glow's
   colors and a spark at the head. The parameters before the shot are not used. */
void func_L05_004DE588(void *unused, s32 texture, u32 color, s32 style, s32 count, Moby *moby) {
    Quad quad;
    Vars *vars = moby->vars;
    vu0_q way;
    vu0_q base;
    vu0_q from_camera;
    vu0_q tail;
    vu0_q far_end;
    vu0_q side;
    vu0_q tmp;
    vu0_q glow;
    vu0_q core;
    s32 i;

    {
        s32 n;

        for (n = 3; n != -1; n--) {
        }
    }
    func_004FC9F0(&quad);
    func_L01_0055DDB0(&quad, D_L05_002222B8, 0, 0x80);
    quad.color[0] = quad.color[1] = (D_L05_002222D8 << 24) | (D_L05_002222D4 << 16) | (D_L05_002222D0 << 8) | D_L05_002222CC;
    quad.color[2] = quad.color[3] = (D_L05_002222E8 << 24) | (D_L05_002222E4 << 16) | (D_L05_002222E0 << 8) | D_L05_002222DC;
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u -= vars->scroll;
        if (quad.uv[i].u <= 7.0f) {
            quad.uv[i].u += 7.0f;
        }
    }
    vars->scroll += 0.1f;
    if (vars->scroll >= 4.0f) {
        vars->scroll -= 4.0f;
    }
    tmp = vu0_resize_at(&vars->direction, -0.17f);
    way = vu0_add_xyz(moby->position, tmp);
    from_camera = vu0_sub_xyz(moby->position, D_L00_0022CAC0);
    tmp = vu0_resize_at(&vars->direction, -4.0f);
    tail = tmp;
    far_end = vu0_add_xyz(way, tail);
    side = vu0_cross_xyz(from_camera, tail, from_camera);
    tmp = vu0_resize_at(&side, D_L05_002222AC);
    side = tmp;
    quad.v[0] = vu0_add_xyz(moby->position, side);
    quad.v[1] = vu0_sub_xyz(moby->position, side);
    quad.v[2] = vu0_add_xyz(far_end, side);
    quad.v[3] = vu0_sub_xyz(far_end, side);
    func_0044E200(D_L00_00222350, &quad, 0, 0);
    quad.color[0] = quad.color[2];
    quad.color[1] = quad.color[3];
    quad.color[3] = 0x801010;
    quad.color[2] = 0x801010;
    quad.v[0] = quad.v[2];
    quad.v[1] = quad.v[3];
    quad.v[2] = vu0_add_xyz(quad.v[2], tail);
    quad.v[3] = vu0_add_xyz(quad.v[3], tail);
    func_0044E200(D_L00_00222350, &quad, 0, 0);
    func_L01_0055DDB0(&quad, D_L05_002222BC, 1, 0x80);
    quad.color[0] = quad.color[1] = (D_L05_002222F8 << 24) | (D_L05_002222F4 << 16) | (D_L05_002222F0 << 8) | D_L05_002222EC;
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    quad.color[2] = quad.color[3] = (D_L05_002222F4 << 16) | (D_L05_002222F0 << 8) | D_L05_002222EC;
    tmp = vu0_resize_at(&side, D_L05_002222A4);
    side = tmp;
    quad.v[0] = vu0_add_xyz(moby->position, side);
    quad.v[1] = vu0_sub_xyz(moby->position, side);
    far_end = vu0_add_xyz(moby->position, tail);
    far_end = vu0_add_xyz(far_end, tail);
    quad.v[2] = vu0_add_xyz(far_end, side);
    quad.v[3] = vu0_sub_xyz(far_end, side);
    func_0044E200(D_L00_00222350, &quad, 0, 0);
    quad.color[0] = quad.color[1] = (D_L05_002222F8 << 24) | (D_L05_002222F4 << 16) | (D_L05_002222F0 << 8) | D_L05_002222EC;
    quad.color[2] = quad.color[3] = (D_L05_002222F4 << 16) | (D_L05_002222F0 << 8) | D_L05_002222EC;
    tmp = vu0_resize_at(&side, D_L05_002222A8);
    side = tmp;
    tmp = vu0_resize_at(&vars->direction, -0.1f);
    base = vu0_add_xyz(moby->position, tmp);
    quad.v[0] = vu0_add_xyz(base, side);
    quad.v[1] = vu0_sub_xyz(base, side);
    far_end = vu0_add_xyz(base, tail);
    far_end = vu0_add_xyz(far_end, tail);
    quad.v[2] = vu0_add_xyz(far_end, side);
    quad.v[3] = vu0_sub_xyz(far_end, side);
    func_0044E200(D_L00_00222350, &quad, 0, 0);
    quad.color[0] = quad.color[1] = (D_L05_00222308 << 24) | (D_L05_00222304 << 16) | (D_L05_00222300 << 8) | D_L05_002222EC;
    quad.color[2] = quad.color[3] = (D_L05_00222304 << 16) | (D_L05_00222300 << 8) | D_L05_002222FC;
    tmp = vu0_resize_at(&side, D_L05_002222A8);
    glow = tmp;
    tmp = vu0_resize_at(&vars->direction, -0.1f);
    base = vu0_add_xyz(moby->position, tmp);
    quad.v[0] = vu0_add_xyz(base, glow);
    quad.v[1] = vu0_sub_xyz(base, glow);
    far_end = vu0_add_xyz(base, tail);
    far_end = vu0_add_xyz(far_end, tail);
    quad.v[2] = vu0_add_xyz(far_end, glow);
    quad.v[3] = vu0_sub_xyz(far_end, glow);
    func_0044E200(D_L00_00222350, &quad, 0, 0);
    quad.color[0] = quad.color[1] = 0x40FFFFFF;
    quad.color[2] = quad.color[3] = (D_L05_002222F4 << 16) | (D_L05_002222F0 << 8) | D_L05_002222EC;
    tmp = vu0_resize_at(&glow, D_L05_002222A4);
    core = tmp;
    quad.v[0] = vu0_add_xyz(moby->position, core);
    quad.v[1] = vu0_sub_xyz(moby->position, core);
    tmp = vu0_resize_at(&vars->direction, -0.6f);
    far_end = vu0_add_xyz(moby->position, tmp);
    far_end = vu0_add_xyz(far_end, tmp);
    quad.v[2] = vu0_add_xyz(far_end, core);
    quad.v[3] = vu0_sub_xyz(far_end, core);
    func_0044E200(D_L00_00222350, &quad, 0, 0);
    func_004536B8(&moby->position, D_L05_002222B4, D_L05_002222C8, 1, D_L05_002222B0, 0.08f, func_00472F70());
}
