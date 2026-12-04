#include "common.h"
#include "pal/global_002234A4.h"

typedef struct Item {
    u8 pad0[0x1C];
    s32 x1C;
} Item;

typedef struct Grp {
    u8 pad0[4];
    s32 x4;
    Item **x8;
} Grp;

typedef struct Net {
    u8 pad0[0x3D0];
    u8 x3D0;
    u8 pad3D1[3];
    s32 x3D4;
    u8 pad3D8[0x3E8 - 0x3D8];
    Grp grp[1];
} Net;

typedef struct Lst {
    u8 x0;
    u8 pad1[3];
    s32 x4;
    u8 pad8[0x30 - 8];
    Grp grp[1];
} Lst;

typedef struct Ctx {
    u8 pad0[0x3C];
    Net *x3C;
    u8 pad40[0x4C - 0x40];
    Lst *x4C;
    u8 pad50[0x5C - 0x50];
    s32 x5C;
    u8 *v;
} Ctx;

typedef struct Info {
    u8 b[0x24];
    s32 x24;
    u8 pad28[0x34 - 0x28];
} Info;

typedef struct Self {
    u8 pad0[0x260];
    u8 x260;
    u8 pad261[7];
    s32 x268;
    s32 x26C[64];
} Self;

extern s32 D_00172214[];
extern s32 D_00220DD4;

extern u8 *func_L00_0077BAC0(s32, s32);
extern u8 *func_L00_00771200(Net *, s32, s32);
extern s32 func_0045E850(s32);
extern s32 func_L00_0071D890(s32 a0, s32 a1, s32 text, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);
extern void func_L00_0076DF20(Net *, s32, void *);

static inline u8 hasNet(Net *net, s32 id)
{
    Item **arr;
    Item *e;
    Grp *g;
    s32 r;
    s32 n;
    s32 i;

    r = 0;
    g = NULL;
    if (net->x3D0 != 0 && net->x3D4 >= 0) {
        g = &net->grp[net->x3D4];
    }
    if (g == NULL) {
        return r;
    }
    for (i = 0; i < g->x4; i++) {
        if (g->x8[i]->x1C == id) {
            r = 1;
            break;
        }
    }
    return r;
}

static inline u8 hasLst(Lst *l, s32 id)
{
    Item **arr;
    Item *e;
    Grp *g;
    s32 r;
    s32 n;
    s32 i;

    r = 0;
    g = NULL;
    if (l->x0 != 0 && l->x4 >= 0) {
        g = &l->grp[l->x4];
    }
    if (g == NULL) {
        return r;
    }
    for (i = 0; i < g->x4; i++) {
        if (g->x8[i]->x1C == id) {
            r = 1;
            break;
        }
    }
    return r;
}

s32 func_L00_0072B3F8(Self *s, s32 id)
{
    Info info;
    Ctx *c;
    Net *net;
    Lst *l;
    Grp *g;
    u8 *r;
    s32 ctx;
    s32 a;
    s32 b;
    s32 i;
    s32 any;
    s32 x5C;
    u8 *v;

    ctx = D_00220DD4;
    if (id == D_00172214[0]) {
        return 0;
    }
    c = D_002234A4;
    net = c->x3C;
    x5C = c->x5C;
    if (hasNet(net, id)) {
        return 0;
    }
    r = func_L00_0077BAC0(x5C, id);
    if (r != NULL) {
        info = *(Info *)(r + 0x48);
        v = 0;
        if (info.x24 != -1) {
            v = func_L00_00771200(c->x3C, id, info.x24);
        }
        if (v != 0) {
            a = func_0045E850(0xFA5);
            b = 0x1874;
            goto show;
        }
    }
    if (hasLst(c->x4C, id)) {
        a = func_0045E850(0xFA5);
        b = 0x1875;
show:
        func_L00_0071D890(ctx, a, func_0045E850(b), 4, 0.6f, 0, 0, 0);
        return 0;
    }
    any = 0;
    for (i = 0; i < s->x268; i++) {
        any |= s->x26C[i] == id;
    }
    if (any != 0) {
        return 1;
    }
    func_L00_0076DF20(net, id, (u8 *)net + 4);
    s->x260 = 1;
    return 1;
}
