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

typedef struct Lst {
    u8 x0;
    u8 pad1[3];
    s32 x4;
    u8 pad8[8];
    s32 x10;
    u8 pad14[0x30 - 0x14];
    Grp grp[1];
} Lst;

typedef struct Ctx {
    u8 pad0[0x4C];
    Lst *x4C;
} Ctx;

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x24];
    void (*x24)(VObj *, s32, s32);
    u8 pad28[0x80 - 0x28];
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
    u8 pad0[0xC0];
    VObj *xC0;
    u8 padC4[0x240 - 0xC4];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    s32 x260;
    s32 x264;
    s32 x268[1];
} Self;

extern char D_004E9818[][0x40];
extern char D_004EA818[][0x40];

extern s32 func_0011AB04(char *);
extern void func_L00_005C17B0(s32, s32, s32);
extern f32 func_L00_0069C148(s32);
extern void func_L00_00764F88(char *, const char *, s32, f32, f32, f32);

/* Refills the vtable list of xC0 from the current group of D_002233A4->x4C when its x10 differs from x260. */
void func_L00_0073F330(Self *s)
{
    char *names[64];
    Lst *l;
    Grp *g;
    Item *it;
    char *name;
    s32 i;
    s32 j;
    s32 idx;
    s32 cur;
    s32 sel;
    f32 f;

    l = ((Ctx *)D_002233A4)->x4C;
    g = NULL;
    if (l->x0 != 0 && l->x4 >= 0) {
        g = &l->grp[l->x4];
    }
    if (g == NULL) return;
    if (l->x10 == s->x260) return;
    s->x260 = l->x10;
    for (j = 0; j < 64; j++) {
        names[j] = D_004E9818[j];
    }
    s->x264 = g->x4;
    if (s->x264 > 0x40) {
        s->x264 = 0x40;
    }
    cur = -1;
    sel = 0;
    idx = s->xC0->x58->xA8(s->xC0);
    if (idx != -1) {
        cur = s->x268[idx];
    }
    for (i = 0; i < s->x264; i++) {
        it = g->x8[i];
        name = it->x20;
        func_L00_005C17B0((s32)D_004EA818[i], (s32)name, func_0011AB04(name));
        f = s->xC0->x58->x120(s->xC0);
        func_L00_00764F88(D_004E9818[i], D_004EA818[i], 0, f, func_L00_0069C148(s->x240 | 0x2F), 0.95f);
        s->x268[i] = it->x1C;
        if (cur == it->x1C) {
            sel = i;
        }
    }
    s->xC0->x58->x80(s->xC0, s->x264, names);
    s->xC0->x58->xA4(s->xC0, sel);
    if (s->x264 > 0) {
        s->xC0->x58->x24(s->xC0, 4, 0);
    } else {
        s->xC0->x58->x24(s->xC0, 3, 0);
    }
}
