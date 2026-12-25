/* cflags: -mvu0-use-vf0-vf6 */
/* PAL near miss. BYTES 235/3796 (85 words differ).
 * Check: python3 tools/check_func.py --version pal func_00545A90 nonmatching/pal/game/func_00545A90.c --diff */
#include "common.h"
#include "pal/player_slots.h"
#include "pal/object_callback.h"

typedef struct {
    s32 members[20];
    s32 count;
    u8 pad54[0xC];
    s32 score;
} Team;

typedef struct {
    u8 pad0[0x80];
    s32 reverse;
    u8 pad84[0x7C];
    f32 value[2];
} Source;

typedef struct {
    u8 pad0[0x4];
    s32 active;
} Actor;

typedef struct {
    u8 pad0[0x41E];
    s16 timer;
    u8 pad420[0x21AC];
    s32 state;
    u8 pad25D0[0x9D];
    u8 local;
    u8 pad266E[0x7B2];
    f32 health;
    u8 pad2E24[0xCC];
    void *object;
    u8 pad2EF4[0xC];
    u8 *data;
    u8 pad2F04[0xC];
    s32 id;
    s32 team;
    u8 pad2F18[0x10];
    Actor *actor;
} Player;

typedef struct {
    u8 names[10][16];
    u8 padA0[0x5A];
    u8 teams[10];
    u8 slots[10];
    u8 pad10E[0x66];
    s32 ids[10];
    u8 pad19C[0xD];
    u8 mode;
    u8 variant;
} Settings;

typedef struct {
    u8 pad0[0xA];
    s8 fA;
    u8 padB[0xE];
    s8 f19;
    s8 f1A;
    s8 f1B;
    s8 f1C;
    s8 f1D;
    s8 f1E;
    u8 pad1F[0x3];
    s8 teams;
    s8 f23;
    u8 pad24[0xE];
    s8 individual;
} Options;

typedef struct {
    s32 limit;
    s32 start;
    s32 state;
    s32 count;
    s32 team;
    s32 player;
    u8 pad18[0x48];
    s32 reason;
    s32 detail;
    u8 pad68[0x4];
    s32 minimum;
    u8 pad70[0x38];
    s16 a[10][9];
    s16 b[10][9];
    u8 pad210[0x1B8];
    s16 f3C8[10];
    u8 pad3DC[0x3C];
    s16 f418[10];
    s16 f42C[10];
    s16 f440[10];
    s16 f454[10];
    s16 f468[10];
    s16 f47C[10];
    u8 f490[10];
    u8 f49A[10];
    u8 f4A4[10];
    u8 f4AE[10];
    u8 f4B8[10];
    u8 f4C2[10];
    f32 f4CC[10];
    f32 points[10];
    f32 f51C[10];
    s16 f544[10];
    s16 f558[10];
    u8 pad56C[0x14];
    s16 scores[10];
    u8 pad594[0x5C];
    u8 wins[10];
    u8 pad5FA[0x52];
    u8 f64C[10];
    u8 pad656[0x2];
    Source *source;
    s32 hasOptions;
} Round;

typedef struct {
    s32 kind;
    s32 variant;
    s32 mode;
    s32 custom;
    s32 duration;
    s32 reason;
    s32 teams;
    s32 team;
    s32 player;
    s32 option;
    Team groups[10];
    char names[10][16];
    s32 local[10];
    s32 absent[10];
    s32 teamOf[10];
    s16 a[10][9];
    s16 b[10][9];
    s16 f3C8[10];
    s16 f418[10];
    s16 f42C[10];
    s16 f440[10];
    s16 f454[10];
    s16 f468[10];
    s16 f47C[10];
    u8 f490[10];
    u8 f49A[10];
    u8 f4A4[10];
    u8 f4AE[10];
    u8 f4B8[10];
    u8 f4C2[10];
    f32 f4CC[10];
    f32 f51C[10];
    f32 values[2];
    u8 pad7B0[0x10];
    s32 score[10];
    u8 pad7E8[0x28];
    s32 ids[10];
    s32 f64C[10];
    s16 f544[10];
    s16 f558[10];
} Results;


typedef struct {
    u8 pad0[0x218];
    u32 time;
    u8 pad21C[0x803 - 0x21C];
    u8 slotNames[10][16];
    u8 slotTeams[10];
    u8 pad8AD[3];
    s32 slotIds[10];
} Profile;

extern Profile D_001721E0;
extern Settings *D_L00_0021E070;
extern Options *D_0021E078;
extern Round D_00354630;
extern Results D_001E0DF8;
extern PalObjectCallbackNode *D_00221320__pal;
extern void func_00548100(void);
extern void *func_0011A518(void *, s32, s32);
extern char *func_0011A9EC(char *, const char *);
extern void func_00439550(s32, const u8 *);
extern void func_00490EB8(u8 *);
extern void func_004392C8(u8 *);
extern s32 func_00513820(u8 *);
extern s32 func_00548108(s32);
extern s32 func_00540958(void *);
extern void *func_00511CC0(s32);
extern s32 func_00542758(void);
extern void func_0045DE88(void);
extern void func_0045D908(void);

