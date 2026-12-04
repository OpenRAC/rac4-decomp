#include "common.h"
#include "pal/dialog_71d890.h"

typedef struct Ctx {
    u8 _p0[0x118];
    s32 x118;
} Ctx;

typedef struct Item Item;

typedef struct VTable {
    u8 _p0[0x44];
    s32 (*f44)(Item *);
    u8 _p48[0xA8 - 0x48];
    s32 (*fA8)(Item *);
} VTable;

struct Item {
    u8 _p0[0x58];
    VTable *vt;
};

typedef struct Self {
    u8 _p0[0xB0];
    Item *items[0x60];
    s32 x230;
    u8 _p234[0x26C - 0x234];
    u8 x26C;
    u8 _p26D[7];
    s32 x274;
    u8 _p278[0x840 - 0x278];
    s32 x840;
    u8 _p844[0xE08 - 0x844];
    s32 xE08;
} Self;

typedef struct Prof {
    u8 _p0[0x10];
    s32 x10;
} Prof;

extern u8 *D_L00_0021E070;
extern Prof D_001721E0;
extern Ctx *D_00220DD4;

extern s32 func_0045E850(s32);
extern void func_L00_0073E628(Self *);
extern void func_L00_0073E760(Self *);
extern void func_L00_0073E540(Self *);
extern void func_L00_0073E200(Self *);
extern void func_L00_0073E330(Self *);
extern void func_L00_0073E298(Self *);
extern void func_L00_0073E3D0(Self *);
extern s32 func_L00_0071F3B8(Self *, s32);
extern void func_L00_0071F8B0(Self *, u32);

s32 func_L00_0073DEC8(Self *s, s32 msg)
{
    u8 *g;
    Ctx *c;
    s32 idx;
    s32 i;
    s32 r;
    s32 done;
    s32 a;
    s32 v;

    g = D_L00_0021E070;
    if (g != NULL) {
        idx = -1;
        for (i = 0; i < 10; i++) {
            if ((g + i)[0x104] == D_001721E0.x10) {
                idx = i;
                break;
            }
        }
        if (g != NULL && idx >= 0 && (g + idx)[0x10E] == 5) {
            D_00220DD4->x118 = 0x2A;
            return 1;
        }
    }
    func_L00_0073E628(s);
    func_L00_0073E760(s);
    func_L00_0073E540(s);
    if (msg == 7) {
        done = 0;
        r = s->items[1]->vt->fA8(s->items[1]);
        if (s->x26C != 0) {
            if (r == 0) {
                if (s->x840 > 0) {
                    func_L00_0073E330(s);
                    done = 1;
                } else {
                    c = D_00220DD4;
                    a = func_0045E850(0x3645);
                    func_L00_0071D890(0.6f, c, a, func_0045E850(0x101B), 4, func_L00_0071DD50, 0, 0);
                }
            }
        } else {
            switch (r) {
            case 0:
                if (s->x274 > 0) {
                    func_L00_0073E200(s);
                    done = 1;
                } else {
                    c = D_00220DD4;
                    a = func_0045E850(0x3645);
                    func_L00_0071D890(0.6f, c, a, func_0045E850(0x101A), 4, func_L00_0071DD50, 0, 0);
                }
                break;
            case 1:
                if (s->x840 > 0) {
                    func_L00_0073E330(s);
                    done = 1;
                } else {
                    c = D_00220DD4;
                    a = func_0045E850(0x3645);
                    func_L00_0071D890(0.6f, c, a, func_0045E850(0x101B), 4, func_L00_0071DD50, 0, 0);
                }
                break;
            case 2:
                if (s->xE08 > 0) {
                    func_L00_0073E298(s);
                    done = 1;
                } else {
                    c = D_00220DD4;
                    a = func_0045E850(0x3645);
                    func_L00_0071D890(0.6f, c, a, func_0045E850(0x3434), 4, func_L00_0071DD50, 0, 0);
                }
                break;
            case 3:
                func_L00_0073E3D0(s);
                done = 1;
                break;
            }
        }
        if (done == 1) {
            D_00220DD4->x118 = 0x2A;
            return 1;
        }
    }
    if (func_L00_0071F3B8(s, msg) != 0) {
        return 1;
    }
    v = s->x230;
    if (v != -1) {
        func_L00_0071F8B0(s, s->items[v]->vt->f44(s->items[v]));
    } else {
        func_L00_0071F8B0(s, 0xFFFFFFFF);
    }
    return 0;
}
