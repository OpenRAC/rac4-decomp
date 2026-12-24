/* cflags: @divpad -mvu0-use-vf0-vf9 */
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
    u8 pad0[0x4B];
    u8 f4B;
    u8 pad4C[0x54 - 0x4C];
    s32 f54;
} Shot;

typedef struct {
    u8 pad0[0x14];
    u32 f14;
    u8 pad18[0x20 - 0x18];
    f32 f20;
    u8 pad24[0x34 - 0x24];
    f32 f34;
    u8 pad38[0x40 - 0x38];
    s32 f40;
    u8 pad44[0x4C - 0x44];
    s32 f4C;
    u8 pad50[0x54 - 0x50];
    s32 f54;
    s32 f58;
} ShotKind;

extern vu0_q *D_00222B10;
extern DrawColors D_00222B14;
extern u8 D_003AC8C0[];
extern u32 D_003BDC60[][4];

extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044D938(void *, s32, s32, s32);
extern void func_00453718(void *, const void *, u32);

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Draws a shot's trail as a strip of six corners: a quad and its tip along the way, in the team's colour. */
void func_L01_00429CB8(Shot *shot, ShotKind *kind, vu0_q at, vu0_q way, vu0_q side) {
    vu0_q middle, saved[2];

    side = vu0_resize_in(side, kind->f20, saved);
    D_00222B10[0] = vu0_add_xyz(at, side);
    D_00222B10[1] = vu0_sub_xyz(at, side);
    middle = vu0_add_xyz(at, vu0_scale_xyz(way, vu0_load_x(kind->f34)));
    D_00222B10[2] = vu0_add_xyz(middle, side);
    D_00222B10[3] = vu0_sub_xyz(middle, side);
    D_00222B10[4] = vu0_add_xyz(D_00222B10[0], way);
    D_00222B10[5] = vu0_add_xyz(D_00222B10[1], way);
    func_00453718(D_00222B14.texcoords, entry(D_003AC8C0, kind->f4C), 0x20);
    D_00222B14.texcoords[4] = D_00222B14.texcoords[0];
    D_00222B14.texcoords[5] = D_00222B14.texcoords[1];
    if (shot->f54 == -1) {
        D_00222B14.colors[0] = kind->f14 & 0xFFFFFF;
        D_00222B14.colors[2] = kind->f14;
    } else if (shot->f4B == 2) {
        D_00222B14.colors[0] = D_003BDC60[shot->f54][0];
        D_00222B14.colors[2] = D_003BDC60[shot->f54][0] | 0x80000000;
    } else {
        D_00222B14.colors[0] = D_003BDC60[shot->f54][1];
        D_00222B14.colors[2] = D_003BDC60[shot->f54][1] | 0x80000000;
    }
    D_00222B14.colors[1] = D_00222B14.colors[0];
    D_00222B14.colors[3] = D_00222B14.colors[2];
    D_00222B14.colors[4] = D_00222B14.colors[0];
    D_00222B14.colors[5] = D_00222B14.colors[0];
    func_0044D538(&D_00222B10, kind->f40);
    func_0044D2B8(&D_00222B10, kind->f58, 1, 1);
    func_0044D938(&D_00222B10, 6, 1, 1);
}
