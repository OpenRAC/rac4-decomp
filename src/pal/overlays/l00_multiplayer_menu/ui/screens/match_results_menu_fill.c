#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Widget Widget;
typedef struct {
    u8 _p0[0x20];
    void (*set_state)(Widget *, s32, s32);
    u8 _p24[0x60 - 0x24];
    void (*set_flags)(Widget *, s32, s32);
    u8 _p64[0xE8 - 0x64];
    void (*set_text)(Widget *, char *);
    u8 _pEC[0x110 - 0xEC];
    s32 (*set_image)(Widget *, s32);
} WidgetMethods;
struct Widget {
    u8 _p0[0x58];
    WidgetMethods *vt;
};

typedef struct {
    u8 _p0[0xB0];
    Widget *items[0x60];
    s32 focused_item;
    u8 _p234[0x240 - 0x234];
    s32 gui_id_base;
    u8 _p244[0x260 - 0x244];
    char player_names[10][16];
    s32 f300[10];
    s32 place_slots[10];
} MatchResultsMenu;

typedef struct {
    u8 _p0[8];
    s32 game_mode;
    s32 fC;
    s32 duration_ms;
    s32 f14;
    s32 team_play;
    s32 winning_team;
    s32 winning_slot;
    u8 _p24[0x500 - 0x24];
    s32 slot_teams[10];
    u8 _p528[0x6A4 - 0x528];
    s16 f6A4[10];
    s16 f6B8[10];
    s16 f6CC[10];
    u8 _p6E0[0x71C - 0x6E0];
    u8 f71C[10];
    u8 _p726[0x744 - 0x726];
    u8 f744[10];
    u8 f74E[10];
    f32 f758[10];
    f32 f780[10];
} MatchResults;

typedef struct {
    char slot_names[10][16];
    u8 _pA0[0x104 - 0xA0];
    u8 slot_client_ids[10];
} MatchSetup;

typedef struct {
    u8 _p0[0x10];
    s32 local_client_id;
    u8 _p14[0x19C - 0x14];
    u8 f19C[16];
    u8 _p1AC[0x25C - 0x1AC];
    s32 f25C;
} OnlineSessionState;

typedef struct {
    char *a;
    char *b;
} Pair;

typedef struct {
    Pair p[5];
} Pairs;

extern OnlineSessionState online_session_state_pal;
extern MatchResults match_results;
extern s32 level_change_destination;
extern MatchSetup *match_setup_pal;
extern char match_results_empty_label_full[];
extern char match_results_name_format_full[];
extern char match_results_winner_format[];
extern char match_results_time_format[];
extern char match_results_row_time_format[];
extern char match_results_winner_text[];
extern char match_results_time_text[];
extern s32 D_003D3B60[10];

extern void match_results_menu_sort_players(MatchResultsMenu *);
extern void music_play_random_in_range(s32, s32, s32);
extern char *text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern char *mp_get_team_name_text(s32);
extern void func_L00_00741F60(MatchResultsMenu *, s32);
extern s32 gui_element_set_text_level_pal(s32, char *);
extern s32 gui_element_set_color_level_pal(s32, s32);
extern void gui_element_set_visible(s32, s32);
extern void *libc_memset(void *, s32, s32);
extern void match_results_menu_sum_team_scores(void);
extern s32 libc_strlen(char *);
extern s32 ui_palette_get_color(s32, s32);
extern void mp_widget_set_fitted_text_unflagged(f32, char *, s32, s32, Widget *);
extern s32 mp_player_weighted_score(MatchResults *, s32);

/* The number of a text on this screen. */
static inline s32 tag(MatchResultsMenu *self, s32 id) {
    return self->gui_id_base | id;
}

/* Fills the results screen of an online match: the music, the winner, the time, the map, the headings of the columns
 * and one row for each player in the order of the places. */
