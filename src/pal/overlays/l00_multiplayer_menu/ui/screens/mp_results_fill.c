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
    void (*f60)(Widget *, s32, s32);
    u8 _p64[0xE8 - 0x64];
    void (*set_text)(Widget *, char *);
    u8 _pEC[0x110 - 0xEC];
    s32 (*f110)(Widget *, s32);
    u8 _p114[0x120 - 0x114];
    f32 (*f120)(Widget *);
} WidgetVtable;
struct Widget {
    u8 _p0[0x58];
    WidgetVtable *vt;
};

typedef struct {
    u8 _p0[0xB0];
    Widget *items[0x60];
    u8 _p230[0x240 - 0x230];
    s32 element_id_base;
    u8 _p244[0x260 - 0x244];
    char player_names[10][16];
    u8 _p300[0x468 - 0x300];
    s32 player_order[10];
    s32 game_mode;
    u8 _p494[4];
    s32 f498;
} MpResultsMenu;

typedef struct {
    u8 _p0[8];
    s32 game_mode;
    s32 fC;
    s32 match_time_ms;
    s32 f14;
    s32 f18;
    s32 winning_team;
    s32 winning_player;
    u8 _p24[0x410 - 0x24];
    char player_names[10][16];
    u8 _p4B0[0x500 - 0x4B0];
    s32 player_teams[10];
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
    char *a;
    char *b;
} Pair;

typedef struct {
    Pair p[5];
} Pairs;

extern MatchResults match_results;
extern char mp_results_winner_format[];
extern char mp_results_banner_format[];
extern char mp_results_time_format[];
extern char mp_results_ellipsis[];
extern char mp_results_ellipsis_reserve[];
extern char mp_results_tagged_ellipsis[];
extern char mp_results_tagged_ellipsis_reserve[];
extern char match_results_score_format[];
extern char mp_results_row_time_format[];
extern char mp_results_winner_text[];
extern char mp_results_time_text[];
extern s32 D_003D3C08[10];

extern void mp_results_sort(MpResultsMenu *);
extern void music_play_random_in_range(s32, s32, s32);
extern char *text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern char *mp_get_team_name_text(s32);
extern void func_L00_0074AE60(MpResultsMenu *, s32);
extern void mp_results_fill_team_ranking(MpResultsMenu *);
extern s32 gui_element_set_text_level_pal(s32, char *);
extern s32 gui_element_set_color_level_pal(s32, s32);
extern f32 gui_element_get_width_level_pal(s32);
extern void gui_element_set_visible(s32, s32);
extern void *libc_memset(void *, s32, s32);
extern void mp_results_sum_team_scores(void);
extern s32 libc_strlen(char *);
extern char *libc_strncpy(char *, char *, s32);
extern char *libc_strcat(char *, char *);
extern s32 ui_palette_get_color(s32, s32);
extern s32 text_fit_length_pal(char *, s32, char *, f32);
extern s32 mp_player_weighted_score(MatchResults *, s32);

/* The number of a text on this screen. */
static inline s32 tag(MpResultsMenu *self, s32 id) {
    return self->element_id_base | id;
}

/* Fills the results screen of a match: the music, the winner, the time, the headings of the columns and one row for
 * each player in the order of the places, with long names cut short. */