#define PLAYER(i) ((Player *)D_003367B8[i])

/* The loop notes of this form align the end of the switch as on the disc. */
#define SET_WINNER(winning_team, winning_player)   \
    do {                                           \
        D_001E0DF8.team = (winning_team);          \
        D_001E0DF8.player = (winning_player);      \
    } while (0)

typedef struct {
    u8 on;
} Active;

/* Whether the player still takes part in the round. */
static inline u8 player_active(Player *p)
{
    Active active;

    active.on = 0;
    if (p->state != 0x9B && p->actor)
        active.on = p->actor->active != 0;
    return active.on;
}

/* Whether the game mode is one of the three played in teams. */
static inline s32 is_team_mode(s32 mode)
{
    return mode >= 1 && mode <= 3;
}

/* Whether every player counts as a team of their own. */
static inline u8 is_individual(void)
{
    return D_0021E078->individual;
}

/* Collect round statistics and select the winning team or player. */
void func_00545A90(s32 reason, s32 detail)
{
    s32 mode;
    Source *source;

    D_00354630.detail = detail;
    D_00354630.state = 2;
    D_00354630.reason = reason;
    func_00548100();
    func_0011A518(&D_001E0DF8, 0, sizeof(D_001E0DF8));
    D_001E0DF8.kind = 5;
    D_001E0DF8.mode = D_L00_0021E070->mode;
    D_001E0DF8.variant = D_L00_0021E070->variant;
    D_001E0DF8.teams = D_0021E078->teams;
    if (!D_L00_0021E070->mode)
        D_001E0DF8.custom = D_0021E078->f23 || D_0021E078->fA;
    D_001E0DF8.reason = reason;
    mode = D_L00_0021E070->mode;
    source = D_00354630.source;
    if (!source->reverse) {
        D_001E0DF8.values[0] = source->value[0];
        D_001E0DF8.values[1] = source->value[1];
    } else {
        D_001E0DF8.values[1] = source->value[0];
        D_001E0DF8.values[0] = source->value[1];
    }
    if (D_00354630.hasOptions)
        D_001E0DF8.option = D_0021E078->f1A;
    {
        s32 i;

        for (i = 0; i < PAL_PLAYER_SLOT_COUNT; i++) {
            s32 j;
            Player *p;

            if (D_L00_0021E070 && D_L00_0021E070->names[i][0]) {
                D_001E0DF8.ids[i] = D_L00_0021E070->ids[i];
                func_0011A9EC(D_001E0DF8.names[i], (char *)D_L00_0021E070->names[i]);
            } else {
                D_001E0DF8.ids[i] = -1;
                D_001E0DF8.names[i][0] = 0;
            }
            if (D_001E0DF8.teams && is_team_mode(mode) && !PLAYER(i) && D_001721E0.slotNames[i][0]) {
                s32 team;
                D_001E0DF8.ids[i] = D_001721E0.slotIds[i];
                func_0011A9EC(D_001E0DF8.names[i], (char *)D_001721E0.slotNames[i]);
                team = D_001721E0.slotTeams[i];
                D_001E0DF8.teamOf[i] = team;
                D_001E0DF8.groups[team].members[D_001E0DF8.groups[team].count] = i;
                D_001E0DF8.groups[team].count++;
                D_001E0DF8.absent[i] = 1;
            }
            p = PLAYER(i);
            D_001E0DF8.local[i] = 0;
            if (p) {
                if (p->local) {
                    D_001E0DF8.local[i] = 1;
                    if (p->data) {
                        func_00439550(0, p->data);
                        p->data[0x188] = 0;
                        p->data[0x189] = 0;
                        func_00490EB8(p->data);
                    }
                    func_004392C8(p->data);
                }
                D_001E0DF8.teamOf[i] = func_00513820(D_003367B8[i]);
                D_001E0DF8.groups[PLAYER(i)->team].members[D_001E0DF8.groups[PLAYER(i)->team].count] = i;
                D_001E0DF8.groups[PLAYER(i)->team].count++;
            } else if (is_individual()) {
                D_001E0DF8.teamOf[i] = i;
            }
            for (j = 0; j < 9; j++) {
                D_001E0DF8.a[i][j] = D_00354630.a[i][j];
                D_001E0DF8.b[i][j] = D_00354630.b[i][j];
            }
            D_001E0DF8.f3C8[i] = D_00354630.f3C8[i];
            D_001E0DF8.f418[i] = D_00354630.f418[i];
            D_001E0DF8.f42C[i] = D_00354630.f42C[i];
            D_001E0DF8.f440[i] = D_00354630.f440[i];
            D_001E0DF8.f454[i] = D_00354630.f454[i];
            D_001E0DF8.f468[i] = D_00354630.f468[i];
            D_001E0DF8.f47C[i] = D_00354630.f47C[i];
            D_001E0DF8.f490[i] = D_00354630.f490[i];
            D_001E0DF8.f49A[i] = D_00354630.f49A[i];
            D_001E0DF8.f4A4[i] = D_00354630.f4A4[i];
            D_001E0DF8.f4AE[i] = D_00354630.f4AE[i];
            D_001E0DF8.f4B8[i] = D_00354630.f4B8[i];
            D_001E0DF8.f4C2[i] = D_00354630.f4C2[i];
            D_001E0DF8.f4CC[i] = D_00354630.f4CC[i];
            D_001E0DF8.f51C[i] = D_00354630.f51C[i];
            D_001E0DF8.f64C[i] = D_00354630.f64C[i];
            D_001E0DF8.f544[i] = D_00354630.f544[i];
            D_001E0DF8.f558[i] = D_00354630.f558[i];
            if (i < 10)
                D_001E0DF8.groups[i].score = D_00354630.scores[i];
        }
    }
    D_001E0DF8.duration = D_001721E0.time - D_00354630.start;
    if (D_00354630.limit != -1)
        D_001E0DF8.duration = D_00354630.limit < D_001E0DF8.duration ? D_00354630.limit : D_001E0DF8.duration;
    {
        s32 i;

        for (i = 0; i < 10; i++) {
            D_001E0DF8.score[i] = func_00548108(i);
            if (D_001E0DF8.mode == 4 && PLAYER(i))
                D_001E0DF8.teamOf[i] = func_00513820(D_003367B8[i]);
        }
    }
    switch (reason) {
    case 1:
    case 10:
        D_001E0DF8.player = D_001E0DF8.team = -1;
        if (D_0021E078->f19 || D_0021E078->f1E || mode == 2 || mode == 4) {
            if (D_0021E078->f1E) {
                s32 winner = -1, tied = 0, alive = 0;
                s32 i;

                for (i = 0; i < 10; i++) {
                    if (D_L00_0021E070->slots[i] != 255 && PLAYER(i) && player_active(PLAYER(i))) {
                        Player *p = PLAYER(i);

                        alive++;
                        if (p->health > 0.0f && !(p->health <= 0.0f || p->state == 0x39 || p->state == 0x68 ||
                            p->state == 0x6A || p->state == 0x76 || p->state == 0x7A || p->state == 0x7B ||
                            p->state == 0x7E || p->state == 0x7F || p->state == 0x94 || p->state == 0x99 ||
                            func_00540958(p))) {
                            if (winner != -1) {
                                winner = -1;
                                tied = 1;
                                break;
                            }
                            winner = i;
                            tied = 0;
                        }
                    }
                }
                if (!tied)
                    D_001E0DF8.player = winner;
                else {
                    D_001E0DF8.player = -1;
                    if (D_00354630.minimum >= 2 && alive < 2)
                        D_00354630.reason = 1;
                    else
                        D_00354630.reason = 8;
                }
            } else if (D_0021E078->teams && !D_0021E078->individual) {
                s32 winner = -1, best = -1000, bestDeaths = -1000, tied = 0;
                s32 i, j, score, deaths;

                for (i = 0; i < 10; i++) {
                    deaths = score = 0;
                    for (j = 0; j < 10; j++) {
                        if ((D_L00_0021E070->slots[j] != 255 && D_L00_0021E070->teams[j] == i) ||
                            (D_001721E0.slotNames[j][0] && D_001721E0.slotTeams[j] == i)) {
                            score += D_001E0DF8.f418[j] - D_001E0DF8.f440[j];
                            deaths += D_001E0DF8.f42C[j];
                        }
                    }
                    if (score > best || (score == best && deaths < bestDeaths)) {
                        best = score;
                        bestDeaths = deaths;
                        winner = i;
                        tied = 0;
                    } else if (score == best && deaths == bestDeaths) {
                        tied = 1;
                    }
                }
                if (!tied)
                    D_001E0DF8.team = winner;
                else {
                    D_001E0DF8.team = -1;
                    D_00354630.reason = 2;
                }
            } else {
                s32 winner = -1, best = -1000, tied = 0;
                s32 i, score;

                for (i = 0; i < 10; i++) {
                    if (D_L00_0021E070->slots[i] == 255)
                        continue;
                    score = D_001E0DF8.f418[i] - D_001E0DF8.f440[i];
                    if (score > best) {
                        best = score;
                        winner = i;
                        tied = 0;
                    } else if (score == best && D_001E0DF8.f42C[i] < D_001E0DF8.f42C[winner]) {
                        best = score;
                        winner = i;
                        tied = 0;
                    } else if (score == best && D_001E0DF8.f42C[i] == D_001E0DF8.f42C[winner]) {
                        tied = 1;
                    }
                }
                if (!tied) {
                    if (!D_0021E078->individual)
                        D_001E0DF8.team = D_001E0DF8.teamOf[winner];
                    D_001E0DF8.player = winner;
                } else {
                    D_001E0DF8.player = D_001E0DF8.team = -1;
                    D_00354630.reason = 2;
                }
            }
        } else if (D_0021E078->f1A || mode == 1) {
            s32 best = 0, winner = -1, tied = 0;
            s32 i, score;

            for (i = 0; i < 10; i++) {
                score = D_00354630.f64C[i];
                if (score > best) {
                    best = score;
                    winner = i;
                    tied = 0;
                } else if (score == best) {
                    winner = -1;
                    tied = 1;
                }
            }
            if (!tied)
                D_001E0DF8.team = winner;
            else {
                D_001E0DF8.team = -1;
                D_00354630.reason = 5;
            }
        } else if (D_0021E078->f1B || D_0021E078->f1C || !mode) {
            if (D_0021E078->f1C) {
                s32 best = 0, winner = -1, tied = 0;
                s32 i, score;

                for (i = 0; i < D_00354630.count; i++) {
                    score = D_00354630.wins[i];
                    if (score > best) {
                        best = score;
                        winner = i;
                        tied = 0;
                    } else if (score == best) {
                        winner = -1;
                        tied = 1;
                    }
                }
                if (!tied)
                    D_001E0DF8.team = winner;
                else {
                    D_001E0DF8.team = -1;
                    D_00354630.reason = 6;
                }
            } else {
                s32 best = 0, winner = -1, tied = 0;
                s32 i, score;

                for (i = 0; i < D_00354630.count; i++) {
                    score = D_00354630.scores[i];
                    if (score > best) {
                        best = score;
                        winner = i;
                        tied = 0;
                    } else if (score == best) {
                        winner = -1;
                        tied = 1;
                    }
                }
                if (!tied)
                    D_001E0DF8.team = winner;
                else {
                    D_001E0DF8.team = -1;
                    D_00354630.reason = 4;
                }
            }
        } else if (D_0021E078->f1D || mode == 3) {
            if (D_0021E078->teams) {
                s32 best = 0, winner = -1, tied = 0;
                s32 i, j, score;

                for (i = 0; i < 10; i++) {
                    score = 0;
                    for (j = 0; j < 10; j++) {
                        if ((D_L00_0021E070->slots[j] != 255 && D_L00_0021E070->teams[j] == i) ||
                            (D_001721E0.slotNames[j][0] && D_001721E0.slotTeams[j] == i))
                            score += (s32)D_00354630.points[j];
                    }
                    if (score > best) {
                        best = score;
                        winner = i;
                        tied = 0;
                    } else if (score == best) {
                        winner = -1;
                        tied = 1;
                    }
                }
                if (!tied)
                    D_001E0DF8.team = winner;
                else {
                    D_001E0DF8.team = -1;
                    D_00354630.reason = 7;
                }
            } else {
                s32 best = 0, winner = -1, tied = 0;
                s32 i, score;

                for (i = 0; i < 10; i++) {
                    if (D_L00_0021E070->slots[i] == 255 || !PLAYER(i))
                        continue;
                    score = (s32)D_00354630.points[i];
                    if (score > best) {
                        best = score;
                        winner = i;
                        tied = 0;
                    } else if (score == best) {
                        winner = -1;
                        tied = 1;
                    }
                }
                if (!tied)
                    D_001E0DF8.player = winner;
                else {
                    D_001E0DF8.player = -1;
                    D_00354630.reason = 7;
                }
            }
        }
        D_001E0DF8.reason = D_00354630.reason;
        break;
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        SET_WINNER(D_00354630.team, D_00354630.player);
        break;
    }
    func_00449A28(&D_00221320__pal, (PalObjectCallback)func_00542758, ((Player *)func_00511CC0(0))->object);
    {
    s32 i;
    Player *p;

    for (i = 0, p = PLAYER(0); i < PAL_PLAYER_SLOT_COUNT; p = PLAYER(++i)) {
        if (p) {
            if (D_001E0DF8.player != -1) {
                if (p->id != D_001E0DF8.player)
                    p->timer = 150;
            } else if (D_001E0DF8.team != -1 && p->team != D_001E0DF8.team) {
                p->timer = 150;
            }
        }
    }
    }
    func_0045DE88();
    func_0045D908();
}
