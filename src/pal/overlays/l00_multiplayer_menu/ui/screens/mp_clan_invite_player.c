#include "common.h"
#include "pal/global_002234A4.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Item {
    u8 pad0[0x1C];
    s32 player_id;
} Item;

typedef struct Grp {
    u8 pad0[4];
    s32 count;
    Item **items;
} Grp;

typedef struct Net {
    u8 pad0[0x3D0];
    u8 is_valid;
    u8 pad3D1[3];
    s32 list_index;
    u8 pad3D8[0x3E8 - 0x3D8];
    Grp grp[1];
} Net;

typedef struct Lst {
    u8 is_valid;
    u8 pad1[3];
    s32 group_index;
    u8 pad8[0x30 - 8];
    Grp grp[1];
} Lst;

typedef struct Ctx {
    u8 pad0[0x3C];
    Net *clans;
    u8 pad40[0x4C - 0x40];
    Lst *x4C;
    u8 pad50[0x5C - 0x50];
    s32 x5C;
    u8 *v;
} Ctx;

typedef struct Info {
    u8 b[0x24];
    s32 clan_id;
    u8 pad28[0x34 - 0x28];
} Info;

typedef struct Self {
    u8 pad0[0x260];
    u8 request_pending;
    u8 pad261[7];
    s32 sent_count;
    s32 invited_ids[64];
} Self;

extern s32 mp_local_account_id[];
extern s32 mp_menu_manager;

extern u8 *mp_player_lookup_account_info(s32, s32);
extern u8 *mp_clan_find_by_id(Net *, s32, s32);
extern s32 text_get(s32);
extern s32 mp_menu_show_message_box_pal(s32 a0, s32 a1, s32 text, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);
extern void mp_clan_invite(Net *, s32, void *);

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
    if (net->is_valid != 0 && net->list_index >= 0) {
        g = &net->grp[net->list_index];
    }
    if (g == NULL) {
        return r;
    }
    for (i = 0; i < g->count; i++) {
        if (g->items[i]->player_id == id) {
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
    if (l->is_valid != 0 && l->group_index >= 0) {
        g = &l->grp[l->group_index];
    }
    if (g == NULL) {
        return r;
    }
    for (i = 0; i < g->count; i++) {
        if (g->items[i]->player_id == id) {
            r = 1;
            break;
        }
    }
    return r;
}

/* Sends a clan invitation to a player and flags the sent list for refresh. Returns 0 for the
   player themself, a member, or a player a message box refuses, and 1 otherwise, including when
   already invited. */
s32 mp_clan_invite_player(Self *screen, s32 id)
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
    if (id == mp_local_account_id[0]) {
        return 0;
    }
    c = mp_session_pal;
    clan = c->clans;
    x5C = c->x5C;
    if (hasNet(clan, id)) {
        return 0;
    }
    r = mp_player_lookup_account_info(x5C, id);
    if (r != NULL) {
        info = *(Info *)(r + 0x48);
        v = 0;
        if (info.clan_id != -1) {
            v = mp_clan_find_by_id(c->clans, id, info.clan_id);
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
        mp_menu_show_message_box_pal(ctx, a, text_get(b), 4, 0.6f, 0, 0, 0);
        return 0;
    }
    any = 0;
    for (i = 0; i < screen->sent_count; i++) {
        any |= screen->invited_ids[i] == id;
    }
    if (any != 0) {
        return 1;
    }
    mp_clan_invite(clan, id, (u8 *)clan + 4);
    screen->request_pending = 1;
    return 1;
}