void mp_results_fill(MpResultsMenu *const self) {
    mp_results_sort(self);
    self->f498 = 0;
    self->game_mode = match_results.game_mode;
    if (match_results.winning_team == -1 && match_results.winning_player == -1) {
        music_play_random_in_range(0, 0, 0x400);
    } else {
        music_play_random_in_range(2, 2, 0x400);
    }
    if (match_results.winning_player != -1) {
        libc_sprintf(mp_results_winner_text, mp_results_winner_format, match_results.player_names[match_results.winning_player], text_get(0x2CF0));
    } else if (match_results.winning_team != -1) {
        libc_sprintf(mp_results_winner_text, text_get(0x1B9F), mp_get_team_name_text(match_results.winning_team));
    } else {
        libc_sprintf(mp_results_winner_text, mp_results_banner_format, text_get(0x3477));
    }
    func_L00_0074AE60(self, -1);
    gui_element_set_text_level_pal(tag(self, 0x70), mp_results_winner_text);
    gui_element_set_visible(tag(self, 0x70), 1);
    {
        s32 ms = match_results.match_time_ms;
        s32 min = ms / 60000;
        s32 sec = ms % 60000 / 1000;

        libc_sprintf(mp_results_time_text, mp_results_time_format, min, sec);
    }
    self->items[0]->vt->set_text(self->items[0], mp_results_time_text);
    mp_results_fill_team_ranking(self);
    {
        Pairs heads = {{{text_get(0xF37), text_get(0x2ED9)},
                        {text_get(0x38BE), text_get(0x1765)},
                        {0, 0},
                        {text_get(0x2EDA), 0},
                        {text_get(0x2EDB), 0}}};

        self->items[10]->vt->set_text(self->items[10], heads.p[self->game_mode].a);
        self->items[11]->vt->set_text(self->items[11], heads.p[self->game_mode].b);
        {
            char text[0x28];
            s32 ids[10] = {0x28, 0x27, 0x26, 0x25, 0x24, 0x23, 0x22, 0x21, 0x20, 0x1F};
            s32 row;

            libc_memset(D_003D3C08, 0, 0x28);
            if (match_results.game_mode == 3 && match_results.f18 != 0) {
                mp_results_sum_team_scores();
            }
            for (row = 0; row < 10; row++) {
                s32 id = self->player_order[row];
                char *name = self->player_names[id];

                if (row < 10) {
                    if (libc_strlen(name) != 0) {
                        char shown[0x50];
                        s32 length;
                        s32 width;
                        s32 fit;
                        f32 size;
                        char *dots;
                        char *wide;

                        gui_element_set_color_level_pal(tag(self, ids[row]), ui_palette_get_color(match_results.player_teams[id], 0));
                        gui_element_set_visible(tag(self, ids[row]), 1);
                        libc_memset(shown, 0, 0x50);
                        length = libc_strlen(name);
                        dots = mp_results_ellipsis;
                        wide = mp_results_ellipsis_reserve;
                        if (length >= 2 && ((u8 *)name)[length - 2] == '~' && ((u8 *)name)[length - 1] == '2') {
                            dots = mp_results_tagged_ellipsis;
                            wide = mp_results_tagged_ellipsis_reserve;
                        }
                        width = gui_element_get_width_level_pal(tag(self, ids[row])) * 512.0f;
                        size = self->items[row * 5 + 12]->vt->f120(self->items[row * 5 + 12]);
                        fit = text_fit_length_pal(name, width * 0.95f, wide, size);
                        libc_strncpy(shown, name, fit);
                        if (fit < length) {
                            libc_strcat(shown, dots);
                        }
                        self->items[row * 5 + 12]->vt->set_text(self->items[row * 5 + 12], shown);
                        libc_sprintf(text, match_results_score_format, match_results.f6A4[id] - match_results.f6CC[id]);
                        self->items[row * 5 + 13]->vt->set_text(self->items[row * 5 + 13], text);
                        libc_sprintf(text, match_results_score_format, match_results.f6B8[id]);
                        self->items[row * 5 + 14]->vt->set_text(self->items[row * 5 + 14], text);
                        switch (self->game_mode) {
                        case 0:
                            libc_sprintf(text, match_results_score_format, match_results.f71C[id]);
                            self->items[row * 5 + 15]->vt->set_text(self->items[row * 5 + 15], text);
                            libc_sprintf(text, match_results_score_format, mp_player_weighted_score(&match_results, id));
                            self->items[row * 5 + 16]->vt->set_text(self->items[row * 5 + 16], text);
                            break;
                        case 1:
                            libc_sprintf(text, match_results_score_format, match_results.f744[id]);
                            self->items[row * 5 + 15]->vt->set_text(self->items[row * 5 + 15], text);
                            libc_sprintf(text, match_results_score_format, match_results.f74E[id]);
                            self->items[row * 5 + 16]->vt->set_text(self->items[row * 5 + 16], text);
                            break;
                        case 2:
                            self->items[row * 5 + 15]->vt->set_text(self->items[row * 5 + 15], 0);
                            self->items[row * 5 + 16]->vt->set_text(self->items[row * 5 + 16], 0);
                            break;
                        case 3: {
                            s32 time = match_results.f758[id];
                            s32 min = time / 60;
                            s32 sec = time % 60;

                            if (min != 0 || sec != 0) {
                                sec += D_003D3C08[match_results.player_teams[id]];
                                D_003D3C08[match_results.player_teams[id]] = 0;
                            }
                            libc_sprintf(text, mp_results_row_time_format, min, sec);
                            self->items[row * 5 + 15]->vt->set_text(self->items[row * 5 + 15], text);
                            self->items[row * 5 + 16]->vt->set_text(self->items[row * 5 + 16], 0);
                            break;
                        }
                        case 4: {
                            s32 time = match_results.f780[id];

                            libc_sprintf(text, mp_results_row_time_format, time / 60, time % 60);
                            self->items[row * 5 + 15]->vt->set_text(self->items[row * 5 + 15], text);
                            self->items[row * 5 + 16]->vt->set_text(self->items[row * 5 + 16], 0);
                            break;
                        }
                        }
                    } else {
                        gui_element_set_visible(tag(self, ids[row]), 0);
                    }
                }
            }
        }
    }
}
