#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[4];
    s32 x4;
    u8 pad8[8];
    f32 x10;
    f32 x14;
} Sub50;

typedef struct {
    f32 x0;
    s32 x4;
    u8 x8[3];
    u8 pad0B[9];
    f32 x14;
    u8 pad18[0x14];
    s16 x2C;
    u8 pad2E[2];
    u8 x30;
    u8 pad31;
    u8 x32;
    u8 pad33[3];
    u8 x36;
    u8 pad37[5];
    u8 x3C;
    u8 pad3D[0x3B];
    s32 x78;
} Sub280;

typedef struct {
    u8 pad0[4];
    f32 x4;
    s32 x8;
} Sub3F0;

extern u8 D_003A0268[];

extern u8 *func_0046C1F0(s32, s32);
extern void func_0047C2F0(u8 *, u8 *);
extern f32 func_00472EB8(f32, f32);
extern void func_00484A60(u8 *);
extern void func_00489328(u8 *, f32, f32, f32, f32);
extern void func_00489398(u8 *, f32, f32, f32, f32, f32, f32, f32);
extern void func_00489438(u8 *, f32, f32, f32);
extern void func_00484EB0(u8 *, void *, s32);
extern void func_L01_0050F720(u8 *);

// Spawns a 0x2689 moby beside its parent: copies the position, sets up its movement and
// targeting values, and adds one to the parent's spawn counter (+0x6C8 of its vars).
u8 *func_L01_00510590(u8 *parent, u128 pos, s32 arg2, s32 deg, s32 level) {
    u8 *moby = func_0046C1F0(0x2689, 0x4F0);
    u8 *vars;
    u8 *pv;
    Sub50 *s50;
    Sub280 *s280;
    Sub3F0 *s3F0;
    s32 i;
    s32 n;

    func_0047C2F0(moby, parent);
    *(u16 *)(moby + 0x74) = *(u16 *)(parent + 0x74);
    vars = *(u8 **)(moby + 0xAC);
    *(u128 *)(moby + 0x10) = pos;
    s280 = (Sub280 *)(vars + 0x280);
    *(u128 *)(vars + 0x450) = pos;
    s50 = (Sub50 *)(vars + 0x50);
    *(s32 *)(vars + 0x438) = arg2;
    *(u16 *)(moby + 0x34) |= 0x20;
    *(Sub50 **)(vars + 0x1C) = s50;
    *(Sub280 **)(vars + 0) = s280;
    *(f32 *)(vars + 0x444) = func_00472EB8(12.0f, 19.0f) * (f32)deg * 0.017453292f;
    func_00484A60(moby);
    func_00489328(moby, 1.75f, 1.0f, 2.0f, 6.0f);
    func_00489398(moby, 0.012f, 0.012f, 0.15f, 0.18f, 0.120000005f, 0.120000005f, 0.32000002f);
    func_00489438(moby, 0.011170108f, 0.011170108f, 0.50265485f);
    s50->x14 = 2.0f;
    s50->x10 = 0.5f;
    *(s32 *)(vars + 0x50) = 0x101;
    s50->x4 = 0;
    func_00484EB0(moby, D_003A0268, 0);
    s3F0 = (Sub3F0 *)(vars + 0x3F0);
    s3F0->x4 = 16.0f;
    s3F0->x8 |= 4;
    *(u16 *)(moby + 0x36) |= 0x10;
    s280->x2C = 8;
    s280->x30 = 20;
    s280->x32 = 14;
    s280->x14 = 1.25f;
    s280->x3C = 1;
    s280->x78 &= ~0x100;
    s280->x78 &= ~0x400;
    s280->x36 = 0;
    if (s280->x4 < 2) {
        n = 170;
        s280->x4 = n;
        *(f32 *)(vars + 0x280) = (f32)n;
    }
    for (i = 0; i < 3; i++) {
        s280->x8[i] = level;
    }
    *(f32 *)(moby + 0x70) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f;
    pv = *(u8 **)(parent + 0xAC);
    *(s32 *)(pv + 0x6C8) += 1;
    *(s32 *)(vars + 0x47C) = -1;
    *(s32 *)(vars + 0x464) = *(s32 *)(pv + 0x408);
    func_L01_0050F720(moby);
    return moby;
}
