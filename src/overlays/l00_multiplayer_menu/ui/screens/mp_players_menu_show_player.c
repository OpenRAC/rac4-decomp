#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Widget Widget;
typedef struct WidgetVtbl {
    u8 _p0[0x20];
    void (*set_state)(Widget *, s32, s32);
    u8 _p24[0xA8 - 0x24];
    s32 (*get_selected)(Widget *);
    u8 _pAC[0xE4 - 0xAC];
    void (*xE4)(Widget *);
    void (*set_text)(Widget *, const char *);
    u8 _pEC[0x110 - 0xEC];
    void (*x110)(Widget *, s32);
} WidgetVtbl;

struct Widget {
    u8 _p0[0x58];
    WidgetVtbl *vt;
};

typedef struct PlayersScreen {
    u8 _p0[0xB8];
    Widget *xB8;
    u8 _pBC[0xC0 - 0xBC];
    Widget *player_list;
    u8 _pC4[0xD0 - 0xC4];
    Widget *w[11];
    u8 _pFC[0x240 - 0xFC];
    s32 element_id_base;
    u8 _p244[0x264 - 0x244];
    s32 shown_player_id;
    s32 selected_player_id;
} PlayersScreen;

typedef struct ListedPlayer {
    s32 player_id;
    u8 _p4[0x14];
} ListedPlayer;

typedef struct Who {
    s32 player_id;
} Who;

typedef struct MpSession {
    u8 _p0[0x34];
    Who *local_player;
    u8 _p38[0x3C - 0x38];
    void *clan_data;
    u8 _p40[0x50 - 0x40];
    void *x50;
    u8 _p54[0x5C - 0x54];
    void *x5C;
} MpSession;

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

extern MpSession *mp_session;
extern ListedPlayer mp_listed_players[];
extern char mp_players_menu_number_format[];
extern char mp_players_menu_empty_text[];
char mp_players_menu_clan_text[8] = {0};

extern s32 mp_ladder_read_stats(void *, s32, s32, s32 *);
extern Stat *mp_ladder_get_position(void *, s32, s32, s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern Rank *mp_player_lookup_find_by_id(void *, s32);
extern Rank *mp_player_lookup_account_info(void *, s32);
extern u8 *mp_clan_find_by_id(void *, s32, s32);
extern s32 libc_strlen(char *);
extern void text_from_utf8_n_mp(char *, u8 *, s32);
extern void mp_widget_set_fitted_text_unflagged(f32, char *, s32, s32, Widget *);
extern const char *text_get(s32);
extern s32 mp_skill_level(f32);

#define SETTEXT(it, s) (it)->vt->set_text((it), (s))
#define SETLABEL(it, id) (it)->vt->set_text((it), func_0045E038(id))

/* Fills the details panel for the player selected in the list: statistics, clan name, rank icon
   and the labels of the two action buttons by relation to the player. Does nothing when that
   player is already shown. */
void mp_players_menu_show_player(PlayersScreen *page)
{
    s32 stats[100];
    MpSession *session;
    void *net50;
    void *net5C;
    s32 selected_row, n, i, j, relation, v;
    ListedPlayer *entry;
    Stat *st;
    Rank *record;
    u8 *p;
    union { char text[0x100]; Rec rec; } u;

    session = mp_session;
    net50 = session->x50;
    net5C = session->x5C;
    selected_row = page->player_list->vt->get_selected(page->player_list);
    if (selected_row == -1 || selected_row >= 11) {
        return;
    }
    page->selected_player_id = -1;
    n = 0;
    entry = mp_listed_players;
    for (j = 12; j != 0; j--) {
        if (entry->player_id >= 0) {
            if (n == selected_row) {
                page->selected_player_id = entry->player_id;
            }
            n++;
        }
        entry++;
    }
    if (page->selected_player_id == -1) {
        for (i = 0; i < 11; i++) {
            page->w[i]->vt->xE4(page->w[i]);
        }
        return;
    }
    if (page->selected_player_id == page->shown_player_id) {
        return;
    }
    if (mp_ladder_read_stats(net50, page->selected_player_id, 0, stats)) {
        st = mp_ladder_get_position(net50, page->selected_player_id, 2, 0);
        if (st != 0) {
            libc_sprintf(u.text, mp_players_menu_number_format, st->x1C);
        } else {
            u.text[0] = 0;
        }
        SETTEXT(page->w[3], u.text);
        libc_sprintf(u.text, mp_players_menu_number_format, stats[3]);
        SETTEXT(page->w[6], u.text);
        libc_sprintf(u.text, mp_players_menu_number_format, stats[4]);
        SETTEXT(page->w[7], u.text);
        libc_sprintf(u.text, mp_players_menu_number_format, stats[6]);
        SETTEXT(page->w[8], u.text);
        libc_sprintf(u.text, mp_players_menu_number_format, stats[7]);
        SETTEXT(page->w[9], u.text);
        libc_sprintf(u.text, mp_players_menu_number_format, 0);
        SETTEXT(page->w[10], u.text);
        libc_sprintf(u.text, mp_players_menu_number_format, stats[8]);
        SETTEXT(page->w[5], u.text);
    }
    relation = 0;
    record = mp_player_lookup_find_by_id(net5C, page->selected_player_id);
    if (record != 0) {
        if (record->x40 == 0) {
            relation = 3;
        } else if (record->x40 == 1) {
            relation = 2;
        }
    }
    record = mp_player_lookup_account_info(net5C, page->selected_player_id);
    if (record != 0) {
        if (relation == 0) {
            relation = record->x40;
        }
        u.rec = record->x48;
        p = 0;
        if (u.rec.x[9] != -1) {
            p = mp_clan_find_by_id(session->clan_data, page->selected_player_id, u.rec.x[9]);
        }
        if (p != 0) {
            p += 0x20;
            text_from_utf8_n_mp(mp_players_menu_clan_text, p, libc_strlen((char *)p));
            mp_widget_set_fitted_text_unflagged(0.7f, mp_players_menu_clan_text, 0, page->element_id_base | 0x11, page->w[2]);
        } else {
            SETLABEL(page->w[2], 0x12C6);
        }
        v = mp_skill_level((f32)stats[2]) + 0x7570;
        if (v <= 0x7570) {
            v = 0x7571;
        }
        SETTEXT(page->w[4], mp_players_menu_empty_text);
        page->xB8->vt->set_state(page->xB8, 2, 0);
        page->xB8->vt->x110(page->xB8, v);
    }
    if (mp_session->local_player->player_id == page->selected_player_id) {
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
    page->shown_player_id = page->selected_player_id;
}
