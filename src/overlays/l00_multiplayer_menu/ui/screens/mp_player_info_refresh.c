/* PAL donor: src/pal/overlays/l00_multiplayer_menu/ui/screens/mp_player_info_refresh.c at 4e2a09e9a934ff532f731abd12de293f5320433d. */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Item Item;
typedef struct VTable {
    u8 _p0[0x20];
    void (*set_state)(Item *, s32, s32);
    u8 _p24[0xA8 - 0x24];
    s32 (*get_cursor)(Item *);
    u8 _pAC[0xE4 - 0xAC];
    void (*xE4)(Item *);
    void (*set_text)(Item *, const char *);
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
    Item *friend_list;
    u8 _pC4[0xD4 - 0xC4];
    Item *w[11];
    u8 _p100[0x240 - 0x100];
    s32 widget_id_base;
    u8 _p244[0x264 - 0x244];
    s32 x264;
    s32 player_ids[64];
    u8 _p368[0x2770 - 0x368];
    s32 selected_player_id;
    s32 x2774;
} Self;

typedef struct Who {
    s32 player_id;
} Who;

typedef struct Net {
    u8 _p0[0x34];
    Who *local_player;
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
    s32 relationship;
    u8 _p44[0x48 - 0x44];
    Rec record;
} Rank;

typedef struct Stat {
    u8 _p0[0x1C];
    s32 x1C;
} Stat;

extern Net *mp_session;
extern char mp_player_info_number_format[];
extern char mp_player_list_blank_text[];
char mp_player_info_clan_text[8] = {0};

extern s32 mp_ladder_read_stats(void *, s32, s32, s32 *);
extern Stat *mp_ladder_get_position(void *, s32, s32, s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern Rank *mp_player_lookup_find_by_id(void *, s32);
extern Rank *mp_player_lookup_account_info(void *, s32);
extern u8 *mp_clan_find_by_id(void *, s32, s32);
extern s32 libc_strlen(char *);
extern void text_from_utf8_n_mp(char *, u8 *, s32);
extern void mp_widget_set_fitted_text_unflagged(f32, char *, s32, s32, Item *);
extern const char *text_get(s32);
extern s32 mp_skill_level(f32);

#define SETTEXT(it, s) (it)->vt->set_text((it), (s))
#define SETLABEL(it, id) (it)->vt->set_text((it), func_0045E038(id))

/* Refreshes the stats and rank labels of the selected player row. */
void mp_player_info_refresh(Self *screen) {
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
    net50 = session->ladder;
    net5C = session->x5C;
    if (screen->x264 == 0) {
        return;
    }
    selected_row = screen->friend_list->vt->get_cursor(screen->friend_list);
    if (selected_row == -1) {
        return;
    }
    screen->selected_player_id = screen->player_ids[selected_row];
    if (screen->selected_player_id == screen->x2774) {
        return;
    }
    if (mp_ladder_read_stats(net50, screen->selected_player_id, 0, stats)) {
        st = mp_ladder_get_position(net50, screen->selected_player_id, 2, 0);
        if (st != 0) {
            libc_sprintf(u.text, mp_player_info_number_format, st->x1C);
        } else {
            u.text[0] = 0;
        }
        SETTEXT(screen->w[3], u.text);
        libc_sprintf(u.text, mp_player_info_number_format, stats[3]);
        SETTEXT(screen->w[6], u.text);
        libc_sprintf(u.text, mp_player_info_number_format, stats[4]);
        SETTEXT(screen->w[7], u.text);
        libc_sprintf(u.text, mp_player_info_number_format, stats[6]);
        SETTEXT(screen->w[8], u.text);
        libc_sprintf(u.text, mp_player_info_number_format, stats[7]);
        SETTEXT(screen->w[9], u.text);
        libc_sprintf(u.text, mp_player_info_number_format, 0);
        SETTEXT(screen->w[10], u.text);
        libc_sprintf(u.text, mp_player_info_number_format, stats[8]);
        SETTEXT(screen->w[5], u.text);
    }
    relationship = 0;
    r = mp_player_lookup_find_by_id(net5C, screen->selected_player_id);
    if (r != 0) {
        if (r->relationship == 0) {
            relationship = 3;
        } else if (r->relationship == 1) {
            relationship = 2;
        }
    }
    r = mp_player_lookup_account_info(net5C, screen->selected_player_id);
    if (r != 0) {
        if (relationship == 0) {
            relationship = r->relationship;
        }
        u.rec = r->record;
        p = 0;
        if (u.rec.x[9] != -1) {
            p = mp_clan_find_by_id(session->clans, screen->selected_player_id, u.rec.x[9]);
        }
        if (p != 0) {
            p += 0x20;
            text_from_utf8_n_mp(mp_player_info_clan_text, p, libc_strlen((char *)p));
            mp_widget_set_fitted_text_unflagged(0.7f, mp_player_info_clan_text, 0, screen->widget_id_base | 0x11, screen->w[2]);
        } else {
            SETLABEL(screen->w[2], 0x12C6);
        }
        v = mp_skill_level((f32)stats[2]) + 0x7570;
        if (v <= 0x7570) {
            v = 0x7571;
        }
        SETTEXT(screen->w[4], mp_player_list_blank_text);
        screen->xB8->vt->set_state(screen->xB8, 2, 0);
        screen->xB8->vt->x110(screen->xB8, v);
    }
    if (mp_session->local_player->player_id == screen->selected_player_id) {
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
    screen->x2774 = screen->selected_player_id;
}
