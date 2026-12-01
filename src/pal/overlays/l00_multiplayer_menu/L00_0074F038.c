#include "common.h"

typedef struct Sub {
    u8 _p0[0x2E0];
    u8 x2E0;
} Sub;

typedef struct Ctx {
    u8 _p0[0xE0];
    Sub *xE0;
    u8 _pE4[0x34];
    s32 x118;
} Ctx;

typedef struct VTable {
    u8 _p0[0x44];
    s32 (*get)(void *);
} VTable;

typedef struct Item {
    u8 _p0[0x58];
    VTable *vt;
} Item;

typedef struct Self {
    u8 _p0[0xB0];
    Item *items[0x60];
    s32 x230;
} Self;

extern Ctx *D_00220DD4;
extern u8 D_00172444[];
extern u8 D_002213B8[];

extern void func_L00_007697C0(s32 id);
extern void func_0045CEE0(void);
extern s32 func_0045E850(s32);
extern s32 func_L00_0071D890(Ctx *a0, void *a1, s32 text, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);
extern s32 func_L00_0071F3B8(Self *);
extern void func_L00_0071F8B0(Self *, u32);

s32 func_L00_0074F038(Self *self, s32 msg)
{
    s32 v;
    Item *it;
    Ctx *c;

    if (msg == 5) {
        func_L00_007697C0(0xE);
        func_0045CEE0();
        return 1;
    }
    if (msg == 7) {
        v = self->x230;
        if (v == 1) {
            if (D_00172444[0] != 0) {
                func_L00_007697C0(0x14);
                D_00220DD4->x118 = 0xE;
            } else {
                func_L00_007697C0(4);
                c = D_00220DD4;
                func_L00_0071D890(c, D_002213B8, func_0045E850(0x1A5F), 4, 0.6f, 0, 1, 0);
                func_L00_007697C0(9);
            }
            return 1;
        }
        if (v == 2) {
            func_L00_007697C0(0xF);
            D_00220DD4->x118 = 0x17;
            return 1;
        }
        if (v == 3) {
            func_L00_007697C0(0x15);
            D_00220DD4->xE0->x2E0 = 0;
            D_00220DD4->x118 = 0x1F;
            return 1;
        }
    }
    if (func_L00_0071F3B8(self) != 0) {
        return 1;
    }
    v = self->x230;
    if (v != -1) {
        it = self->items[v];
        func_L00_0071F8B0(self, it->vt->get(it));
    } else {
        func_L00_0071F8B0(self, 0xFFFFFFFF);
    }
    return 0;
}
