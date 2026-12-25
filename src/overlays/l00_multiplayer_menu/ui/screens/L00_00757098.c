#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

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
    u8 _pC4[0xD0 - 0xC4];
    Item *w[11];
    u8 _pFC[0x240 - 0xFC];
    s32 x240;
    u8 _p244[0x264 - 0x244];
    s32 x264;
    s32 x268;
} Self;

typedef struct Ent {
    s32 x0;
    u8 _p4[0x14];
} Ent;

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
extern Ent mp_listed_players[];
extern char D_00221608[];
extern char D_00221600[];
char D_002232F8[8] = {0};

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

/* Fills the details panel for the player selected in the list: statistics, clan name, rank icon
   and the labels of the two action buttons by relation to the player. Does nothing when that
   player is already shown. */
void func_L00_00757098(Self *page)
{
    s32 stats[100];
    Net *session;
    void *net50;
    void *net5C;
    s32 selected_row, n, i, j, relation, v;
    Ent *entry;
    Stat *st;
    Rank *record;
    u8 *p;
    union { char text[0x100]; Rec rec; } u;

    session = mp_session;
    net50 = session->x50;
    net5C = session->x5C;
    selected_row = page->xC0->vt->xA8(page->xC0);
    if (selected_row == -1 || selected_row >= 11) {
        return;
    }
    page->x268 = -1;
    n = 0;
    entry = mp_listed_players;
    for (j = 12; j != 0; j--) {
        if (entry->x0 >= 0) {
            if (n == selected_row) {
                page->x268 = entry->x0;
            }
            n++;
        }
        entry++;
    }
    if (page->x268 == -1) {
        for (i = 0; i < 11; i++) {
            page->w[i]->vt->xE4(page->w[i]);
        }
        return;
    }
    if (page->x268 == page->x264) {
        return;
    }
    if (func_L00_00772630(net50, page->x268, 0, stats)) {
        st = func_L00_00772210(net50, page->x268, 2, 0);
        if (st != 0) {
            libc_sprintf(u.text, D_00221608, st->x1C);
        } else {
            u.text[0] = 0;
        }
        SETTEXT(page->w[3], u.text);
        libc_sprintf(u.text, D_00221608, stats[3]);
        SETTEXT(page->w[6], u.text);
        libc_sprintf(u.text, D_00221608, stats[4]);
        SETTEXT(page->w[7], u.text);
        libc_sprintf(u.text, D_00221608, stats[6]);
        SETTEXT(page->w[8], u.text);
        libc_sprintf(u.text, D_00221608, stats[7]);
        SETTEXT(page->w[9], u.text);
        libc_sprintf(u.text, D_00221608, 0);
        SETTEXT(page->w[10], u.text);
        libc_sprintf(u.text, D_00221608, stats[8]);
        SETTEXT(page->w[5], u.text);
    }
    relation = 0;
    record = func_L00_00776940(net5C, page->x268);
    if (record != 0) {
        if (record->x40 == 0) {
            relation = 3;
        } else if (record->x40 == 1) {
            relation = 2;
        }
    }
    record = func_L00_007766E8(net5C, page->x268);
    if (record != 0) {
        if (relation == 0) {
            relation = record->x40;
        }
        u.rec = record->x48;
        p = 0;
        if (u.rec.x[9] != -1) {
            p = func_L00_0076C1F0(session->x3C, page->x268, u.rec.x[9]);
        }
        if (p != 0) {
            p += 0x20;
            text_from_utf8_n_mp(D_002232F8, p, libc_strlen((char *)p));
            func_L00_00764E88(0.7f, D_002232F8, 0, page->x240 | 0x11, page->w[2]);
        } else {
            SETLABEL(page->w[2], 0x12C6);
        }
        v = mp_skill_level((f32)stats[2]) + 0x7570;
        if (v <= 0x7570) {
            v = 0x7571;
        }
        SETTEXT(page->w[4], D_00221600);
        page->xB8->vt->x20(page->xB8, 2, 0);
        page->xB8->vt->x110(page->xB8, v);
    }
    if (mp_session->x34->x0 == page->x268) {
        SETLABEL(page->w[0], 0xFAE);
        SETLABEL(page->w[1], 0xFAC);
    } else if (relation == 0) {
        SETLABEL(page->w[0], 0xFAD);
        SETLABEL(page->w[1], 0xFAD);
    } else if (relation == 1) {
        SETLABEL(page->w[0], 0xFAE);
        SETLABEL(page->w[1], 0xF76);
    } else if (relation == 2) {
        SETLABEL(page->w[0], 0xFAE);
        SETLABEL(page->w[1], 0xFAF);
    } else if (relation == 3) {
        SETLABEL(page->w[0], 0xFAE);
        SETLABEL(page->w[1], 0xFB1);
    }
    page->x264 = page->x268;
}
