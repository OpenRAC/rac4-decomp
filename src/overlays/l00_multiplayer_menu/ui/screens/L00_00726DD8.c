/* cflags: -fmove-all-movables */
#include "common.h"
#include "pal/global_002234A4.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern void *mp_session;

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
    s32 shown_revision;
    s32 friend_count;
    s32 candidate_ids[1];
} Self;

typedef struct {
    s32 x0;
    u8 pad4[4];
    char x8[0x10];
} Ent;

typedef struct {
    u8 pad[0x50];
} Text;

extern Ent mp_listed_players[];
extern Text D_003C61B0[];

extern s32 text_get(s32);
extern s32 libc_strlen(char *);
extern void text_from_utf8_n_mp(s32, s32, s32);
extern f32 func_L00_0069C148(s32);
extern void text_copy_truncated(char *, Text *, s32, f32, f32, f32);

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

/* When the friend list changes, rebuilds the list of players who can be invited: a name entry
   row, friends outside the clan, then up to 11 other players who are neither members nor
   friends. */
void func_L00_00726DD8(Self *screen)
{
    char *names[76];
    Ctx *c;
    Lst *friends;
    Net *clan;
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
    friends = ((Ctx *)mp_session)->x38;
    if (friends->x0 != 0 && friends->x4 >= 0) {
        g = &friends->grp[friends->x4];
    }
    clan = ((Ctx *)mp_session)->x3C;
    if (g == NULL) return;
    if (friends->x10 == screen->shown_revision) return;
    screen->shown_revision = friends->x10;
    sel = 0;
    cur = -1;
    m = 0x40;
    {
        s32 w = g->x4;
        s32 t = w < 0x41;
        if (t != 0) m = w;
    }
    screen->friend_count = m;
    idx = screen->xC4->x58->xA8(screen->xC4);
    if (idx != -1) {
        cur = screen->candidate_ids[idx];
    }
    names[0] = (char *)text_get(0xFD1);
    n = 1;
    for (i = 0; i < screen->friend_count; i++) {
        it = g->x8[i];
        if (!hasNet(clan, it->x1C)) {
            names[n] = it->x20;
            screen->candidate_ids[n] = it->x1C;
            if (cur == screen->candidate_ids[n]) sel = n;
            n++;
        }
    }
    for (k = 0; k < 11; k++) {
        if (mp_listed_players[k].x0 < 0) continue;
        if (hasNet(clan, mp_listed_players[k].x0)) continue;
        if (hasLst(friends, mp_listed_players[k].x0)) continue;
        names[n] = mp_listed_players[k].x8;
        v = mp_listed_players[k].x0;
        screen->candidate_ids[n] = v;
        if (cur == v) sel = n;
        n++;
    }
    for (j = 0; j < n; j++) {
        text_from_utf8_n_mp((s32)&D_003C61B0[j], (s32)names[j], libc_strlen(names[j]));
        f = screen->xC4->x58->x120(screen->xC4);
        text_copy_truncated(names[j], &D_003C61B0[j], 0, f, func_L00_0069C148(screen->x240 | 0x15), 1.0f);
    }
    screen->xC4->x58->x80(screen->xC4, n, names);
    screen->xC4->x58->xA4(screen->xC4, sel);
    if (n <= 0) {
        screen->xC4->x58->x20(screen->xC4, 3, 0);
    } else {
        screen->xC4->x58->x20(screen->xC4, 4, 0);
    }
}
