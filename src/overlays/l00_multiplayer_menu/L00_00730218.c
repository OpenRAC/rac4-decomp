/* cflags: -fno-cse-follow-jumps */
#include "common.h"

typedef struct VTable {
    u8 _p0[0x20];
    void (*show)(void *, s32, s32);
    u8 _p24[0x44 - 0x24];
    s32 (*get)(void *);
} VTable;

typedef struct Item {
    u8 _p0[0x4C];
    s32 x4C;
    u8 _p50[0x58 - 0x50];
    VTable *vt;
} Item;

typedef struct Self {
    u8 _p0[0xB0];
    Item *items[0x10];
    Item *xF0;
    u8 _pF4[4];
    Item *xF8;
    u8 _pFC[0x230 - 0xFC];
    s32 x230;
    u8 _p234[0xCBC - 0x234];
    s32 xCBC;
    s32 xCC0;
    s32 xCC4;
    u8 _pCC8[0x112C - 0xCC8];
    u8 x112C;
} Self;

typedef struct Ctx {
    u8 _p0[0x94];
    s32 x94;
    u8 _p98[0x118 - 0x98];
    s32 x118;
} Ctx;

typedef struct Session {
    u8 _p0[0x44];
    void *x44;
} Session;

extern Ctx *D_00220D14;
extern Session *D_002233A4;
extern u8 D_00220FB8[];

extern void func_L00_007647B0(s32 id);
extern s32 func_0045E038(s32);
extern s32 func_L00_00719A28(Ctx *a0, s32 a1, void *a2, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);
extern s32 func_L00_0071B550(Self *, s32);
extern void func_L00_0071BA48(Self *, u32);
extern void func_L00_00730558(Self *);
extern void func_L00_00730B60(Self *);
extern void func_L00_00730C20(Self *);
extern void func_L00_0072EF68(s32);
extern void func_L00_00770BE8(void *);
extern s32 func_L00_00730510(Self *, s32);

s32 func_L00_00730218(Self *self, s32 msg) {
    Ctx *ctx = D_00220D14;
    s32 v;
    void *sess;
    Item *it;
    Ctx *c;
    Ctx *c2;
    s32 n;
    s32 d;

    self->xF0->vt->show(self->xF0, 4, 0);
    v = self->xCC4 + 1;
    self->xCC4 = v;
    if (v > 0xB4) {
        self->xF8->vt->show(self->xF8, 4, 0);
    } else {
        if (self->x230 == 0x12) {
            self->x230 = 0x10;
        }
        self->xF8->vt->show(self->xF8, 3, 0);
    }
    v = self->x230;
    if (v != -1) {
        it = self->items[v];
        func_L00_0071BA48(self, it->vt->get(it));
    } else {
        func_L00_0071BA48(self, 0xFFFFFFFF);
    }
    if (self->xCC4 == 0x1E) {
        func_L00_00730558(self);
    }
    if (func_L00_0071B550(self, msg) != 0) {
        return 1;
    }
    if (msg == 5) {
        func_L00_007647B0(5);
        c = D_00220D14;
        if (func_L00_00719A28(c, func_0045E038(0xF64), (void *)func_0045E038(0x1031), 3, 0.6f, 0, 0, 0) != 1) {
            return 1;
        }
        func_L00_00730B60(self);
        func_L00_00730C20(self);
    }
    if (msg == 7) {
        v = self->x230;
        if (v == 0x10) {
            func_L00_0072EF68(ctx->x94);
            D_00220D14->x118 = 0xC;
        } else if (v == 0x12) {
            sess = D_002233A4;
            if (sess != NULL) {
                sess = ((Session *)sess)->x44;
            } else {
                sess = NULL;
            }
            if (sess == NULL) {
                return 0;
            }
            func_L00_00770BE8(sess);
            self->xCC4 = 0;
        } else if ((u32)v < 0x10) {
            if (func_L00_00730510(self, self->items[v]->x4C) != 0) {
                D_00220D14->x118 = 0x21;
                self->x112C = 1;
            } else {
                c2 = D_00220D14;
                func_L00_00719A28(c2, func_0045E038(0x1FCF), D_00220FB8, 4, 0.6f, 0, 0, 0);
            }
            return 1;
        }
    } else if ((u32)(msg - 14) < 2) {
        if (self->xCBC <= 0x10) {
            return 0;
        }
        d = 0x10;
        if (msg == 14) {
            d = -0x10;
        }
        n = self->xCC0 + d;
        if (n >= 0 && n < self->xCBC) {
            self->xCC0 = n;
        }
        func_L00_00730558(self);
    }
    return 0;
}