void match_results_menu_fill(MatchResultsMenu *self) {
    s32 place;
    s32 slot;
    s32 i;

    if (match_setup_pal == 0) {
        return;
    }
    match_results_menu_sort_players(self);
    place = -1;
    slot = -1;
    for (i = 0; i < 10; i++) {
        s32 id = self->place_slots[i];

        if (match_setup_pal->slot_client_ids[id] == online_session_state_pal.local_client_id) {
            slot = id;
            place = i;
            break;
        }
    }
    if (match_results.winning_team == -1 && match_results.winning_slot == -1) {
        music_play_random_in_range(0, 0, 0x400);
    } else if ((slot >= 0 && match_results.slot_teams[slot] == match_results.winning_team) || slot == match_results.winning_slot) {
        music_play_random_in_range(2, 2, 0x400);
    } else {
        music_play_random_in_range(3, 3, 0x400);
    }
    if (online_session_state_pal.f25C == 0) {
        u8 *end = &online_session_state_pal.f19C[14];

        online_session_state_pal.f19C[15] = 0;
        while (end > online_session_state_pal.f19C && *end == ' ') {
            *end-- = 0;
        }
    }
    if (match_results.winning_slot != -1) {
        libc_sprintf(match_results_winner_text, match_results_winner_format, match_setup_pal->slot_names[match_results.winning_slot], text_get(0x2CF0));
    } else if (match_results.winning_team != -1) {
        libc_sprintf(match_results_winner_text, text_get(0x1B9F), mp_get_team_name_text(match_results.winning_team));
    } else {
        libc_sprintf(match_results_winner_text, match_results_name_format_full, text_get(0x3477));
    }
    func_L00_00741F60(self, -1);
    gui_element_set_text_level_pal(tag(self, 0x70), match_results_winner_text);
    gui_element_set_visible(tag(self, 0x70), 1);
    gui_element_set_visible(tag(self, 0x36), 0);
    gui_element_set_visible(tag(self, 0x31), 0);
    gui_element_set_visible(tag(self, 0x35), 0);
    gui_element_set_visible(tag(self, 0x30), 0);
    {
        s32 ms = match_results.duration_ms;
        s32 min = ms / 60000;
        s32 sec = ms % 60000 / 1000;

        libc_sprintf(match_results_time_text, match_results_time_format, min, sec);
    }
    self->items[0]->vt->set_text(self->items[0], match_results_time_text);
    {
        s32 map = level_change_destination;

        if (map >= 50) {
            map -= 10;
        }
        if (map >= 50) {
            map = 49;
        }
        if (map < 40) {
            map = 40;
        }
        self->items[5]->vt->set_image(self->items[5], map + 7);
    }
    self->items[5]->vt->set_flags(self->items[5], 1, 1);
    {
        Pairs heads = {{{text_get(0xF37), text_get(0x2ED9)},
                        {text_get(0x38BE), text_get(0x1765)},
                        {0, 0},
                        {text_get(0x2EDA), 0},
                        {text_get(0x2EDB), 0}}};

        self->items[20]->vt->set_text(self->items[20], heads.p[match_results.game_mode].a);
        self->items[21]->vt->set_text(self->items[21], heads.p[match_results.game_mode].b);
        {
            char text[0x28];
            s32 ids[10] = {0x28, 0x27, 0x26, 0x25, 0x24, 0x23, 0x22, 0x21, 0x20, 0x1F};
            s32 row;

            libc_memset(D_003D3B60, 0, 0x28);
            if (match_results.game_mode == 3 && match_results.team_play != 0) {
                match_results_menu_sum_team_scores();
            }
            for (row = 0; row < 10; row++) {
                s32 id = self->place_slots[row];
                char *name = self->player_names[id];

                if (row < 10 && libc_strlen(name) != 0) {
                    gui_element_set_color_level_pal(tag(self, ids[row]), ui_palette_get_color(match_results.slot_teams[id], 0));
                    gui_element_set_visible(tag(self, ids[row]), 1);
                    mp_widget_set_fitted_text_unflagged(0.95f, name, 1, tag(self, ids[row]), self->items[7 + row]);
                    self->items[7 + row]->vt->set_state(self->items[7 + row], 4, 0);
                    libc_sprintf(text, "%d", match_results.f6A4[id] - match_results.f6CC[id]);
                    self->items[row * 4 + 22]->vt->set_text(self->items[row * 4 + 22], text);
                    libc_sprintf(text, "%d", match_results.f6B8[id]);
                    self->items[row * 4 + 23]->vt->set_text(self->items[row * 4 + 23], text);
                    switch (match_results.game_mode) {
                    case 0:
                        libc_sprintf(text, "%d", match_results.f71C[id]);
                        self->items[row * 4 + 24]->vt->set_text(self->items[row * 4 + 24], text);
                        libc_sprintf(text, "%d", mp_player_weighted_score(&match_results, id));
                        self->items[row * 4 + 25]->vt->set_text(self->items[row * 4 + 25], text);
                        break;
                    case 1:
                        libc_sprintf(text, "%d", match_results.f744[id]);
                        self->items[row * 4 + 24]->vt->set_text(self->items[row * 4 + 24], text);
                        libc_sprintf(text, "%d", match_results.f74E[id]);
                        self->items[row * 4 + 25]->vt->set_text(self->items[row * 4 + 25], text);
                        break;
                    case 2:
                        self->items[row * 4 + 24]->vt->set_text(self->items[row * 4 + 24], 0);
                        self->items[row * 4 + 25]->vt->set_text(self->items[row * 4 + 25], 0);
                        break;
                    case 3: {
                        s32 time = match_results.f758[id];
                        s32 min = time / 60;
                        s32 sec = time % 60;

                        if (min != 0 || sec != 0) {
                            sec += D_003D3B60[match_results.slot_teams[id]];
                            D_003D3B60[match_results.slot_teams[id]] = 0;
                        }
                        libc_sprintf(text, match_results_row_time_format, min, sec);
                        self->items[row * 4 + 24]->vt->set_text(self->items[row * 4 + 24], text);
                        self->items[row * 4 + 25]->vt->set_text(self->items[row * 4 + 25], 0);
                        break;
                    }
                    case 4: {
                        s32 time = match_results.f780[id];

                        libc_sprintf(text, match_results_row_time_format, time / 60, time % 60);
                        self->items[row * 4 + 24]->vt->set_text(self->items[row * 4 + 24], text);
                        self->items[row * 4 + 25]->vt->set_text(self->items[row * 4 + 25], 0);
                        break;
                    }
                    }
                } else {
                    if (row < 10) {
                        gui_element_set_visible(tag(self, ids[row]), 0);
                    }
                    self->items[7 + row]->vt->set_text(self->items[7 + row], match_results_empty_label_full);
                    self->items[7 + row]->vt->set_state(self->items[7 + row], 1, 0);
                }
            }
        }
    }
    self->focused_item = place + 7;
}
