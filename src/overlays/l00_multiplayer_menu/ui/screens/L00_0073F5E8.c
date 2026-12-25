#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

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
    s32 x368;
    s32 x36C;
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

extern Net *mp_session;
extern char D_00221198[];
extern char D_00221188[];
char D_002232C0[8] = {0};

extern s32 func_L00_00772630(void *, s32, s32, s32 *);
extern Stat *func_L00_00772210(void *, s32, s32, s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern Rank *func_L00_00776940(void *, s32);
extern Rank *func_L00_007766E8(void *, s32);
extern u8 *func_L00_0076C1F0(void *, s32, s32);
extern s32 libc_strlen(char *);
extern void text_from_utf8_n_mp(char *, u8 *, s32);
/* PAL passes the scale through the wrapper in f12 to 00769EB8. */
extern void func_L00_00764E88(f32, char *, s32, s32, Item *);
extern const char *text_get(s32);
extern s32 mp_skill_level(f32);

#define SETTEXT(it, s) (it)->vt->xE8((it), (s))
#define SETLABEL(it, id) (it)->vt->xE8((it), func_0045E038(id))

/* Shows the statistics, clan tag, rank icon and action labels of the player selected in the
   list, when the selection has changed. */
void func_L00_0073F5E8(Self *menu)
{
    s32 stats[100];
    Net *g;
    void *net50;
    void *net5C;
    s32 row, kind, v;
    Stat *ranking;
    Rank *record;
    u8 *p;
    union { char text[0x100]; Rec rec; } u;

    g = mp_session;
    net50 = g->x50;
    net5C = g->x5C;
    if (menu->x264 == 0) {
        return;
    }
    row = menu->xC0->vt->xA8(menu->xC0);
    if (row == -1) {
        return;
    }
    menu->x368 = menu->x268[row];
    if (menu->x368 == menu->x36C) {
        return;
    }
    if (func_L00_00772630(net50, menu->x368, 0, stats)) {
        ranking = func_L00_00772210(net50, menu->x368, 2, 0);
        if (ranking != 0) {
            libc_sprintf(u.text, D_00221198, ranking->x1C);
        } else {
            u.text[0] = 0;
        }
        SETTEXT(menu->w[3], u.text);
        libc_sprintf(u.text, D_00221198, stats[3]);
        SETTEXT(menu->w[6], u.text);
        libc_sprintf(u.text, D_00221198, stats[4]);
        SETTEXT(menu->w[7], u.text);
        libc_sprintf(u.text, D_00221198, stats[6]);
        SETTEXT(menu->w[8], u.text);
        libc_sprintf(u.text, D_00221198, stats[7]);
        SETTEXT(menu->w[9], u.text);
        libc_sprintf(u.text, D_00221198, 0);
        SETTEXT(menu->w[10], u.text);
        libc_sprintf(u.text, D_00221198, stats[8]);
        SETTEXT(menu->w[5], u.text);
    }
    kind = 0;
    record = func_L00_00776940(net5C, menu->x368);
    if (record != 0) {
        if (record->x40 == 0) {
            kind = 3;
        } else if (record->x40 == 1) {
            kind = 2;
        }
    }
    record = func_L00_007766E8(net5C, menu->x368);
    if (record != 0) {
        if (kind == 0) {
            kind = record->x40;
        }
        u.rec = record->x48;
        p = 0;
        if (u.rec.x[9] != -1) {
            p = func_L00_0076C1F0(g->x3C, menu->x368, u.rec.x[9]);
        }
        if (p != 0) {
            p += 0x20;
            text_from_utf8_n_mp(D_002232C0, p, libc_strlen((char *)p));
            func_L00_00764E88(0.7f, D_002232C0, 0, menu->x240 | 0x11, menu->w[2]);
        } else {
            SETLABEL(menu->w[2], 0x12C6);
        }
        v = mp_skill_level((f32)stats[2]) + 0x7570;
        if (v <= 0x7570) {
            v = 0x7571;
        }
        SETTEXT(menu->w[4], D_00221188);
        menu->xB8->vt->x20(menu->xB8, 2, 0);
        menu->xB8->vt->x110(menu->xB8, v);
    }
    if (mp_session->x34->x0 == menu->x368) {
        SETLABEL(menu->w[0], 0xFAE);
        SETLABEL(menu->w[1], 0xFAC);
    } else if (kind == 0) {
        SETLABEL(menu->w[0], 0xFAD);
        SETLABEL(menu->w[1], 0xFAD);
    } else if (kind == 1) {
        SETLABEL(menu->w[0], 0xFAE);
        SETLABEL(menu->w[1], 0xF76);
    } else if (kind == 2) {
        SETLABEL(menu->w[0], 0xFAE);
        SETLABEL(menu->w[1], 0xFAF);
    } else if (kind == 3) {
        SETLABEL(menu->w[0], 0xFAE);
        SETLABEL(menu->w[1], 0xFB1);
    }
    menu->x36C = menu->x368;
}
