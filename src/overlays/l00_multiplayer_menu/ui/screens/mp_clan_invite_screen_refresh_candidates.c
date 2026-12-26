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
    s32 player_id;
    char name[1];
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
    u8 pad8[8];
    s32 revision;
    u8 pad14[0x28 - 0x14];
    Grp grp[1];
} Lst;

typedef struct Ctx {
    u8 pad0[0x38];
    Lst *friends;
    Net *clans;
} Ctx;

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*set_state)(VObj *, s32, s32);
    u8 pad24[0x80 - 0x24];
    void (*set_lines)(VObj *, s32, char **);
    u8 pad84[0xA4 - 0x84];
    void (*set_cursor)(VObj *, s32);
    s32 (*get_cursor)(VObj *);
    u8 padAC[0x120 - 0xAC];
    f32 (*get_text_scale)(VObj *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *vtable;
};

typedef struct Self {
    u8 pad0[0xC4];
    VObj *candidate_list;
    u8 padC8[0x240 - 0xC8];
    s32 widget_id_base;
    u8 pad244[0x36C - 0x244];
    s32 shown_revision;
    s32 friend_count;
    s32 candidate_ids[1];
} Self;

typedef struct {
    s32 player_id;
    u8 pad4[4];
    char name[0x10];
} Ent;

typedef struct {
    u8 pad[0x50];
} Text;

extern Ent mp_listed_players[];
extern Text mp_clan_invite_candidate_name_texts[];

extern s32 text_get(s32);
extern s32 libc_strlen(char *);
extern void text_from_utf8_n_mp(s32, s32, s32);
extern f32 gui_element_get_width_level(s32);
extern void text_copy_truncated(char *, Text *, s32, f32, f32, f32);

static inline u8 hasNet(Net *net, s32 id)
{
    Grp *g;
    s32 r;
    s32 i;

    r = 0;
    g = NULL;
    if (net->is_valid != 0 && net->list_index >= 0) {
        g = &net->grp[net->list_index];
    }
    if (g != NULL) {
        for (i = 0; i < g->count; i++) {
            if (g->items[i]->player_id == id) {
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
    if (l->is_valid != 0 && l->group_index >= 0) {
        g = &l->grp[l->group_index];
    }
    if (g != NULL) {
        for (i = 0; i < g->count; i++) {
            if (g->items[i]->player_id == id) {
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
void mp_clan_invite_screen_refresh_candidates(Self *screen)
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
    friends = ((Ctx *)mp_session)->friends;
    if (friends->is_valid != 0 && friends->group_index >= 0) {
        g = &friends->grp[friends->group_index];
    }
    clan = ((Ctx *)mp_session)->clans;
    if (g == NULL) return;
    if (friends->revision == screen->shown_revision) return;
    screen->shown_revision = friends->revision;
    sel = 0;
    cur = -1;
    m = 0x40;
    {
        s32 w = g->count;
        s32 t = w < 0x41;
        if (t != 0) m = w;
    }
    screen->friend_count = m;
    idx = screen->candidate_list->vtable->get_cursor(screen->candidate_list);
    if (idx != -1) {
        cur = screen->candidate_ids[idx];
    }
    names[0] = (char *)text_get(0xFD1);
    n = 1;
    for (i = 0; i < screen->friend_count; i++) {
        it = g->items[i];
        if (!hasNet(clan, it->player_id)) {
            names[n] = it->name;
            screen->candidate_ids[n] = it->player_id;
            if (cur == screen->candidate_ids[n]) sel = n;
            n++;
        }
    }
    for (k = 0; k < 11; k++) {
        if (mp_listed_players[k].player_id < 0) continue;
        if (hasNet(clan, mp_listed_players[k].player_id)) continue;
        if (hasLst(friends, mp_listed_players[k].player_id)) continue;
        names[n] = mp_listed_players[k].name;
        v = mp_listed_players[k].player_id;
        screen->candidate_ids[n] = v;
        if (cur == v) sel = n;
        n++;
    }
    for (j = 0; j < n; j++) {
        text_from_utf8_n_mp((s32)&mp_clan_invite_candidate_name_texts[j], (s32)names[j], libc_strlen(names[j]));
        f = screen->candidate_list->vtable->get_text_scale(screen->candidate_list);
        text_copy_truncated(names[j], &mp_clan_invite_candidate_name_texts[j], 0, f, gui_element_get_width_level(screen->widget_id_base | 0x15), 1.0f);
    }
    screen->candidate_list->vtable->set_lines(screen->candidate_list, n, names);
    screen->candidate_list->vtable->set_cursor(screen->candidate_list, sel);
    if (n <= 0) {
        screen->candidate_list->vtable->set_state(screen->candidate_list, 3, 0);
    } else {
        screen->candidate_list->vtable->set_state(screen->candidate_list, 4, 0);
    }
}
