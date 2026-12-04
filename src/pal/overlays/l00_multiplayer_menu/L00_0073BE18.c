#include "common.h"
#include "pal/dialog_71d890.h"

typedef struct Item Item;

typedef struct VTable {
    u8 _p0[0x20];
    void (*f20)(Item *, s32, s32);
    u8 _p24[4];
    void (*f28)(Item *, s32);
    u8 _p2C[0x44 - 0x2C];
    s32 (*f44)(Item *);
    u8 _p48[0x54 - 0x48];
    void (*f54)(Item *, s32);
    u8 _p58[0xA8 - 0x58];
    s32 (*fA8)(Item *);
} VTable;

struct Item {
    u8 _p0[0x58];
    VTable *vt;
};

typedef struct Lobby {
    u8 _p0[0x30];
    s32 x30;
} Lobby;

typedef struct Self {
    u8 _p0[0xB0];
    Item *items[0x60];
    s32 x230;
    u8 _p234[0x240 - 0x234];
    s32 x240;
    u8 _p244[0x260 - 0x244];
    s32 x260;
    s32 x264;
    u8 _p268[4];
    Lobby *x26C;
    u8 _p270[0x284 - 0x270];
    s32 x284[16];
} Self;

typedef struct Pop {
    u8 _p0[0xA8];
    u8 xA8;
} Pop;

typedef struct Ctx {
    u8 _p0[0xD8];
    s32 xD8;
    u8 _pDC[0x108 - 0xDC];
    Pop *x108;
    u8 _p10C[0x118 - 0x10C];
    s32 x118;
} Ctx;

extern Ctx *D_00220DD4;
extern s32 D_001724B0[];

extern s32 func_0045E850(s32);
extern void func_L00_00769968(s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L00_0073C188(Self *, s32);
extern void func_L00_00710188(void *);
extern void func_L00_007106E0(void *, Lobby *);
extern s32 func_L00_00710230(s32);
extern s32 func_L00_00710358(void *, s32);
extern void func_L00_00710200(void *, s32);
extern s32 func_L00_0071F3B8(Self *, s32);
extern void func_L00_0071F8B0(Self *, u32);
extern void func_004E17B8(void);
extern void func_L00_007697C0(s32);
extern s32 func_L00_0070FA00(s32, s32, s32, s32);
extern void func_L00_00755688(s32, s32, s32);
extern void func_L00_0073D900(Self *);

s32 func_L00_0073BE18(Self *s, s32 msg) {
    u8 buf[0x470];
    Pop *pop;
    Pop *act;
    s32 t;
    s32 sel;
    s32 r;
    s32 o;
    s32 a;
    Ctx *c;

    pop = D_00220DD4->x108;
    act = 0;
    if (pop != 0 && pop->xA8 == 1) {
        act = pop;
    }
    if (act != 0) {
        return 0;
    }
    t = s->x240;
    func_L00_00769968(0, 9, 8, t | 0x1A, t | 0x1B, t | 0x19, t | 0x18, t | 0x16);
    sel = 0;
    if (msg == 6 || (s->x230 == 0x1E && msg == 7)) {
        sel = 1;
    }
    func_L00_0073C188(s, sel);
    if (s->x26C == 0 || s->x26C->x30 == 0) {
        if (D_001724B0[0] < 10) {
            c = D_00220DD4;
            a = func_0045E850(0x2440);
            func_L00_0071D890(0.6f, c, a, func_0045E850(0x131F), 4, 0, 0, 0);
        }
        D_00220DD4->x118 = 0x2A;
        return 1;
    }
    func_L00_00710188(buf);
    func_L00_007106E0(buf, s->x26C);
    if (func_L00_00710358(buf, func_L00_00710230(0x44)) == 1) {
        s->items[30]->vt->f20(s->items[30], 3, 0);
    } else {
        s->items[30]->vt->f20(s->items[30], 4, 0);
    }
    if (func_L00_0071F3B8(s, msg) != 1) {
        if (msg != 7) {
            goto rest;
        }
        func_004E17B8();
        if (s->x230 == 0x1E && s->x26C != 0) {
            func_L00_007697C0(0x88);
            s->items[30]->vt->f28(s->items[30], func_0045E850(0x1184));
            s->items[30]->vt->f54(s->items[30], 0);
            if (func_L00_0070FA00(s->x264, s->x260, 0, 0) == 0) {
                s->items[30]->vt->f28(s->items[30], func_0045E850(0xF8C));
                s->items[30]->vt->f54(s->items[30], 0);
            }
        } else {
            if (s->x230 != 2) {
                goto rest;
            }
            r = s->items[2]->vt->fA8(s->items[2]);
            if ((u32)r < 16) {
                o = D_00220DD4->xD8;
                if (o != 0) {
                    func_L00_007697C0(0x4C);
                    func_L00_00755688(o, s->x284[r], 0);
                    D_00220DD4->x118 = 0x1D;
                }
            }
        }
    }
    func_L00_00710200(buf, 2);
    return 1;
rest:
    if (s->x230 != -1) {
        func_L00_0071F8B0(s, s->items[s->x230]->vt->f44(s->items[s->x230]));
    } else {
        func_L00_0071F8B0(s, 0xFFFFFFFF);
    }
    func_L00_0073D900(s);
    func_L00_00710200(buf, 2);
    return 0;
}
