/* cflags: -fmove-all-movables */
#include "common.h"
#include "pal/global_002234A4.h"
extern void *D_002233A4;

typedef struct Item {
    u8 pad0[0x1C];
    s32 x1C;
    char x20[1];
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
    u8 pad8[8];
    s32 x10;
    u8 pad14[0x28 - 0x14];
    Grp grp[1];
} Lst;

typedef struct Ctx {
    u8 pad0[0x38];
    Lst *x38;
    Net *x3C;
} Ctx;

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x80 - 0x24];
    void (*x80)(VObj *, s32, char **);
    u8 pad84[0xA4 - 0x84];
    void (*xA4)(VObj *, s32);
    s32 (*xA8)(VObj *);
    u8 padAC[0x120 - 0xAC];
    f32 (*x120)(VObj *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct Self {
    u8 pad0[0xC4];
    VObj *xC4;
    u8 padC8[0x240 - 0xC8];
    s32 x240;
    u8 pad244[0x36C - 0x244];
    s32 x36C;
    s32 x370;
    s32 x374[1];
} Self;

typedef struct {
    s32 x0;
    u8 pad4[4];
    char x8[0x10];
} Ent;

typedef struct {
    u8 pad[0x50];
} Text;

extern Ent D_001E0C70[];
extern Text D_003C61B0[];

extern s32 func_0045E038(s32);
extern s32 func_0011AB04(char *);
extern void func_L00_005C17B0(s32, s32, s32);
extern f32 func_L00_0069C148(s32);
extern void func_L00_00764F88(char *, Text *, s32, f32, f32, f32);

static inline u8 hasNet(Net *net, s32 id)
{
    Grp *g;
    s32 r;
    s32 i;

    r = 0;
    g = NULL;
    if (net->x3D0 != 0 && net->x3D4 >= 0) {
        g = &net->grp[net->x3D4];
    }
    if (g != NULL) {
        for (i = 0; i < g->x4; i++) {
            if (g->x8[i]->x1C == id) {
                r = 1;
                break;
            }
        }
    }
    return r;
}

static inline u8 hasLst(Lst *l, s32 id)
{
    Grp *g;
    s32 r;
    s32 i;

    r = 0;
    g = NULL;
    if (l->x0 != 0 && l->x4 >= 0) {
        g = &l->grp[l->x4];
    }
    if (g != NULL) {
        for (i = 0; i < g->x4; i++) {
            if (g->x8[i]->x1C == id) {
                r = 1;
                break;
            }
        }
    }
    return r;
}

void func_L00_00726DD8(Self *s)
{
    char *names[76];
    Ctx *c;
    Lst *l;
    Net *net;
    Grp *g;
    Item *it;
    s32 n;
    s32 m;
    s32 v;
    s32 i;
    s32 k;
    s32 j;
    s32 sel;
    s32 cur;
    s32 idx;
    f32 f;

    g = NULL;
    l = ((Ctx *)D_002233A4)->x38;
    if (l->x0 != 0 && l->x4 >= 0) {
        g = &l->grp[l->x4];
    }
    net = ((Ctx *)D_002233A4)->x3C;
    if (g == NULL) return;
    if (l->x10 == s->x36C) return;
    s->x36C = l->x10;
    sel = 0;
    cur = -1;
    m = 0x40;
    {
        s32 w = g->x4;
        s32 t = w < 0x41;
        if (t != 0) m = w;
    }
    s->x370 = m;
    idx = s->xC4->x58->xA8(s->xC4);
    if (idx != -1) {
        cur = s->x374[idx];
    }
    names[0] = (char *)func_0045E038(0xFD1);
    n = 1;
    for (i = 0; i < s->x370; i++) {
        it = g->x8[i];
        if (!hasNet(net, it->x1C)) {
            names[n] = it->x20;
            s->x374[n] = it->x1C;
            if (cur == s->x374[n]) sel = n;
            n++;
        }
    }
    for (k = 0; k < 11; k++) {
        if (D_001E0C70[k].x0 < 0) continue;
        if (hasNet(net, D_001E0C70[k].x0)) continue;
        if (hasLst(l, D_001E0C70[k].x0)) continue;
        names[n] = D_001E0C70[k].x8;
        v = D_001E0C70[k].x0;
        s->x374[n] = v;
        if (cur == v) sel = n;
        n++;
    }
    for (j = 0; j < n; j++) {
        func_L00_005C17B0((s32)&D_003C61B0[j], (s32)names[j], func_0011AB04(names[j]));
        f = s->xC4->x58->x120(s->xC4);
        func_L00_00764F88(names[j], &D_003C61B0[j], 0, f, func_L00_0069C148(s->x240 | 0x15), 1.0f);
    }
    s->xC4->x58->x80(s->xC4, n, names);
    s->xC4->x58->xA4(s->xC4, sel);
    if (n <= 0) {
        s->xC4->x58->x20(s->xC4, 3, 0);
    } else {
        s->xC4->x58->x20(s->xC4, 4, 0);
    }
}
