/* cflags: @divpad -G16 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x24];
    f32 x24;
} MobyClass;

typedef struct {
    u8 pad0[0x10];
    u128 x10;
    u8 pad20[0x24 - 0x20];
    MobyClass *x24;
    u8 pad28[0x30 - 0x28];
    u8 x30;
    u8 x31;
    u16 x32;
    u16 x34;
    u8 pad36[0x70 - 0x36];
    f32 x70;
    u8 pad74[0x98 - 0x74];
    s32 x98;
    u8 pad9C[0xA8 - 0x9C];
    s32 xA8;
    u8 padAC[0xF0 - 0xAC];
    u128 xF0;
} Moby;

typedef struct {
    u8 pad0[0x2B0];
    s32 x2B0;
} Sub2DF0;

typedef struct {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[0xAC - 0x21];
    Sub2DF0 *xAC;
} Obj2DF0;

typedef struct {
    u8 pad0[0x67];
    u8 x67;
} Sub2EF4;

typedef struct {
    u8 pad0[0x2B0];
    Sub2EF4 *x2B0;
    u8 pad2B4[0x2E8 - 0x2B4];
    s32 x2E8;
} Obj2EF4;

typedef struct Hero Hero;
typedef struct {
    u8 pad0[0x3C];
    s32 (*x3C)(Hero *, s32, s32, s32, s32);
} HeroVt;

struct Hero {
    u8 pad0[0x14];
    HeroVt *x14;
    u8 pad18[0xA0 - 0x18];
    u128 xA0;
    u128 xB0;
    u8 padC0[0x150 - 0xC0];
    u128 x150;
    u8 pad160[0x3BA - 0x160];
    s16 x3BA;
    u8 pad3BC[0x408 - 0x3BC];
    s16 x408;
    s16 x40A;
    u8 pad40C[0x414 - 0x40C];
    s16 x414;
    s16 x416;
    u8 pad418[0x2662 - 0x418];
    u8 x2662;
    u8 x2663;
    u8 pad2664[0x266D - 0x2664];
    u8 x266D;
    u8 pad266E[0x2DF0 - 0x266E];
    Obj2DF0 *x2DF0;
    u8 pad2DF4[0x2E20 - 0x2DF4];
    s32 x2E20;
    u8 pad2E24[0x2ED6 - 0x2E24];
    u8 x2ED6;
    u8 pad2ED7[0x2EE8 - 0x2ED7];
    s32 x2EE8;
    u8 pad2EEC[0x2EF0 - 0x2EEC];
    Moby *x2EF0;
    Obj2EF4 *x2EF4;
};

extern void func_0051A638(Hero *);
extern void func_00522BF8(Hero *, s32);
extern u128 func_004FE080(u128, f32);
extern void func_0047B6A8(Moby *, s32, u128, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32);
extern void func_004E2038(s32, s32, Moby *, s32);
extern void func_0053CCF0(Obj2EF4 *, u32, u16, s32);
extern void func_0041B500(u128, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u128);

typedef struct { s32 v; } S4;
extern S4 D_0021E6B4;
extern s32 D_001723B4[];
extern u128 D_00222290;

void func_L00_006BBF80(Hero *arg0) {
    Moby *s0 = arg0->x2EF0;

    if (s0 != NULL) {
        u128 vec;
        s0->x30 = 0xFF;
        s0->x32 = 0x40;
        s0->x31 = 1;
        s0->x10 = arg0->xA0;
        s0->xF0 = arg0->xB0;
        s0->x34 |= 1;
        s0->xA8 = 0;
        s0->x31 = 0;
        arg0->x14->x3C(arg0, 0, 1, 0, 1);
        if (D_0021E6B4.v == 1) {
            func_0051A638(arg0);
            if (arg0->x2EE8 != 0) {
                func_00522BF8(arg0, 0);
            }
        }
        arg0->x2663 = 1;
        arg0->x3BA = 0xC8;
        arg0->x414 = 0;
        arg0->x416 = 0;
        arg0->x40A = 0;
        arg0->x408 = 0;
        if (D_0021E6B4.v != 1) {
            arg0->x2E20 = 0;
        }
        arg0->x2EF0->x34 &= 0xEFFF;
        arg0->x2EF0->x98 = 0;
        vec = func_004FE080(arg0->x150, 1.0f / 12.0f);
        if (D_0021E6B4.v == 1) {
            f32 scale = s0->x70 / s0->x24->x24;
            s0->x70 = s0->x24->x24 * 2.0f;
            func_0047B6A8(s0, 0x7FFF, vec, 1, 0x14, 0xFF, 0xB4, 0, -0.2f, 3.0f, 6.0f, 5.0f, 15.0f, -1.0f, -1.0f, 0);
            s0->x70 = s0->x24->x24 * scale;
            func_004E2038(0x3D, 0, arg0->x2EF0, 0x251C);
        }
    }
    arg0->x2662 = 2;
    if (arg0->x2DF0 != NULL) {
        s32 b = arg0->x2DF0->x20;
        if (b == 0xFE) {
        } else if (b == 0xFD) {
        } else if (arg0->x2DF0->xAC != NULL) {
            arg0->x2DF0->xAC->x2B0 = 1;
        }
    }
    if (arg0->x2EF4 != NULL && arg0->x266D != 0) {
        Obj2EF4 *e = arg0->x2EF4;
        Sub2EF4 *child = e->x2B0;
        e->x2E8 = 0;
        if (child->x67 < 9 || child->x67 > 11) {
            func_0053CCF0(arg0->x2EF4, 0xFFFFFFFFU, 6, D_001723B4[0]);
        }
    }
    if (D_0021E6B4.v == 1) {
        func_0041B500(arg0->xA0, 1, 0xF, 0xA, 4, 8, 0x19, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                      0, 0, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, D_00222290);
    } else {
        func_0041B500(arg0->xA0, 1, 0xF, 0xA, 4, 8, 0x19, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                      0, 1, 0, 0, 1, 1, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, D_00222290);
    }
    arg0->x2ED6 = 1;
}
