#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session;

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
    u8 request_pending;
    u8 pad261[7];
    s32 sent_count;
    s32 invited_ids[64];
} Self;

extern s32 D_00172194[];
extern s32 mp_menu_manager;

extern u8 *func_L00_007766E8(s32, s32);
extern u8 *func_L00_0076C1F0(Net *, s32, s32);
extern s32 text_get(s32);
extern s32 mp_menu_show_message_box(s32 a0, s32 a1, s32 text, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);
extern void func_L00_00768F10(Net *, s32, void *);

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

/* Sends a clan invitation to a player and flags the sent list for refresh. Returns 0 for the
   player themself, a member, or a player a message box refuses, and 1 otherwise, including when
   already invited. */
s32 func_L00_00727220(Self *screen, s32 id)
{
    Info info;
    Ctx *c;
    Net *clan;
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

    ctx = mp_menu_manager;
    if (id == D_00172194[0]) {
        return 0;
    }
    c = mp_session;
    clan = c->x3C;
    x5C = c->x5C;
    if (hasNet(clan, id)) {
        return 0;
    }
    r = func_L00_007766E8(x5C, id);
    if (r != NULL) {
        info = *(Info *)(r + 0x48);
        v = 0;
        if (info.x24 != -1) {
            v = func_L00_0076C1F0(c->x3C, id, info.x24);
        }
        if (v != 0) {
            a = text_get(0xFA5);
            b = 0x1874;
            goto show;
        }
    }
    if (hasLst(c->x4C, id)) {
        a = text_get(0xFA5);
        b = 0x1875;
show:
        mp_menu_show_message_box(ctx, a, text_get(b), 4, 0.6f, 0, 0, 0);
        return 0;
    }
    any = 0;
    for (i = 0; i < screen->sent_count; i++) {
        any |= screen->invited_ids[i] == id;
    }
    if (any != 0) {
        return 1;
    }
    func_L00_00768F10(clan, id, (u8 *)clan + 4);
    screen->request_pending = 1;
    return 1;
}
