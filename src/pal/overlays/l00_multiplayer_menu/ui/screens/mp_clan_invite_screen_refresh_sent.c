#include "common.h"
#include "pal/global_002234A4.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Obj Obj;
typedef struct MpWidgetVtable {
    u8 pad0[0x20];
    void (*set_state)(Obj *, s32, s32);
    void (*notify_state)(Obj *, s32, s32);
    u8 pad28[0x48 - 0x28];
    void (*set_scale)(Obj *, f32, f32);
    u8 pad4C[0x80 - 0x4C];
    void (*set_lines)(Obj *, s32, char **);
    u8 pad84[0x94 - 0x84];
    s32 (*get_line_count)(Obj *);
    u8 pad98[0xA4 - 0x98];
    void (*set_cursor)(Obj *, s32);
    s32 (*get_cursor)(Obj *);
    u8 padAC[0x120 - 0xAC];
    f32 (*get_text_scale)(Obj *);
} MpWidgetVtable;
struct Obj {
    u8 pad0[0x58];
    MpWidgetVtable *vt;
};

typedef struct Item {
    u8 pad0[0x1C];
    s32 player_id;
    u8 pad1C_[0];
    char name[1];
} Item;

typedef struct Grp {
    u8 pad0[4];
    s32 count;
    Item **items;
} Grp;

typedef struct Net {
    u8 pad0[0x440];
    u8 is_valid;
    u8 pad441[3];
    s32 list_index;
    u8 x448;
    u8 pad449[7];
    s32 revision;
    u8 pad454[4];
    Grp grp[1];
} Net;

typedef struct Ctx {
    u8 pad0[0x3C];
    Net *clans;
} Ctx;

typedef struct Self {
    u8 pad0[0xC0];
    Obj *sent_list;
    Obj *candidate_list;
    u8 padC8[0x240 - 0xC8];
    s32 widget_id_base;
    u8 pad244[0x260 - 0x244];
    u8 request_pending;
    u8 pad261[3];
    s32 shown_revision;
    s32 sent_count;
    s32 invited_ids[64];
} Self;

typedef struct Line {
    u8 b[0x50];
} Line;

extern Line mp_clan_sent_invite_name_texts[];
extern u8 game_settings[];

extern s32 libc_strlen(char *);
extern void text_from_utf8_n_mp(s32, s32, s32);
extern f32 gui_element_get_width_level_pal(s32);
extern void text_copy_truncated(char *, Line *, s32, f32, f32, f32);
extern void mp_clan_request_sent_invites(Net *);
extern void mp_screen_set_selection(Self *, s32, s32);

/* Requests the sent invitations when flagged and, when their revision changes, rebuilds that
   list keeping the selection. An empty list is disabled and the focus moves to the player list. */
void mp_clan_invite_screen_refresh_sent(Self *screen)
{
    char *buf[64];
    Net *clan;
    Grp *invites;
    Item *e;
    s32 sel;
    s32 idx;
    s32 i;
    s32 j;
    s32 n;
    s32 v;
    s32 t;
    f32 f;
    u8 *p;

    clan = ((Ctx *)mp_session_pal)->clans;
    invites = NULL;
    if (clan->is_valid != 0 && clan->list_index >= 0) {
        invites = &clan->grp[clan->list_index];
    }
    if (screen->request_pending != 0 && clan->x448 == 0) {
        screen->shown_revision = clan->revision;
        mp_clan_request_sent_invites(clan);
        screen->request_pending = 0;
    }
    if (invites != NULL && clan->revision != screen->shown_revision) {
        screen->shown_revision = clan->revision;
        n = 0x40;
        v = invites->count;
        t = v < 0x41;
        if (t != 0) {
            n = v;
        }
        screen->sent_count = n;
        sel = -1;
        idx = screen->sent_list->vt->get_cursor(screen->sent_list);
        if (idx != -1) {
            sel = screen->invited_ids[idx];
        }
        for (j = 0; j < screen->sent_count; j++) {
            e = invites->items[j];
            buf[j] = e->name;
            screen->invited_ids[j] = e->player_id;
            if (sel == e->player_id) {
                idx = j;
            }
        }
        for (i = 0; i < screen->sent_count; i++) {
            text_from_utf8_n_mp((s32)&mp_clan_sent_invite_name_texts[i], (s32)buf[i], libc_strlen(buf[i]));
            f = screen->sent_list->vt->get_text_scale(screen->sent_list);
            text_copy_truncated(buf[i], &mp_clan_sent_invite_name_texts[i], 0, f, gui_element_get_width_level_pal(screen->widget_id_base | 0x26), 1.0f);
        }
        screen->sent_list->vt->set_lines(screen->sent_list, screen->sent_count, buf);
        screen->sent_list->vt->set_cursor(screen->sent_list, idx);
        p = game_settings;
        if (p[0xBD] == 4) {
            screen->sent_list->vt->set_scale(screen->sent_list, 1.0f, 1.0f);
        }
    }
    if (screen->sent_count <= 0) {
        screen->sent_list->vt->set_state(screen->sent_list, 3, 0);
        if (screen->candidate_list->vt->get_line_count(screen->candidate_list) > 0) {
            screen->candidate_list->vt->notify_state(screen->candidate_list, 4, 0);
            mp_screen_set_selection(screen, 5, 0);
        }
    } else {
        screen->sent_list->vt->set_state(screen->sent_list, 4, 0);
    }
}
