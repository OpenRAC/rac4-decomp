/* cflags: -O2 -G8 -fopt-stack @divpad */
#include "common.h"

typedef struct Item Item;
typedef struct VTable {
    u8 _p0[0x20];
    void (*x20)(Item *, s32, s32);
    void (*x24)(Item *, s32, s32);
    u8 _p28[0xE4 - 0x28];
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
    u8 _p0[0xBC];
    Item *xBC;
    Item *xC0;
    Item *xC4;
    Item *xC8;
    Item *xCC;
    Item *xD0;
    Item *xD4;
    Item *xD8;
    Item *xDC;
    Item *xE0;
    Item *xE4;
    u8 _pE8[0xEC - 0xE8];
    Item *xEC;
    u8 _pF0[0xF4 - 0xF0];
    Item *xF4;
    Item *xF8;
    u8 _pFC[0x240 - 0xFC];
    s32 x240;
    u8 _p244[0x260 - 0x244];
    s32 x260;
    s32 x264;
    s32 x268;
    u8 _p26C[0x26D - 0x26C];
    u8 x26D;
    u8 x26E;
    char x26F[0xE];
    u8 x27D;
    u8 _p27E[0x284 - 0x27E];
    u8 x284;
    u8 _p285[0x28D - 0x285];
    u8 x28D;
} Self;

typedef struct Who {
    s32 x0;
} Who;

typedef struct State {
    u8 _p0[8];
    u8 x8;
} State;

typedef struct Menu {
    u8 _p0[0x3D8];
    u8 x3D8;
    u8 _p3D9[0x448 - 0x3D9];
    u8 x448;
} Menu;

typedef struct Net {
    u8 _p0[0x34];
    Who *x34;
    u8 _p38[0x3C - 0x38];
    Menu *x3C;
    u8 _p40[0x48 - 0x40];
    u8 *x48;
    State *x4C;
    void *x50;
    u8 _p54[0x5C - 0x54];
    void *x5C;
} Net;

typedef struct Rec {
    s32 x[13];
} Rec;

typedef struct Rank {
    u8 _p0[0x1C];
    char x1C[0x24];
    s32 x40;
    s32 x44;
    Rec x48;
} Rank;

typedef struct Stat {
    u8 _p0[0x1C];
    s32 x1C;
} Stat;

typedef struct Widget {
    s32 x[0x11C];
} Widget;

extern Net *D_002233A4;
extern char D_00221368[];
extern char D_00221388[];
extern char D_00221390[];
extern char D_00221398[];
extern char D_004EC4F0[];
char D_002232D8[8] = {0};

extern s32 func_L00_00772630(void *, s32, s32, s32 *);
extern Stat *func_L00_00772210(void *, s32, s32, s32);
extern s32 func_0011D920(char *, const char *, ...);
extern Rank *func_L00_00776940(void *, s32);
extern Rank *func_L00_007766E8(void *, s32);
extern u8 *func_L00_0076C1F0(void *, s32, s32);
extern s32 func_0011AB04(char *);
extern char *func_0011AFC8(char *, const char *, s32);
extern void func_L00_005C17B0(char *, u8 *, s32);
extern void func_L00_00764E88(f32, char *, s32, s32, Item *);
extern const char *func_0045E038(s32);
extern s32 func_L00_0077B8A0(f32);
extern u8 *func_L00_0076F548(u8 *, s32);
extern void func_L00_0070C368(void *);
extern void func_L00_0070C8C0(void *, u8 *);
extern s32 func_L00_0070C410(s32);
extern s32 func_L00_0070C538(void *, s32);
extern void func_L00_0070C3E0(void *, s32);
extern s32 func_L00_00750930(Self *);

#define SETTEXT(it, s) (it)->vt->xE8((it), (s))
#define SETLABEL(it, id) (it)->vt->xE8((it), func_0045E038(id))


/* Refreshes the player details screen for the chosen player: name, clan tag, ladder numbers, position,
 * online status and location texts, and which buttons are active. ready never becomes 1 here, yet the disc tests it
 * twice: rac3's version of this screen has the same line, with more in front of it that could set it. */
