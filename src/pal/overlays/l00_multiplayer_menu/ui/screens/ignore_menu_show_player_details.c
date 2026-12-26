#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Widget Widget;
typedef struct WidgetVtable {
    u8 _p0[0x20];
    void (*set_state)(Widget *, s32, s32);
    u8 _p24[0xA8 - 0x24];
    s32 (*get_selected_index)(Widget *);
    u8 _pAC[0xE4 - 0xAC];
    u8 _pE4[4];
    void (*set_text)(Widget *, const char *);
    u8 _pEC[0x110 - 0xEC];
    void (*x110)(Widget *, s32);
} WidgetVtable;

struct Widget {
    u8 _p0[0x58];
    WidgetVtable *vt;
};

typedef struct IgnoreMenu {
    u8 _p0[0xB8];
    Widget *xB8;
    u8 _pBC[0xC0 - 0xBC];
    Widget *player_list;
    u8 _pC4[0xD4 - 0xC4];
    Widget *stat_fields[11];
    u8 _p100[0x240 - 0x100];
    s32 element_id_base;
    u8 _p244[0x264 - 0x244];
    s32 x264;
    s32 row_player_ids[64];
    s32 selected_player_id;
    s32 shown_player_id;
} IgnoreMenu;

typedef struct LocalAccount {
    s32 account_id;
} LocalAccount;

typedef struct Net {
    u8 _p0[0x34];
    LocalAccount *local_account;
    u8 _p38[0x3C - 0x38];
    void *clans;
    u8 _p40[0x50 - 0x40];
    void *ladder;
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

extern Net *mp_session_pal;
extern char ignore_menu_number_format[];
extern char ignore_menu_blank_text[];
char ignore_menu_clan_text[8] = {0};

extern s32 mp_ladder_read_stats(void *, s32, s32, s32 *);
extern Stat *mp_ladder_get_position(void *, s32, s32, s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern Rank *mp_player_lookup_find_by_id(void *, s32);
extern Rank *mp_player_lookup_account_info(void *, s32);
extern u8 *mp_clan_find_by_id(void *, s32, s32);
extern s32 libc_strlen(char *);
extern void text_from_utf8_n_mp(char *, u8 *, s32);
/* PAL passes the scale through the wrapper in f12 to 00769EB8. */
extern void mp_widget_set_fitted_text_unflagged(f32, char *, s32, s32, Widget *);
extern const char *text_get(s32);
extern s32 mp_skill_level(f32);

#define SETTEXT(it, s) (it)->vt->set_text((it), (s))
#define SETLABEL(it, id) (it)->vt->set_text((it), func_0045E850(id))

/* Shows the statistics, clan tag, rank icon and action labels of the player selected in the
   list, when the selection has changed. */
void ignore_menu_show_player_details(IgnoreMenu *menu)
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

    g = mp_session_pal;
    net50 = g->ladder;
    net5C = g->x5C;
    if (menu->x264 == 0) {
        return;
    }
    row = menu->player_list->vt->get_selected_index(menu->player_list);
    if (row == -1) {
        return;
    }
    menu->selected_player_id = menu->row_player_ids[row];
    if (menu->selected_player_id == menu->shown_player_id) {
        return;
    }
    if (mp_ladder_read_stats(net50, menu->selected_player_id, 0, stats)) {
        ranking = mp_ladder_get_position(net50, menu->selected_player_id, 2, 0);
        if (ranking != 0) {
            libc_sprintf(u.text, ignore_menu_number_format, ranking->x1C);
        } else {
            u.text[0] = 0;
        }
        SETTEXT(menu->stat_fields[3], u.text);
        libc_sprintf(u.text, ignore_menu_number_format, stats[3]);
        SETTEXT(menu->stat_fields[6], u.text);
        libc_sprintf(u.text, ignore_menu_number_format, stats[4]);
        SETTEXT(menu->stat_fields[7], u.text);
        libc_sprintf(u.text, ignore_menu_number_format, stats[6]);
        SETTEXT(menu->stat_fields[8], u.text);
        libc_sprintf(u.text, ignore_menu_number_format, stats[7]);
        SETTEXT(menu->stat_fields[9], u.text);
        libc_sprintf(u.text, ignore_menu_number_format, 0);
        SETTEXT(menu->stat_fields[10], u.text);
        libc_sprintf(u.text, ignore_menu_number_format, stats[8]);
        SETTEXT(menu->stat_fields[5], u.text);
    }
    kind = 0;
    record = mp_player_lookup_find_by_id(net5C, menu->selected_player_id);
    if (record != 0) {
        if (record->x40 == 0) {
            kind = 3;
        } else if (record->x40 == 1) {
            kind = 2;
        }
    }
    record = mp_player_lookup_account_info(net5C, menu->selected_player_id);
    if (record != 0) {
        if (kind == 0) {
            kind = record->x40;
        }
        u.rec = record->x48;
        p = 0;
        if (u.rec.x[9] != -1) {
            p = mp_clan_find_by_id(g->clans, menu->selected_player_id, u.rec.x[9]);
        }
        if (p != 0) {
            p += 0x20;
            text_from_utf8_n_mp(ignore_menu_clan_text, p, libc_strlen((char *)p));
            mp_widget_set_fitted_text_unflagged(0.7f, ignore_menu_clan_text, 0, menu->element_id_base | 0x11, menu->stat_fields[2]);
        } else {
            SETLABEL(menu->stat_fields[2], 0x12C6);
        }
        v = mp_skill_level((f32)stats[2]) + 0x7570;
        if (v <= 0x7570) {
            v = 0x7571;
        }
        SETTEXT(menu->stat_fields[4], ignore_menu_blank_text);
        menu->xB8->vt->set_state(menu->xB8, 2, 0);
        menu->xB8->vt->x110(menu->xB8, v);
    }
    if (mp_session_pal->local_account->account_id == menu->selected_player_id) {
        SETLABEL(menu->stat_fields[0], 0xFAE);
        SETLABEL(menu->stat_fields[1], 0xFAC);
    } else if (kind == 0) {
        SETLABEL(menu->stat_fields[0], 0xFAD);
        SETLABEL(menu->stat_fields[1], 0xFAD);
    } else if (kind == 1) {
        SETLABEL(menu->stat_fields[0], 0xFAE);
        SETLABEL(menu->stat_fields[1], 0xF76);
    } else if (kind == 2) {
        SETLABEL(menu->stat_fields[0], 0xFAE);
        SETLABEL(menu->stat_fields[1], 0xFAF);
    } else if (kind == 3) {
        SETLABEL(menu->stat_fields[0], 0xFAE);
        SETLABEL(menu->stat_fields[1], 0xFB1);
    }
    menu->shown_player_id = menu->selected_player_id;
}
