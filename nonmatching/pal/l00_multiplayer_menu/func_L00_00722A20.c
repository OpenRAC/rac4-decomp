/* Not matched: PAL SCES_532.85.
 * Exact, but only with a five-argument prototype for PAL 0x769E98 (an f32 first).
 * Retail passes five arguments to PAL 0x769E98, but its src definition func_L00_00764E88
 * (src/overlays/l00_multiplayer_menu/L00_00764E88.c) takes four s32, so it stays out of src/.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00722A20 nonmatching/pal/l00_multiplayer_menu/func_L00_00722A20.c --diff
 */
#include "common.h"

typedef struct Item Item;
typedef struct VTable {
    u8 _p0[0x20];
    void (*x20)(Item *, s32, s32);
    u8 _p24[0xA8 - 0x24];
    s32 (*xA8)(Item *);
    u8 _pAC[0xE4 - 0xAC];
    void (*xE4)(Item *);
    void (*xE8)(Item *, const char *);
    u8 _pEC[0x110 - 0xEC];
    void (*x110)(Item *, s32);
} VTable;

struct Item {
    u8 _p0[0x58];
    VTable *vt;
};

typedef struct Self {
    u8 _p0[0xB8];
    Item *xB8;
    u8 _pBC[0xC0 - 0xBC];
    Item *xC0;
    u8 _pC4[0xD4 - 0xC4];
    Item *w[11];
    u8 _p100[0x240 - 0x100];
    s32 x240;
    u8 _p244[0x264 - 0x244];
    s32 x264;
    s32 x268[64];
    u8 _p368[0x2770 - 0x368];
    s32 x2770;
    s32 x2774;
} Self;

typedef struct Who {
    s32 x0;
} Who;

typedef struct Net {
    u8 _p0[0x34];
    Who *x34;
    u8 _p38[0x3C - 0x38];
    void *x3C;
    u8 _p40[0x50 - 0x40];
    void *x50;
    u8 _p54[0x5C - 0x54];
    void *x5C;
} Net;

typedef struct Rec {
    s32 x[13];
} Rec;

typedef struct Rank {
    u8 _p0[0x40];
    s32 x40;
    u8 _p44[0x48 - 0x44];
    Rec x48;
} Rank;

typedef struct Stat {
    u8 _p0[0x1C];
    s32 x1C;
} Stat;

extern Net *D_002234A4;
extern char D_00220E98[];
extern char D_00220E88[];
char D_00223380[8] = {0};

extern s32 func_L00_00777640(void *, s32, s32, s32 *);
extern Stat *func_L00_00777220(void *, s32, s32, s32);
extern s32 func_0011D920(char *, const char *, ...);
extern Rank *func_L00_0077BD18(void *, s32);
extern Rank *func_L00_0077BAC0(void *, s32);
extern u8 *func_L00_00771200(void *, s32, s32);
extern s32 func_0011AB04(char *);
extern void func_L00_005C2988(char *, u8 *, s32);
extern void func_L00_00769E98(f32, char *, s32, s32, Item *);
extern const char *func_0045E850(s32);
extern s32 func_L00_00780C80(f32);

#define SETTEXT(it, s) (it)->vt->xE8((it), (s))
#define SETLABEL(it, id) (it)->vt->xE8((it), func_0045E850(id))

/* Refreshes the stats and rank labels of the selected player row. */
void func_L00_00722A20(Self *s)
{
    s32 stats[100];
    Net *g;
    void *net50;
    void *net5C;
    s32 sel, kind, v;
    Stat *st;
    Rank *r;
    u8 *p;
    union { char text[0x100]; Rec rec; } u;

    g = D_002234A4;
    net50 = g->x50;
    net5C = g->x5C;
    if (s->x264 == 0) {
        return;
    }
    sel = s->xC0->vt->xA8(s->xC0);
    if (sel == -1) {
        return;
    }
    s->x2770 = s->x268[sel];
    if (s->x2770 == s->x2774) {
        return;
    }
    if (func_L00_00777640(net50, s->x2770, 0, stats)) {
        st = func_L00_00777220(net50, s->x2770, 2, 0);
        if (st != 0) {
            func_0011D920(u.text, D_00220E98, st->x1C);
        } else {
            u.text[0] = 0;
        }
        SETTEXT(s->w[3], u.text);
        func_0011D920(u.text, D_00220E98, stats[3]);
        SETTEXT(s->w[6], u.text);
        func_0011D920(u.text, D_00220E98, stats[4]);
        SETTEXT(s->w[7], u.text);
        func_0011D920(u.text, D_00220E98, stats[6]);
        SETTEXT(s->w[8], u.text);
        func_0011D920(u.text, D_00220E98, stats[7]);
        SETTEXT(s->w[9], u.text);
        func_0011D920(u.text, D_00220E98, 0);
        SETTEXT(s->w[10], u.text);
        func_0011D920(u.text, D_00220E98, stats[8]);
        SETTEXT(s->w[5], u.text);
    }
    kind = 0;
    r = func_L00_0077BD18(net5C, s->x2770);
    if (r != 0) {
        if (r->x40 == 0) {
            kind = 3;
        } else if (r->x40 == 1) {
            kind = 2;
        }
    }
    r = func_L00_0077BAC0(net5C, s->x2770);
    if (r != 0) {
        if (kind == 0) {
            kind = r->x40;
        }
        u.rec = r->x48;
        p = 0;
        if (u.rec.x[9] != -1) {
            p = func_L00_00771200(g->x3C, s->x2770, u.rec.x[9]);
        }
        if (p != 0) {
            p += 0x20;
            func_L00_005C2988(D_00223380, p, func_0011AB04((char *)p));
            func_L00_00769E98(0.7f, D_00223380, 0, s->x240 | 0x11, s->w[2]);
        } else {
            SETLABEL(s->w[2], 0x12C6);
        }
        v = func_L00_00780C80((f32)stats[2]) + 0x7570;
        if (v <= 0x7570) {
            v = 0x7571;
        }
        SETTEXT(s->w[4], D_00220E88);
        s->xB8->vt->x20(s->xB8, 2, 0);
        s->xB8->vt->x110(s->xB8, v);
    }
    if (D_002234A4->x34->x0 == s->x2770) {
        SETLABEL(s->w[0], 0xFAE);
        SETLABEL(s->w[1], 0xFAC);
    } else if (kind == 0) {
        SETLABEL(s->w[0], 0xFAD);
        SETLABEL(s->w[1], 0xFAD);
    } else if (kind == 1) {
        SETLABEL(s->w[0], 0xFAE);
        SETLABEL(s->w[1], 0xF76);
    } else if (kind == 2) {
        SETLABEL(s->w[0], 0xFAE);
        SETLABEL(s->w[1], 0xFAF);
    } else if (kind == 3) {
        SETLABEL(s->w[0], 0xFAE);
        SETLABEL(s->w[1], 0xFB1);
    }
    s->x2774 = s->x2770;
}
