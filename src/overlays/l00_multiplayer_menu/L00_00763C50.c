#include "common.h"

typedef struct Item Item;
typedef struct VTable {
    u8 _p0[0x20];
    s32 (*x20)(Item *, s32, s32);
    u8 _p24[0x44 - 0x24];
    s32 (*get)(Item *);
    u8 _p48[0xA8 - 0x48];
    s32 (*xA8)(Item *);
} VTable;

struct Item {
    u8 _p0[0x58];
    VTable *vt;
};

typedef struct Self {
    u8 _p0[0xB0];
    Item *items[2];
    u8 _pB8[0x230 - 0xB8];
    s32 x230;
    u8 _p234[0x260 - 0x234];
    s32 *x260;
    s32 *x264;
    s32 x268;
    u8 _p26C[0x270 - 0x26C];
    u8 x270;
    u8 x271;
} Self;

typedef struct Ctx {
    u8 _p0[0x118];
    s32 x118;
} Ctx;

typedef struct Net {
    u8 _p0[0x104];
    u8 x104[10];
    u8 x10E[10];
    u8 _p118[0x174 - 0x118];
    s32 x174[10];
} Net;

typedef struct Game {
    u8 _p0[0x10];
    s32 x10;
    u8 _p14[0x250 - 0x14];
    u8 x250;
} Game;

extern s32 D_0021DDCC;
extern Ctx *D_00220D14;
extern Net *D_0021DFE8;
extern Game D_00172160;
extern s32 D_002213C8;
extern s32 D_002213CC;

extern s32 func_L00_00718768(Ctx *, s32);
extern void func_L00_00763FD0(Self *);
extern s32 func_L00_00764108(Self *, s32, s32 *);
extern void func_L00_007647B0(s32);
extern s32 func_L00_0071B7D0(Self *, s32);
extern s32 func_L00_0071B850(Self *, s32);
extern s32 func_L00_0071B8E8(Self *, s32, s32);
extern s32 func_L00_0071B550(Self *, s32);
extern void func_L00_00717DF0(s32, s32);
extern void func_L00_007180A0(s32, s32);
extern void func_L00_0071BA48(Self *, u32);

s32 func_L00_00763C50(Self *self, s32 msg) {
    s32 buf[1];
    s32 i, idx, count;
    s32 ok;
    s32 v;
    s32 r;
    s32 old0, old1;
    s32 sel;
    Item *it;

    if (self->x268 != 0 && self->x268 != D_0021DDCC) {
        msg = func_L00_00718768(D_00220D14, self->x268);
    }
    func_L00_00763FD0(self);
    idx = -1;
    count = 0;
    for (i = 0; i < 10; i++) {
        if (D_0021DFE8->x104[i] == D_00172160.x10) {
            idx = i;
            count++;
            if (self->x268 == 0 || count >= 2) {
                break;
            }
        }
    }
    if (D_0021DFE8 != NULL && idx >= 0 && D_0021DFE8->x10E[idx] == 5) {
        sel = 8;
        goto leave;
    }
    ok = 0;
    if (D_0021DFE8 != NULL && idx >= 0) {
        v = D_0021DFE8->x174[idx];
        ok = D_0021DFE8->x10E[idx] < 6;
        func_L00_00764108(self, idx, buf);
        if (buf[0] == 0) {
            ok = ok || (D_00172160.x250 != 0 && v != -1);
        }
    }
    self->items[0]->vt->x20(self->items[0], (self->x270 != 0 && ok) ? 4 : 3, 0);
    self->items[1]->vt->x20(self->items[1], (self->x271 != 0 && ok) ? 4 : 3, 0);
    if (msg == 5) {
        sel = 8;
        goto leave;
    }
    if (self->x268 != 0) {
        if (msg == 2) {
            r = func_L00_0071B7D0(self, -1);
            goto pick;
        }
        if (msg == 1) {
            r = func_L00_0071B850(self, -1);
        pick:
            func_L00_0071B8E8(self, r, 0);
            return 1;
        }
    }
    if (msg == 6) {
        if (self->x260 != NULL) {
            *self->x260 = self->items[0]->vt->xA8(self->items[0]);
        }
        if (self->x264 != NULL) {
            *self->x264 = self->items[1]->vt->xA8(self->items[1]);
        }
        sel = 9;
    leave:
        func_L00_007647B0(sel);
        D_00220D14->x118 = 0x2A;
        return 1;
    }
    if (func_L00_0071B550(self, msg) != 0) {
        return 1;
    }
    old0 = D_002213C8;
    old1 = D_002213CC;
    D_002213C8 = self->items[1]->vt->xA8(self->items[1]);
    it = *(Item **)((u8 *)self + 0xB0);
    D_002213CC = it->vt->xA8(it);
    if (old0 != D_002213C8) {
        func_L00_00717DF0(D_002213C8, 0);
    }
    if (old1 != D_002213CC) {
        func_L00_007180A0(D_002213CC, 0);
    }
    if (self->x230 != -1) {
        it = self->items[self->x230];
        func_L00_0071BA48(self, it->vt->get(it));
    } else {
        func_L00_0071BA48(self, 0xFFFFFFFF);
    }
    return self->x268 != 0;
}
