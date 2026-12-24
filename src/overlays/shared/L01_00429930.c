/* cflags: @divpad -mvu0-use-vf0-vf10 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    u32 *colors;
    TexCoord *texcoords;
} DrawColors;

typedef struct {
    u8 pad0[0x38];
    f32 f38;
    u8 pad3C[0x4B - 0x3C];
    u8 f4B;
    u8 pad4C[0x54 - 0x4C];
    s32 f54;
} Shot;

typedef struct {
    u8 pad0[0x10];
    u32 f10;
    u8 pad14[0x1C - 0x14];
    f32 f1C;
    u8 pad20[0x2C - 0x20];
    f32 f2C;
    f32 f30;
    u8 pad34[0x3C - 0x34];
    s32 f3C;
    u8 pad40[0x48 - 0x40];
    s32 f48;
    u8 pad4C[0x54 - 0x4C];
    s32 f54;
} ShotKind;

extern vu0_q *D_00222B10;
extern DrawColors D_00222B14;
extern TexCoord D_003AC8C0[][4];
extern u32 D_003BDC60[][4];

extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044D938(void *, s32, s32, s32);
extern u32 func_00453C68(u32, u32, f32);

/* Copies a sprite kind's four texture coordinates, moved by (u, v). */
static __inline__ void set_texcoords(s32 kind, f32 u, f32 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_00222B14.texcoords[i].u = D_003AC8C0[kind][i].u + u;
        D_00222B14.texcoords[i].v = D_003AC8C0[kind][i].v + v;
    }
}

/* Draws a shot's trail as a strip of eight corners along its way, in the team's colour, with a texture that moves. */
void func_L01_00429930(Shot *shot, ShotKind *kind, vu0_q at, vu0_q way, vu0_q side) {
    vu0_q near, far, edge = side;

    near = vu0_add_xyz(at, vu0_scale_xyz(way, vu0_load_x(kind->f30)));
    far = vu0_add_xyz(at, vu0_scale_xyz(way, vu0_float_x(1.0f - kind->f2C)));
    edge = vu0_resize_at(&edge, kind->f1C);
    D_00222B10[0] = vu0_add_xyz(at, edge);
    D_00222B10[1] = vu0_sub_xyz(at, edge);
    D_00222B10[2] = vu0_add_xyz(near, edge);
    D_00222B10[3] = vu0_sub_xyz(near, edge);
    D_00222B10[4] = vu0_add_xyz(far, edge);
    D_00222B10[5] = vu0_sub_xyz(far, edge);
    D_00222B10[6] = vu0_add_xyz(D_00222B10[0], way);
    D_00222B10[7] = vu0_add_xyz(D_00222B10[1], way);
    if (shot->f54 == -1) {
        D_00222B14.colors[0] = kind->f10 & 0xFFFFFF;
        D_00222B14.colors[2] = kind->f10;
    } else if (shot->f4B == 2) {
        u32 color = func_00453C68(D_003BDC60[shot->f54][0], 0x606060, 0.5f);

        D_00222B14.colors[0] = color;
        D_00222B14.colors[2] = color | 0x80000000;
    } else {
        u32 color = func_00453C68(D_003BDC60[shot->f54][0], 0x808080, 0.5f);

        D_00222B14.colors[0] = color;
        D_00222B14.colors[2] = color | 0x80000000;
    }
    D_00222B14.colors[1] = D_00222B14.colors[0];
    D_00222B14.colors[3] = D_00222B14.colors[2];
    D_00222B14.colors[4] = D_00222B14.colors[2];
    D_00222B14.colors[5] = D_00222B14.colors[2];
    D_00222B14.colors[6] = D_00222B14.colors[0];
    D_00222B14.colors[7] = D_00222B14.colors[0];
    set_texcoords(kind->f48, shot->f38, 0.0f);
    D_00222B14.texcoords[4] = D_00222B14.texcoords[0];
    D_00222B14.texcoords[5] = D_00222B14.texcoords[1];
    D_00222B14.texcoords[6] = D_00222B14.texcoords[2];
    D_00222B14.texcoords[7] = D_00222B14.texcoords[3];
    func_0044D538(&D_00222B10, kind->f3C);
    func_0044D2B8(&D_00222B10, kind->f54, 1, 1);
    func_0044D938(&D_00222B10, 8, 1, 1);
}
