/* Not matching yet: BYTES 147/548 (42 words differ) (tools/try_func.py func_L01_0052BC30 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf8 -fno-gcse */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[8];
    vu0_q f70[2];
} Quad;

typedef struct {
    Quad quad;
    vu0_q corner[4];
} Glow;

extern u8 D_00222B10[4];
extern s32 D_00220438;
extern vu0_q D_002301E0[];

extern void func_0044D538(void *, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044DB58(void *, Quad *, vu0_q *, s32);
extern void func_L01_0055B1C0(Quad *, s32, s32, s32);
extern void func_L01_0052BE58(void);

/* Draws the glow quad in front of the camera. */
void func_L01_0052BC30(void) {
    Glow glow;
    vu0_q origin, scale;
    vu0_q offset;
    u64 pa, pb, pc, pe;
    f32 zero, ten;
    s32 n;
    s32 i;

    scale = vu0_const_x(0x3D088889);
    for (n = 3; n != -1; n--) {
    }
    func_0044D538(D_00222B10, 0x1C);
    func_L01_0055B1C0(&glow.quad, 0x1C, 1, 0x40);
    glow.quad.color[0] = glow.quad.color[1] = glow.quad.color[2] = glow.quad.color[3] = 0x50106010;
    offset = vu0_pack(vu0_pair_const(0x3DCCCCCD, 0), vu0_pair_const(0, 0));
    offset = vu0_turn(offset, D_002301E0);
    origin = vu0_add_xyz(D_002301E0[-2], offset);
    pa = vu0_pair_const(0x3F800000, 0);
    pb = vu0_pair_const(0, 0x3F800000);
    pc = vu0_pair_const(0, 0xBF800000);
    pe = vu0_pair_const(0xBF800000, 0);
    glow.corner[0] = vu0_pack(pb, pa);
    glow.corner[1] = vu0_pack(pb, pe);
    glow.corner[2] = vu0_pack(pc, pa);
    glow.corner[3] = vu0_pack(pc, pe);
    for (i = 0; i < 4; i++) {
        glow.corner[i] = vu0_scale_xyz(glow.corner[i], vu0_from_quad(scale));
        glow.corner[i] = vu0_set_y(glow.corner[i], vu0_float_here(vu0_read_y(glow.corner[i]) * 1.3f));
        glow.corner[i] = vu0_turn(glow.corner[i], D_002301E0);
        glow.quad.v[i] = vu0_add_xyz(origin, glow.corner[i]);
        glow.quad.v[i] = vu0_set_w(glow.quad.v[i], vu0_w_const(0x3F80));
    }
    D_00220438 |= 1;
    zero = 0.0f;
    ten = 10.0f;
    glow.quad.uv[1] = zero;
    glow.quad.uv[3] = ten;
    glow.quad.uv[5] = zero;
    glow.quad.uv[7] = ten;
    func_0044D2B8(D_00222B10, 1, 1, 1);
    func_0044DB58(D_00222B10, &glow.quad, 0, 0);
    func_L01_0052BE58();
}
