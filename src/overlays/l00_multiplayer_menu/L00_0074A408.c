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

extern Ctx *D_00220D14;
extern u8 D_001723C4[];
extern u8 D_002212F0[];

extern void func_L00_007647B0(s32 id);
extern void func_0045C6E8(void);
extern s32 func_0045E038(s32);
extern s32 func_L00_00719A28(Ctx *a0, void *a1, s32 text, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);
extern s32 func_L00_0071B550(Self *);
extern void func_L00_0071BA48(Self *, u32);

s32 func_L00_0074A408(Self *self, s32 msg)
{
    s32 v;
    Item *it;
    Ctx *c;

    if (msg == 5) {
        func_L00_007647B0(0xE);
        func_0045C6E8();
        return 1;
    }
    if (msg == 7) {
        v = self->x230;
        if (v == 1) {
            if (D_001723C4[0] != 0) {
                func_L00_007647B0(0x14);
                D_00220D14->x118 = 0xE;
            } else {
                func_L00_007647B0(4);
                c = D_00220D14;
                func_L00_00719A28(c, D_002212F0, func_0045E038(0x1A5F), 4, 0.6f, 0, 1, 0);
                func_L00_007647B0(9);
            }
            return 1;
        }
        if (v == 2) {
            func_L00_007647B0(0xF);
            D_00220D14->x118 = 0x17;
            return 1;
        }
        if (v == 3) {
            func_L00_007647B0(0x15);
            D_00220D14->xE0->x2E0 = 0;
            D_00220D14->x118 = 0x1F;
            return 1;
        }
    }
    if (func_L00_0071B550(self) != 0) {
        return 1;
    }
    v = self->x230;
    if (v != -1) {
        it = self->items[v];
        func_L00_0071BA48(self, it->vt->get(it));
    } else {
        func_L00_0071BA48(self, 0xFFFFFFFF);
    }
    return 0;
}
