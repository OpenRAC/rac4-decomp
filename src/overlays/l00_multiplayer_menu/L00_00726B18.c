#include "common.h"
#include "pal/global_002234A4.h"
extern void *D_002233A4;

typedef struct Obj Obj;
typedef struct VT {
    u8 pad0[0x20];
    void (*f20)(Obj *, s32, s32);
    void (*f24)(Obj *, s32, s32);
    u8 pad28[0x48 - 0x28];
    void (*f48)(Obj *, f32, f32);
    u8 pad4C[0x80 - 0x4C];
    void (*f80)(Obj *, s32, char **);
    u8 pad84[0x94 - 0x84];
    s32 (*f94)(Obj *);
    u8 pad98[0xA4 - 0x98];
    void (*fA4)(Obj *, s32);
    s32 (*fA8)(Obj *);
    u8 padAC[0x120 - 0xAC];
    f32 (*f120)(Obj *);
} VT;
struct Obj {
    u8 pad0[0x58];
    VT *vt;
};

typedef struct Item {
    u8 pad0[0x1C];
    s32 x1C;
    u8 pad1C_[0];
    char name[1];
} Item;

typedef struct Grp {
    u8 pad0[4];
    s32 x4;
    Item **x8;
} Grp;

typedef struct Net {
    u8 pad0[0x440];
    u8 x440;
    u8 pad441[3];
    s32 x444;
    u8 x448;
    u8 pad449[7];
    s32 x450;
    u8 pad454[4];
    Grp grp[1];
} Net;

typedef struct Ctx {
    u8 pad0[0x3C];
    Net *x3C;
} Ctx;

typedef struct Self {
    u8 pad0[0xC0];
    Obj *xC0;
    Obj *xC4;
    u8 padC8[0x240 - 0xC8];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    u8 x260;
    u8 pad261[3];
    s32 x264;
    s32 x268;
    s32 x26C[64];
} Self;

typedef struct Line {
    u8 b[0x50];
} Line;

extern Line D_003C4DB0[];
extern u8 D_00171D38[];

extern s32 func_0011AB04(char *);
extern void func_L00_005C17B0(s32, s32, s32);
extern f32 func_L00_0069C148(s32);
extern void func_L00_00764F88(char *, Line *, s32, f32, f32, f32);
extern void func_L00_0076A658(Net *);
extern void func_L00_0071B8E8(Self *, s32, s32);

void func_L00_00726B18(Self *s)
{
    char *buf[64];
    Net *c;
    Grp *g;
    Item *e;
    s32 sel;
    s32 idx;
    s32 i;
    s32 j;
    s32 n;
    s32 v;
    s32 t;
    f32 f;
    u8 *p;

    c = ((Ctx *)D_002233A4)->x3C;
    g = NULL;
    if (c->x440 != 0 && c->x444 >= 0) {
        g = &c->grp[c->x444];
    }
    if (s->x260 != 0 && c->x448 == 0) {
        s->x264 = c->x450;
        func_L00_0076A658(c);
        s->x260 = 0;
    }
    if (g != NULL && c->x450 != s->x264) {
        s->x264 = c->x450;
        n = 0x40;
        v = g->x4;
        t = v < 0x41;
        if (t != 0) {
            n = v;
        }
        s->x268 = n;
        sel = -1;
        idx = s->xC0->vt->fA8(s->xC0);
        if (idx != -1) {
            sel = s->x26C[idx];
        }
        for (j = 0; j < s->x268; j++) {
            e = g->x8[j];
            buf[j] = e->name;
            s->x26C[j] = e->x1C;
            if (sel == e->x1C) {
                idx = j;
            }
        }
        for (i = 0; i < s->x268; i++) {
            func_L00_005C17B0((s32)&D_003C4DB0[i], (s32)buf[i], func_0011AB04(buf[i]));
            f = s->xC0->vt->f120(s->xC0);
            func_L00_00764F88(buf[i], &D_003C4DB0[i], 0, f, func_L00_0069C148(s->x240 | 0x26), 1.0f);
        }
        s->xC0->vt->f80(s->xC0, s->x268, buf);
        s->xC0->vt->fA4(s->xC0, idx);
        p = D_00171D38;
        if (p[0xBD] == 4) {
            s->xC0->vt->f48(s->xC0, 1.0f, 1.0f);
        }
    }
    if (s->x268 <= 0) {
        s->xC0->vt->f20(s->xC0, 3, 0);
        if (s->xC4->vt->f94(s->xC4) > 0) {
            s->xC4->vt->f24(s->xC4, 4, 0);
            func_L00_0071B8E8(s, 5, 0);
        }
    } else {
        s->xC0->vt->f20(s->xC0, 4, 0);
    }
}
