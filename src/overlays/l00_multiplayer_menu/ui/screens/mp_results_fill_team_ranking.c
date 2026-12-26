/* cflags: -fmove-all-movables */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Widget Widget;
typedef struct WidgetVtable {
    u8 pad0[0x28];
    void (*f28)(Widget *, char *);
    u8 pad2C[0xE8 - 0x2C];
    void (*fE8)(Widget *, char *);
} WidgetVtable;
struct Widget {
    u8 pad0[0x58];
    WidgetVtable *vt;
};

typedef struct MpResultsMenu {
    u8 pad0[0xB0];
    Widget *widgets[5];
    u8 padC4[0x490 - 0xC4];
    s32 mode;
    u8 is_team;
    u8 pad495[0x4B1 - 0x495];
    char text[4][4];
} MpResultsMenu;

typedef struct TeamEntry {
    s32 players[20];
    s32 count;
    u8 pad54[0xC];
    s32 score;
} TeamEntry;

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
    TeamEntry teams[10];
    PlayerEntry players[0x29];
    u8 pad6A0[4];
    s16 kills[0x14];
    s16 deaths[0x46];
    f32 f758[0x38];
    s32 ctf[10];
} MatchResults;

typedef struct ScorePair {
    s32 team;
    s32 score;
} ScorePair;

extern MatchResults match_results;
extern s32 D_003D3C08[10];
extern char mp_results_blank_text[];
extern char match_results_score_format[];

extern void *libc_memset(void *, s32, s32);
extern void mp_results_sum_team_scores(void);
extern s32 libc_sprintf(char *, char *, ...);
extern char *mp_team_name_get(s32);

/* Ranks the ten teams by their score for the current game mode and writes the top four names and scores into the scoreboard widgets. */
void mp_results_fill_team_ranking(MpResultsMenu *self) {
    ScorePair scores[10];

    self->is_team = (match_results.is_team != 0);
    if ((self->mode == 0 && match_results.flagC == 0)
        || self->mode == 1
        || (self->mode == 2 && self->is_team != 0)
        || (self->mode == 3 && self->is_team != 0)) {
        {
            s32 i;
            for (i = 0; i < 10; i++) {
                scores[i].team = i;
                scores[i].score = -1;
            }
        }
        libc_memset(D_003D3C08, 0, 0x28);
        if (match_results.mode == 3 && match_results.is_team != 0) {
            mp_results_sum_team_scores();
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
                        if (self->mode == 0) {
                            scores[t].score = match_results.teams[t].score;
                        } else if (self->mode == 2) {
                            scores[t].score += match_results.kills[p] - match_results.deaths[p];
                        } else if (self->mode == 3) {
                            scores[t].score += (s32)match_results.f758[p];
                        }
                    }
                }
                if (self->mode == 1 && has_active != 0) {
                    scores[t].score = match_results.ctf[t];
                }
                if (self->mode == 3 && match_results.is_team != 0) {
                    scores[t].score += D_003D3C08[t];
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
                    libc_sprintf(self->text[i], match_results_score_format, scores[i].score);
                    self->widgets[i + 1]->vt->f28(self->widgets[i + 1], mp_team_name_get(scores[i].team));
                    self->widgets[i + 1]->vt->fE8(self->widgets[i + 1], self->text[i]);
                } else {
                    self->widgets[i + 1]->vt->f28(self->widgets[i + 1], mp_results_blank_text);
                    self->widgets[i + 1]->vt->fE8(self->widgets[i + 1], mp_results_blank_text);
                }
            }
        }
    } else {
        s32 i;
        for (i = 0; i < 4; i++) {
            self->widgets[i + 1]->vt->f28(self->widgets[i + 1], mp_results_blank_text);
            self->widgets[i + 1]->vt->fE8(self->widgets[i + 1], mp_results_blank_text);
        }
    }
}
