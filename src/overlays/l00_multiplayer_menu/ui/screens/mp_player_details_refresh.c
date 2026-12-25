/* cflags: -O2 -G8 -fopt-stack @divpad */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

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
    Item *clan_name_item;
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
    s32 account_id;
    s32 presence;
    s32 world_id;
    u8 _p26C[0x26D - 0x26C];
    u8 request_stats;
    u8 request_account;
    char name[0xE];
    u8 x27D;
    u8 _p27E[0x284 - 0x27E];
    u8 x284;
    u8 _p285[0x28D - 0x285];
    u8 has_clan;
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

extern Net *mp_session;
extern char D_00221368[];
extern char D_00221388[];
extern char D_00221390[];
extern char D_00221398[];
extern char D_004EC4F0[];
char D_002232D8[8] = {0};

extern s32 func_L00_00772630(void *, s32, s32, s32 *);
extern Stat *func_L00_00772210(void *, s32, s32, s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern Rank *func_L00_00776940(void *, s32);
extern Rank *func_L00_007766E8(void *, s32);
extern u8 *func_L00_0076C1F0(void *, s32, s32);
extern s32 libc_strlen(char *);
extern char *libc_strncpy(char *, const char *, s32);
extern void text_from_utf8_n_mp(char *, u8 *, s32);
extern void func_L00_00764E88(f32, char *, s32, s32, Item *);
extern const char *text_get(s32);
extern s32 mp_skill_level(f32);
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
void mp_player_details_refresh(Self *screen)
{
    Net *services;
    void *lookup;
    void *ladder;
    Rank *account;
    Rank *presence_info;
    u8 *p;
    char *name;
    s32 v;

    services = mp_session;
    lookup = services->x5C;
    ladder = services->x50;
    if (services->x4C->x8) {
        return;
    }
    if (services->x3C->x448) {
        return;
    }
    if (services->x3C->x3D8) {
        return;
    }
    if (!screen->request_account) {
        if (!screen->request_stats) {
            return;
        }
    }
    {
        screen->request_account = 0;
        account = func_L00_007766E8(lookup, screen->account_id);
        if (account != 0) {
            Rec rec;
            s32 stats[100] __attribute__((aligned(16)));
            char text[0x100];

            libc_strncpy(screen->name, account->x1C, 0xE);
            name = screen->name;
            screen->x27D = 0;
            screen->presence = account->x40;
            rec = account->x48;
            p = 0;
            if (rec.x[9] != -1) {
                p = func_L00_0076C1F0(services->x3C, screen->account_id, rec.x[9]);
            }
            if (p != 0) {
                p += 0x20;
                screen->has_clan = 1;
                text_from_utf8_n_mp(D_002232D8, p, libc_strlen((char *)p));
                func_L00_00764E88(0.75f, D_002232D8, 0, screen->x240 | 0x11, screen->clan_name_item);
            } else {
                screen->has_clan = 0;
                screen->clan_name_item->vt->xE4(screen->clan_name_item);
            }
            if (screen->request_stats && func_L00_00772630(ladder, screen->account_id, 0, stats)) {
                screen->request_stats = 0;
                libc_sprintf(text, D_00221388, stats[3], stats[4]);
                SETTEXT(screen->xDC, text);
                libc_sprintf(text, D_00221388, stats[6], stats[7]);
                SETTEXT(screen->xE0, text);
                {
                    f32 part = (f32)stats[9] / (f32)(stats[8] > 0 ? stats[8] : 1);
                    libc_sprintf(text, D_00221390, stats[9], (s32)(part * 100.0f + 0.5f));
                }
                SETTEXT(screen->xE4, text);
                libc_sprintf(text, D_00221398, 0);
                SETTEXT(screen->xEC, text);
                libc_sprintf(text, D_00221398, stats[8]);
                SETTEXT(screen->xD8, text);
                {
                    Stat *st = func_L00_00772210(ladder, screen->account_id, 2, 0);

                    if (st != 0) {
                        libc_sprintf(text, D_00221398, st->x1C);
                    } else {
                        text[0] = 0;
                    }
                    SETTEXT(screen->xD0, text);
                }
                v = mp_skill_level((f32)stats[2]) + 0x7570;
                if (v <= 0x7570) {
                    v = 0x7571;
                }
                SETTEXT(screen->xD4, D_00221368);
                screen->xBC->vt->x20(screen->xBC, 2, 0);
                screen->xBC->vt->x110(screen->xBC, v);
            }
        } else {
            screen->presence = 0;
            name = screen->name;
        }
        presence_info = func_L00_00776940(lookup, screen->account_id);
        if (presence_info != 0) {
            libc_strncpy(name, account->x1C, 0xE);
            screen->x27D = 0;
            screen->world_id = presence_info->x44;
            if (presence_info->x40 == 0) {
                screen->presence = 3;
            } else if (presence_info->x40 == 1) {
                screen->presence = 2;
            }
        } else {
            screen->world_id = -1;
        }
        text_from_utf8_n_mp(D_004EC4F0, (u8 *)name, libc_strlen(name));
        func_L00_00764E88(0.95f, D_004EC4F0, 0, screen->x240 | 0x11, screen->xC0);
        if (mp_session->x34->x0 == screen->account_id) {
            SETLABEL(screen->xC4, 0xFAE);
            SETLABEL(screen->xC8, 0xFAC);
            screen->xF4->vt->x24(screen->xF4, 3, 0);
            screen->xF8->vt->x24(screen->xF8, 3, 0);
        } else if (screen->presence == 0) {
            SETLABEL(screen->xC4, 0xFAD);
            SETLABEL(screen->xC8, 0xFAD);
            screen->xF4->vt->x24(screen->xF4, 3, 0);
            screen->xF8->vt->x24(screen->xF8, 3, 0);
        } else if (screen->presence == 1) {
            SETLABEL(screen->xC4, 0xFAE);
            SETLABEL(screen->xC8, 0xF76);
            screen->xF4->vt->x24(screen->xF4, 3, 0);
            screen->xF8->vt->x24(screen->xF8, 3, 0);
        } else if (screen->presence == 2) {
            SETLABEL(screen->xC4, 0xFAE);
            SETLABEL(screen->xC8, 0xFAF);
            screen->xF8->vt->x24(screen->xF8, screen->x284 ? 3 : 4, 0);
        } else if (screen->presence == 3) {
            s32 ready = 0;

            if (screen->world_id >= 0) {
                u8 *game = func_L00_0076F548(services->x48, screen->world_id);
                if (game != 0) {
                    Widget settings;
                    func_L00_0070C368(&settings);
                    func_L00_0070C8C0(&settings, game);
                    ready = func_L00_0070C538(&settings, func_L00_0070C410(0x44)) ? ready : 0;
                    if (!ready) {
                        func_L00_00750930(screen);
                    }
                    func_L00_0070C3E0(&settings, 2);
                }
            }
            if (ready) {
                SETLABEL(screen->xC4, 0xFAE);
                SETLABEL(screen->xC8, 0xFB0);
                screen->xF8->vt->x24(screen->xF8, 3, 0);
            } else {
                SETLABEL(screen->xC4, 0xFAE);
                SETLABEL(screen->xC8, 0xFB1);
                screen->xF8->vt->x24(screen->xF8, 3, 0);
            }
        }
    }
}
