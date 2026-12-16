/* cflags: -O2 -G8 */
#include "common.h"

typedef struct S0_497990 S0_497990;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(S0_497990 *);
} Vtbl_497990;

struct S0_497990 {
    u8 pad0[0x14];
    Vtbl_497990 *f14;
    u8 pad18[0x266D - 0x18];
    u8 f266D;
    u8 pad266E[0x2F00 - 0x266E];
    s32 f2F00;
};

typedef struct {
    u8 pad0[0x2B8];
    S0_497990 *f2B8;
    S0_497990 *f2BC;
} Sub2D0_497990;

typedef struct {
    u8 pad0[0x2D0];
    Sub2D0_497990 *f2D0;
} Inner_497990;

typedef struct {
    u8 pad0[0xAC];
    Inner_497990 *fAC;
} Arg_497990;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    f32 f30;
    u8 pad34[4];
    s32 f38;
    u8 pad3C[4];
    f32 f40;
    u8 pad44[4];
    s32 f48;
    u8 pad4C[0x470 - 0x4C];
} Struct_0022CD80;

extern Struct_0022CD80 D_0022CD80[];
s32 func_004E6970(s32, s32);
void func_005D7268(s32, s32, Arg_497990 *);

void func_L04_00497990(Arg_497990 *arg0) {
    Inner_497990 *s2 = arg0->fAC;
    s32 s1 = -1;
    S0_497990 *s0 = s2->f2D0->f2B8;
    if (s0 != NULL && s0->f266D != 0) {
        s32 idx = s0->f14->f4C(s0);
        Struct_0022CD80 *p;
        func_004E6970(0x12, s0->f2F00);
        p = &D_0022CD80[idx];
        p->f20 = 0.3f;
        p->f30 = 0.1f;
        p->f40 = 0.01f;
        p->f28 = 0x18;
        p->f38 = 0x18;
        p->f48 = 0x18;
        p->f2C = 0;
    }
    s0 = s2->f2D0->f2BC;
    if (s0 != NULL && s0->f266D != 0) {
        func_004E6970(0x12, s0->f2F00);
        s1 = s0->f14->f4C(s0);
    }
    if (s1 >= 0) {
        Struct_0022CD80 *p = &D_0022CD80[s1];
        p->f20 = 0.3f;
        p->f30 = 0.1f;
        p->f40 = 0.01f;
        p->f28 = 0x18;
        p->f38 = 0x18;
        p->f48 = 0x18;
        p->f2C = 0;
    }
    func_005D7268(2, 0, arg0);
}