void func_L00_00750A90(Self *s)
{
    Net *g;
    void *net5C;
    void *net50;
    Rank *r;
    Rank *r2;
    u8 *p;
    char *name;
    s32 v;

    g = D_002233A4;
    net5C = g->x5C;
    net50 = g->x50;
    if (g->x4C->x8) {
        return;
    }
    if (g->x3C->x448) {
        return;
    }
    if (g->x3C->x3D8) {
        return;
    }
    if (!s->x26E) {
        if (!s->x26D) {
            return;
        }
    }
    {
        s->x26E = 0;
        r = func_L00_007766E8(net5C, s->x260);
        if (r != 0) {
            Rec rec;
            s32 stats[100] __attribute__((aligned(16)));
            char text[0x100];

            func_0011AFC8(s->x26F, r->x1C, 0xE);
            name = s->x26F;
            s->x27D = 0;
            s->x264 = r->x40;
            rec = r->x48;
            p = 0;
            if (rec.x[9] != -1) {
                p = func_L00_0076C1F0(g->x3C, s->x260, rec.x[9]);
            }
            if (p != 0) {
                p += 0x20;
                s->x28D = 1;
                func_L00_005C17B0(D_002232D8, p, func_0011AB04((char *)p));
                func_L00_00764E88(0.75f, D_002232D8, 0, s->x240 | 0x11, s->xCC);
            } else {
                s->x28D = 0;
                s->xCC->vt->xE4(s->xCC);
            }
            if (s->x26D && func_L00_00772630(net50, s->x260, 0, stats)) {
                s->x26D = 0;
                func_0011D920(text, D_00221388, stats[3], stats[4]);
                SETTEXT(s->xDC, text);
                func_0011D920(text, D_00221388, stats[6], stats[7]);
                SETTEXT(s->xE0, text);
                {
                    f32 part = (f32)stats[9] / (f32)(stats[8] > 0 ? stats[8] : 1);
                    func_0011D920(text, D_00221390, stats[9], (s32)(part * 100.0f + 0.5f));
                }
                SETTEXT(s->xE4, text);
                func_0011D920(text, D_00221398, 0);
                SETTEXT(s->xEC, text);
                func_0011D920(text, D_00221398, stats[8]);
                SETTEXT(s->xD8, text);
                {
                    Stat *st = func_L00_00772210(net50, s->x260, 2, 0);

                    if (st != 0) {
                        func_0011D920(text, D_00221398, st->x1C);
                    } else {
                        text[0] = 0;
                    }
                    SETTEXT(s->xD0, text);
                }
                v = func_L00_0077B8A0((f32)stats[2]) + 0x7570;
                if (v <= 0x7570) {
                    v = 0x7571;
                }
                SETTEXT(s->xD4, D_00221368);
                s->xBC->vt->x20(s->xBC, 2, 0);
                s->xBC->vt->x110(s->xBC, v);
            }
        } else {
            s->x264 = 0;
            name = s->x26F;
        }
        r2 = func_L00_00776940(net5C, s->x260);
        if (r2 != 0) {
            func_0011AFC8(name, r->x1C, 0xE);
            s->x27D = 0;
            s->x268 = r2->x44;
            if (r2->x40 == 0) {
                s->x264 = 3;
            } else if (r2->x40 == 1) {
                s->x264 = 2;
            }
        } else {
            s->x268 = -1;
        }
        func_L00_005C17B0(D_004EC4F0, (u8 *)name, func_0011AB04(name));
        func_L00_00764E88(0.95f, D_004EC4F0, 0, s->x240 | 0x11, s->xC0);
        if (D_002233A4->x34->x0 == s->x260) {
            SETLABEL(s->xC4, 0xFAE);
            SETLABEL(s->xC8, 0xFAC);
            s->xF4->vt->x24(s->xF4, 3, 0);
            s->xF8->vt->x24(s->xF8, 3, 0);
        } else if (s->x264 == 0) {
            SETLABEL(s->xC4, 0xFAD);
            SETLABEL(s->xC8, 0xFAD);
            s->xF4->vt->x24(s->xF4, 3, 0);
            s->xF8->vt->x24(s->xF8, 3, 0);
        } else if (s->x264 == 1) {
            SETLABEL(s->xC4, 0xFAE);
            SETLABEL(s->xC8, 0xF76);
            s->xF4->vt->x24(s->xF4, 3, 0);
            s->xF8->vt->x24(s->xF8, 3, 0);
        } else if (s->x264 == 2) {
            SETLABEL(s->xC4, 0xFAE);
            SETLABEL(s->xC8, 0xFAF);
            s->xF8->vt->x24(s->xF8, s->x284 ? 3 : 4, 0);
        } else if (s->x264 == 3) {
            s32 ready = 0;

            if (s->x268 >= 0) {
                u8 *game = func_L00_0076F548(g->x48, s->x268);
                if (game != 0) {
                    Widget settings;
                    func_L00_0070C368(&settings);
                    func_L00_0070C8C0(&settings, game);
                    ready = func_L00_0070C538(&settings, func_L00_0070C410(0x44)) ? ready : 0;
                    if (!ready) {
                        func_L00_00750930(s);
                    }
                    func_L00_0070C3E0(&settings, 2);
                }
            }
            if (ready) {
                SETLABEL(s->xC4, 0xFAE);
                SETLABEL(s->xC8, 0xFB0);
                s->xF8->vt->x24(s->xF8, 3, 0);
            } else {
                SETLABEL(s->xC4, 0xFAE);
                SETLABEL(s->xC8, 0xFB1);
                s->xF8->vt->x24(s->xF8, 3, 0);
            }
        }
    }
}
