#include "common.h"

typedef struct Ent {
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
} Ent;

typedef struct Obj Obj;
typedef struct VT {
    u8 pad0[0x4C];
    s32 (*f4C)(Obj *);
} VT;
struct Obj {
    u8 pad0[0x14];
    VT *vt;
};

extern Ent D_0022D2C0[];
extern s32 D_0021E714;
extern s32 D_0021E718;
extern s32 D_0021DE98;
extern s32 D_0021EAD8;

extern void func_00439288(s32, s32);
extern s16 func_004E2EF0(s32, s32, u8 *);
extern void func_L04_00524D88(s32, s32, s32);

static inline Ent *ent(Obj *o) {
    return &D_0022D2C0[o->vt->f4C(o)];
}

static inline void setup(s32 i) {
    Ent *e = &D_0022D2C0[i];
    e->f20 = 0.5f;
    e->f28 = 25;
    e->f2C = 0;
    e->f30 = 0.2f;
    e->f38 = 25;
    e->f2C = 0;
    e->f40 = 0.02f;
    e->f48 = 25;
    e->f2C = 0;
}

void func_L05_0046A328(u8 *moby) {
    u8 *vars;
    u8 *o;
    u8 *p;
    s32 j;
    f32 max;
    f32 cur;

    vars = *(u8 **)(moby + 0xAC);
    o = *(u8 **)(*(u8 **)(vars + 0x170) + 0x2B8);
    if (o != NULL && o[0x266D] != 0) {
        func_00439288(0x12, *(s32 *)(o + 0x2F00));
        ent((Obj *)o)->f20 = 0.5f;
        ent((Obj *)o)->f28 = 25;
        ent((Obj *)o)->f2C = 0;
        ent((Obj *)o)->f30 = 0.2f;
        ent((Obj *)o)->f38 = 25;
        ent((Obj *)o)->f2C = 0;
        ent((Obj *)o)->f40 = 0.02f;
        ent((Obj *)o)->f48 = 25;
        ent((Obj *)o)->f2C = 0;
    }
    j = -1;
    o = *(u8 **)(*(u8 **)(vars + 0x170) + 0x2BC);
    if (o != NULL && o[0x266D] != 0) {
        func_00439288(0x12, *(s32 *)(o + 0x2F00));
        j = ((Obj *)o)->vt->f4C((Obj *)o);
    }
    if (j >= 0) {
        setup(j);
    }
    func_004E2EF0(6, 0, moby);
    if (D_0021E714 == 0 && D_0021E718 == 0 && D_0021DE98 == 7 && D_0021EAD8 == 1) {
        p = *(u8 **)(vars + 0x170);
        max = *(f32 *)(p + 0x2EC);
        cur = *(f32 *)(p + 0x2E8);
        if (cur < max * 0.3f) {
            func_L04_00524D88(0x2734, 0xDC, 2);
        } else if (cur < max * 0.6f) {
            func_L04_00524D88(0x2733, 0xDB, 2);
        } else if (cur < max * 0.95f) {
            func_L04_00524D88(0x272C, 0xD4, 2);
        }
    }
}
