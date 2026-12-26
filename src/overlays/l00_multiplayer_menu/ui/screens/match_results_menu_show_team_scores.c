/* cflags: -fmove-all-movables */
/* NOTE: Decompilation of `match_results_menu_show_team_scores` (computes, sorts, and displays top-4 team scores on post-game scoreboard). */
/* Adapted from the unchanged assigned near draft, SHA-256 1091bcc37d34d065534cf2007ea490dd68d8a8096aebc8000f270078b6324570. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Widget Widget;
typedef struct ResultWidgetVtable {
    u8 pad0[0x28];
    void (*set_label)(Widget *, char *);
    u8 pad2C[0xE8 - 0x2C];
    void (*set_text)(Widget *, char *);
} ResultWidgetVtable;
struct Widget {
    u8 pad0[0x58];
    ResultWidgetVtable *vt;
};

typedef struct MatchResultsMenu {
    u8 pad0[0xB0];
    Widget *widgets[5];
    u8 padC4[0x354 - 0xC4];
    u8 is_team;
    u8 pad355[3];
    s32 mode;
    u8 pad35C[0x370 - 0x35C];
    char text[4][4];
} MatchResultsMenu;

typedef struct TeamResult {
    s32 players[20];
    s32 count;
    u8 pad54[0xC];
    s32 score;
} TeamResult;

typedef struct PlayerEntry {
    u8 active;
    u8 pad1[0xF];
} PlayerEntry;

typedef struct MatchResults {
    u8 pad0[8];
    s32 mode;
    s32 flagC;
    u8 pad10[8];
    s32 is_team;
    u8 pad1C[0xC];
    TeamResult teams[10];
    PlayerEntry players[0x29];
    u8 pad6A0[4];
    s16 kills[0x14];
    s16 deaths[0x46];
    f32 player_scores[0x38];
    s32 ctf[10];
} MatchResults;

typedef struct ScorePair {
    s32 team;
    s32 score;
} ScorePair;

extern MatchResults match_results;
extern s32 D_003D3B60[10];
extern char match_results_empty_label[];
extern char match_results_team_score_format[];

extern void *libc_memset(void *, s32, s32);
extern void match_results_menu_sum_team_scores(void);
extern s32 libc_sprintf(char *, char *, ...);
extern char *mp_team_name_get(s32);

/* Totals each team's score according to the game mode, sorts the teams and shows the four best
   with their scores on the results screen; clears those rows when the mode has no team scores. */
void match_results_menu_show_team_scores(MatchResultsMenu *menu) {
    ScorePair scores[10];

    menu->is_team = (match_results.is_team != 0);
    menu->mode = match_results.mode;
    if ((menu->mode == 0 && match_results.flagC == 0)
        || menu->mode == 1
        || (menu->mode == 2 && menu->is_team != 0)
        || (menu->mode == 3 && menu->is_team != 0)) {
        {
            s32 i;
            for (i = 0; i < 10; i++) {
                scores[i].team = i;
                scores[i].score = -1;
            }
        }
        libc_memset(D_003D3B60, 0, 0x28);
        if (match_results.mode == 3 && match_results.is_team != 0) {
            match_results_menu_sum_team_scores();
        }
        {
            s32 t;
            for (t = 0; t < 10; t++) {
                s32 has_active = 0;
                s32 j;
                for (j = 0; j < match_results.teams[t].count; j++) {
                    s32 p = match_results.teams[t].players[j];
                    if (match_results.players[p].active != 0) {
                        if (has_active == 0) {
                            has_active = 1;
                        }
                        if (scores[t].score == -1) {
                            scores[t].score = 0;
                        }
                        if (menu->mode == 0) {
                            scores[t].score = match_results.teams[t].score;
                        } else if (menu->mode == 2) {
                            scores[t].score += match_results.kills[p] - match_results.deaths[p];
                        } else if (menu->mode == 3) {
                            scores[t].score += (s32)match_results.player_scores[p];
                        }
                    }
                }
                if (menu->mode == 1 && has_active != 0) {
                    scores[t].score = match_results.ctf[t];
                }
                if (menu->mode == 3 && match_results.is_team != 0) {
                    scores[t].score += D_003D3B60[t];
                }
            }
        }
        {
            s32 i;
            for (i = 0; i < 9; i++) {
                s32 j;
                for (j = i + 1; j < 10; j++) {
                    if (scores[i].score < scores[j].score) {
                        s32 tmp_t = scores[i].team;
                        s32 tmp_s = scores[i].score;
                        scores[i].score = scores[j].score;
                        scores[i].team = scores[j].team;
                        scores[j].score = tmp_s;
                        scores[j].team = tmp_t;
                    }
                }
            }
        }
        {
            s32 i;
            for (i = 0; i < 4; i++) {
                if (scores[i].score != -1) {
                    libc_sprintf(menu->text[i], match_results_team_score_format, scores[i].score);
                    menu->widgets[i + 1]->vt->set_label(menu->widgets[i + 1], mp_team_name_get(scores[i].team));
                    menu->widgets[i + 1]->vt->set_text(menu->widgets[i + 1], menu->text[i]);
                } else {
                    menu->widgets[i + 1]->vt->set_label(menu->widgets[i + 1], match_results_empty_label);
                    menu->widgets[i + 1]->vt->set_text(menu->widgets[i + 1], match_results_empty_label);
                }
            }
        }
    } else {
        s32 i;
        for (i = 0; i < 4; i++) {
            menu->widgets[i + 1]->vt->set_label(menu->widgets[i + 1], match_results_empty_label);
            menu->widgets[i + 1]->vt->set_text(menu->widgets[i + 1], match_results_empty_label);
        }
    }
}
