/* PAL donor: src/pal/overlays/l00_multiplayer_menu/ui/screens/L00_00722A20.c at 4e2a09e9a934ff532f731abd12de293f5320433d. */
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

extern Net *mp_session;
extern char D_00220DD0[];
extern char D_00220DC0[];
char D_00223280[8] = {0};

extern s32 func_L00_00772630(void *, s32, s32, s32 *);
extern Stat *func_L00_00772210(void *, s32, s32, s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern Rank *func_L00_00776940(void *, s32);
extern Rank *func_L00_007766E8(void *, s32);
extern u8 *func_L00_0076C1F0(void *, s32, s32);
extern s32 libc_strlen(char *);
extern void text_from_utf8_n_mp(char *, u8 *, s32);
extern void func_L00_00764E88(f32, char *, s32, s32, Item *);
extern const char *text_get(s32);
extern s32 mp_skill_level(f32);

#define SETTEXT(it, s) (it)->vt->xE8((it), (s))
#define SETLABEL(it, id) (it)->vt->xE8((it), func_0045E038(id))

/* Refreshes the stats and rank labels of the selected player row. */
void func_L00_0071EA60(Self *screen) {
    s32 stats[100];
    Net *session;
    void *net50;
    void *net5C;
    s32 selected_row, relationship, v;
    Stat *st;
    Rank *r;
    u8 *p;
    union { char text[0x100]; Rec rec; } u;

    session = mp_session;
    net50 = session->x50;
    net5C = session->x5C;
    if (screen->x264 == 0) {
        return;
    }
    selected_row = screen->xC0->vt->xA8(screen->xC0);
    if (selected_row == -1) {
        return;
    }
    screen->x2770 = screen->x268[selected_row];
    if (screen->x2770 == screen->x2774) {
        return;
    }
    if (func_L00_00772630(net50, screen->x2770, 0, stats)) {
        st = func_L00_00772210(net50, screen->x2770, 2, 0);
        if (st != 0) {
            libc_sprintf(u.text, D_00220DD0, st->x1C);
        } else {
            u.text[0] = 0;
        }
        SETTEXT(screen->w[3], u.text);
        libc_sprintf(u.text, D_00220DD0, stats[3]);
        SETTEXT(screen->w[6], u.text);
        libc_sprintf(u.text, D_00220DD0, stats[4]);
        SETTEXT(screen->w[7], u.text);
        libc_sprintf(u.text, D_00220DD0, stats[6]);
        SETTEXT(screen->w[8], u.text);
        libc_sprintf(u.text, D_00220DD0, stats[7]);
        SETTEXT(screen->w[9], u.text);
        libc_sprintf(u.text, D_00220DD0, 0);
        SETTEXT(screen->w[10], u.text);
        libc_sprintf(u.text, D_00220DD0, stats[8]);
        SETTEXT(screen->w[5], u.text);
    }
    relationship = 0;
    r = func_L00_00776940(net5C, screen->x2770);
    if (r != 0) {
        if (r->x40 == 0) {
            relationship = 3;
        } else if (r->x40 == 1) {
            relationship = 2;
        }
    }
    r = func_L00_007766E8(net5C, screen->x2770);
    if (r != 0) {
        if (relationship == 0) {
            relationship = r->x40;
        }
        u.rec = r->x48;
        p = 0;
        if (u.rec.x[9] != -1) {
            p = func_L00_0076C1F0(session->x3C, screen->x2770, u.rec.x[9]);
        }
        if (p != 0) {
            p += 0x20;
            text_from_utf8_n_mp(D_00223280, p, libc_strlen((char *)p));
            func_L00_00764E88(0.7f, D_00223280, 0, screen->x240 | 0x11, screen->w[2]);
        } else {
            SETLABEL(screen->w[2], 0x12C6);
        }
        v = mp_skill_level((f32)stats[2]) + 0x7570;
        if (v <= 0x7570) {
            v = 0x7571;
        }
        SETTEXT(screen->w[4], D_00220DC0);
        screen->xB8->vt->x20(screen->xB8, 2, 0);
        screen->xB8->vt->x110(screen->xB8, v);
    }
    if (mp_session->x34->x0 == screen->x2770) {
        SETLABEL(screen->w[0], 0xFAE);
        SETLABEL(screen->w[1], 0xFAC);
    } else if (relationship == 0) {
        SETLABEL(screen->w[0], 0xFAD);
        SETLABEL(screen->w[1], 0xFAD);
    } else if (relationship == 1) {
        SETLABEL(screen->w[0], 0xFAE);
        SETLABEL(screen->w[1], 0xF76);
    } else if (relationship == 2) {
        SETLABEL(screen->w[0], 0xFAE);
        SETLABEL(screen->w[1], 0xFAF);
    } else if (relationship == 3) {
        SETLABEL(screen->w[0], 0xFAE);
        SETLABEL(screen->w[1], 0xFB1);
    }
    screen->x2774 = screen->x2770;
}
