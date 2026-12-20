/* cflags: -fmove-all-movables */
/* NOTE: Decompilation of func_L00_0073DA30 (computes, sorts, and displays top-4 team scores on post-game scoreboard). */
/* Adapted from the unchanged assigned near draft, SHA-256 1091bcc37d34d065534cf2007ea490dd68d8a8096aebc8000f270078b6324570. */
#include "common.h"

typedef struct Widget Widget;
typedef struct WidgetVt {
    u8 pad0[0x28];
    void (*f28)(Widget *, char *);
    u8 pad2C[0xE8 - 0x2C];
    void (*fE8)(Widget *, char *);
} WidgetVt;
struct Widget {
    u8 pad0[0x58];
    WidgetVt *vt;
};

typedef struct Obj73DA30 {
    u8 pad0[0xB0];
    Widget *widgets[5];
    u8 padC4[0x354 - 0xC4];
    u8 is_team;
    u8 pad355[3];
    s32 mode;
    u8 pad35C[0x370 - 0x35C];
    char text[4][4];
} Obj73DA30;

typedef struct TeamEntry {
    s32 players[20];
    s32 count;
    u8 pad54[0xC];
    s32 f60;
} TeamEntry;

typedef struct PlayerEntry {
    u8 active;
    u8 pad1[0xF];
} PlayerEntry;

typedef struct GameRes {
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
} GameRes;

typedef struct ScorePair {
    s32 team;
    s32 score;
} ScorePair;

extern GameRes D_001E0D78;
extern s32 D_003D3B60[10];
extern char D_00221118[];
extern char D_00221158[];

extern void *func_0011A518(void *, s32, s32);
extern void func_L00_0073CD78(void);
extern s32 func_0011D920(char *, char *, ...);
extern char *func_L00_00620498(s32);

void func_L00_0073DA30(Obj73DA30 *self) {
    ScorePair scores[10];

    self->is_team = (D_001E0D78.is_team != 0);
    self->mode = D_001E0D78.mode;
    if ((self->mode == 0 && D_001E0D78.flagC == 0)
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
        func_0011A518(D_003D3B60, 0, 0x28);
        if (D_001E0D78.mode == 3 && D_001E0D78.is_team != 0) {
            func_L00_0073CD78();
        }
        {
            s32 t;
            for (t = 0; t < 10; t++) {
                s32 has_active = 0;
                s32 j;
                for (j = 0; j < D_001E0D78.teams[t].count; j++) {
                    s32 p = D_001E0D78.teams[t].players[j];
                    if (D_001E0D78.players[p].active != 0) {
                        if (has_active == 0) {
                            has_active = 1;
                        }
                        if (scores[t].score == -1) {
                            scores[t].score = 0;
                        }
                        if (self->mode == 0) {
                            scores[t].score = D_001E0D78.teams[t].f60;
                        } else if (self->mode == 2) {
                            scores[t].score += D_001E0D78.kills[p] - D_001E0D78.deaths[p];
                        } else if (self->mode == 3) {
                            scores[t].score += (s32)D_001E0D78.f758[p];
                        }
                    }
                }
                if (self->mode == 1 && has_active != 0) {
                    scores[t].score = D_001E0D78.ctf[t];
                }
                if (self->mode == 3 && D_001E0D78.is_team != 0) {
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
                    func_0011D920(self->text[i], D_00221158, scores[i].score);
                    self->widgets[i + 1]->vt->f28(self->widgets[i + 1], func_L00_00620498(scores[i].team));
                    self->widgets[i + 1]->vt->fE8(self->widgets[i + 1], self->text[i]);
                } else {
                    self->widgets[i + 1]->vt->f28(self->widgets[i + 1], D_00221118);
                    self->widgets[i + 1]->vt->fE8(self->widgets[i + 1], D_00221118);
                }
            }
        }
    } else {
        s32 i;
        for (i = 0; i < 4; i++) {
            self->widgets[i + 1]->vt->f28(self->widgets[i + 1], D_00221118);
            self->widgets[i + 1]->vt->fE8(self->widgets[i + 1], D_00221118);
        }
    }
}
