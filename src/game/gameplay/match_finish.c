/* cflags: -mvu0-use-vf0-vf10 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

/* The rules of the running match. */
typedef struct {
    u8 pad0[0xA];
    s8 fA;
    u8 padB[0xE];
    s8 f19;
    s8 f1A; /* score by kills */
    s8 f1B;
    u8 f1C;
    s8 f1D;
    s8 f1E; /* the last one alive wins */
    u8 pad1F[3];
    s8 f22; /* teams */
    s8 f23;
    u8 pad24[0xE];
    s8 f32;
} Rules;

/* Who takes part in the match. */
typedef struct {
    u8 f0[10][16];
    u8 padA0[0x5A];
    u8 fFA[10];  /* team */
    u8 f104[10]; /* slot, 0xFF if there is none */
    u8 pad10E[0x66];
    s32 f174[10];
    u8 pad19C[0xD];
    u8 f1A9; /* mode */
    u8 f1AA; /* level */
} Setup;

typedef struct {
    u8 pad0[0x80];
    s32 f80;
    u8 pad84[0x7C];
    f32 f100;
    f32 f104;
} Totals;

/* The counters of the running match. */
typedef struct {
    s32 f0; /* time limit, -1 for none */
    s32 f4; /* when it began */
    s32 f8; /* state */
    s32 fC;
    s32 f10;
    s32 f14;
    u8 pad18[0x48];
    s32 f60; /* why it ended */
    s32 f64;
    u8 pad68[4];
    s32 f6C;
    u8 pad70[0x38];
    s16 fA8[10][9];
    s16 f15C[10][9];
    u8 pad210[0x1B8];
    s16 f3C8[40];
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
    f32 f4F4[10];
    f32 f51C[10];
    s16 f544[10];
    s16 f558[10];
    u8 pad56C[0x14];
    s16 f580[10];
    u8 pad594[0x5C];
    u8 f5F0[10];
    u8 pad5FA[0x52];
    u8 f64C[10];
    u8 pad656[2];
    Totals *f658;
    s32 f65C;
} Counts;

typedef struct {
    s32 f0[20];
    s32 f50;
    u8 pad54[0xC];
    s32 f60;
} Team;

/* What the result screens show. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C; /* the winning team, or -1 */
    s32 f20; /* the winning player, or -1 */
    s32 f24;
    Team f28[10];
    u8 f410[10][16];
    s32 f4B0[10];
    s32 f4D8[10];
    s32 f500[10];
    s16 f528[10][9];
    s16 f5DC[10][9];
    s16 f690[10];
    s16 f6A4[10];
    s16 f6B8[10];
    s16 f6CC[10];
    s16 f6E0[10];
    s16 f6F4[10];
    s16 f708[10];
    u8 f71C[10];
    u8 f726[10];
    u8 f730[10];
    u8 f73A[10];
    u8 f744[10];
    u8 f74E[10];
    f32 f758[10];
    f32 f780[10];
    f32 f7A8;
    f32 f7AC;
    u8 pad7B0[0x10];
    s32 f7C0[10];
    u8 pad7E8[0x28];
    s32 f810[10];
    s32 f838[10];
    s16 f860[10];
    s16 f874[10];
} Results;

typedef struct {
    u8 pad0[0x188];
    u8 f188;
    u8 f189;
} Pad;

typedef struct {
    s32 f0;
    s32 f4;
} Holder;

typedef struct {
    u8 pad0[0x41E];
    s16 f41E;
    u8 pad420[0x21AC];
    s32 f25CC; /* state */
    u8 pad25D0[0x9D];
    u8 f266D;
    u8 pad266E[0x7B2];
    f32 f2E20; /* health */
    u8 pad2E24[0xCC];
    s32 f2EF0;
    u8 pad2EF4[0xC];
    Pad *f2F00;
    u8 pad2F04[0xC];
    s32 f2F10; /* slot */
    s32 f2F14; /* team */
    u8 pad2F18[0x10];
    Holder *f2F28;
} Player;

/* The slots that computer players took over. */
typedef struct {
    u8 pad0[0x218];
    s32 f218;
    u8 pad21C[0x5E7];
    u8 f803[10][16];
    u8 f8A3[10];
    u8 pad8AD[3];
    s32 f8B0[10];
} Session;

extern Results match_results;
extern Counts match_stats;
extern Session online_session_state;
extern Player *hero_list[];
extern Setup *match_setup;
extern Rules *match_rules;
extern s32 D_00221220;

extern void libc_memset(void *, s32, s32);
extern void libc_strcpy(void *, void *);
extern void func_00438CD0(Pad *);
extern void func_00438F58(s32, Pad *);
extern void callback_list_append(void *, void (*)(), s32);
extern void func_0045D108(void);
extern void func_0045DE88(void);
extern void pad_update(Pad *);
extern Player *local_hero_get(s32);
extern s32 func_00512748(Player *);
extern s32 func_0053F550(Player *);
extern void match_result_banner_draw();
extern s32 match_get_player_score(s32);
extern void func_00546BB8(void);

static inline s32 is_known(u32 mode) {
    return mode == 1 || mode == 2 || mode == 3;
}

/* Whether a player holds something. */
typedef struct {
    u8 on;
} Holds;

static inline u8 is_set(s32 value) {
    s32 on = value != 0;

    return (u8)on;
}

/* Adds a player to a team's list. */
static __inline__ void add_member(Results *results, s32 team, s32 slot) {
    results->f28[team].f0[results->f28[team].f50] = slot;
    results->f28[team].f50++;
}

/* Ends the match for the given reason: fills the table of the result screens from the counters of the match, works
 * out the winning team or player by the rules in force, and hands the players who lost 180 frames of waiting. */
void match_finish(s32 reason, s32 end_time) {
    const void *cell;
    s32 ta;
    s32 ma;
    s32 mb;
    s32 i;
    s32 j;
    s32 k0;
    s32 k1;
    s32 k2;
    s32 k3;
    s32 k4;
    s32 k5;
    s32 k6;
    s32 m;
    s32 t;
    u32 mode;
    Player *player;
    Player *last;

    match_stats.f8 = 2;
    match_stats.f64 = end_time;
    match_stats.f60 = reason;
    func_00546BB8();
    libc_memset(&match_results, 0, sizeof(match_results));
    match_results.f0 = 5;
    match_results.f8 = match_setup->f1A9;
    match_results.f4 = match_setup->f1AA;
    match_results.f18 = match_rules->f22;
    if (match_setup->f1A9 == 0) {
        match_results.fC = match_rules->f23 != 0 || match_rules->fA != 0;
    }
    match_results.f14 = reason;
    mode = match_setup->f1A9;
    if (match_stats.f658->f80 == 0) {
        match_results.f7A8 = match_stats.f658->f100;
        match_results.f7AC = match_stats.f658->f104;
    } else {
        match_results.f7AC = match_stats.f658->f100;
        match_results.f7A8 = match_stats.f658->f104;
    }
    if (match_stats.f65C != 0) {
        match_results.f24 = match_rules->f1A;
    }
    for (i = 0; i < 10; i++) {
        if (match_setup != 0 && is_set(match_setup->f0[i][0])) {
            match_results.f810[i] = match_setup->f174[i];
            libc_strcpy(match_results.f410[i], match_setup->f0[i]);
        } else {
            match_results.f810[i] = -1;
            match_results.f410[i][0] = 0;
        }
        if (is_set(match_results.f18) && is_known(mode) && hero_list[i] == 0 &&
            is_set(online_session_state.f803[i][0])) {
            u32 team;

            match_results.f810[i] = online_session_state.f8B0[i];
            libc_strcpy(match_results.f410[i], online_session_state.f803[i]);
            /* FAKEMATCH: cell is one variable for this place and for the winner's team below. Set in two blocks, it gets its register from
             * global-alloc; with a pointer of its own local-alloc gives it $v0 before the team, which the disc has in $v0. */
            cell = &online_session_state.f8A3[i];
            team = *(const u8 *)cell;
            match_results.f500[i] = team;
            add_member(&match_results, team, i);
            match_results.f4D8[i] = 1;
        }
        match_results.f4B0[i] = 0;
        player = hero_list[i];
        if (player != 0) {
            if (is_set(player->f266D)) {
                match_results.f4B0[i] = 1;
                if (player->f2F00 != 0) {
                    func_00438F58(0, player->f2F00);
                    player->f2F00->f188 = 0;
                    player->f2F00->f189 = 0;
                    pad_update(player->f2F00);
                }
                func_00438CD0(player->f2F00);
            }
            match_results.f500[i] = func_00512748(hero_list[i]);
            match_results.f28[hero_list[i]->f2F14].f0[match_results.f28[hero_list[i]->f2F14].f50] = i;
            match_results.f28[hero_list[i]->f2F14].f50++;
        } else if (is_set((u8)match_rules->f32)) {
            match_results.f500[i] = i;
        }
        for (j = 0; j < 9; j++) {
            match_results.f528[i][j] = match_stats.fA8[i][j];
            match_results.f5DC[i][j] = match_stats.f15C[i][j];
        }
        match_results.f690[i] = match_stats.f3C8[i];
        match_results.f6A4[i] = match_stats.f418[i];
        match_results.f6B8[i] = match_stats.f42C[i];
        match_results.f6CC[i] = match_stats.f440[i];
        match_results.f6E0[i] = match_stats.f454[i];
        match_results.f6F4[i] = match_stats.f468[i];
        match_results.f708[i] = match_stats.f47C[i];
        match_results.f71C[i] = match_stats.f490[i];
        match_results.f726[i] = match_stats.f49A[i];
        match_results.f730[i] = match_stats.f4A4[i];
        match_results.f73A[i] = match_stats.f4AE[i];
        match_results.f744[i] = match_stats.f4B8[i];
        match_results.f74E[i] = match_stats.f4C2[i];
        match_results.f758[i] = match_stats.f4CC[i];
        match_results.f780[i] = match_stats.f51C[i];
        match_results.f838[i] = match_stats.f64C[i];
        match_results.f860[i] = match_stats.f544[i];
        match_results.f874[i] = match_stats.f558[i];
        if (i < 10) {
            match_results.f28[i].f60 = match_stats.f580[i];
        }
    }
    match_results.f10 = online_session_state.f218 - match_stats.f4;
    if (match_stats.f0 != -1) {
        match_results.f10 = match_stats.f0 < match_results.f10 ? match_stats.f0 : match_results.f10;
    }
    for (k0 = 0; k0 < 10; k0++) {
        match_results.f7C0[k0] = match_get_player_score(k0);
        if (match_results.f8 == 4 && hero_list[k0] != 0) {
            match_results.f500[k0] = func_00512748(hero_list[k0]);
        }
    }
    switch (reason) {
    case 1:
    case 10:
        match_results.f1C = -1;
        match_results.f20 = -1;
        if (match_rules->f19 != 0 || match_rules->f1E != 0 || mode == 2 || mode == 4) {
            if (match_rules->f1E != 0) {
                s32 best = -1;
                s32 tie = 0;
                s32 alive = 0;

                for (k1 = 0; k1 < 10; k1++) {
                    s32 slot = match_setup->f104[k1];

                    if (slot != 0xFF && hero_list[k1] != 0) {
                        Holds held;

                        held.on = 0;
                        if (hero_list[k1]->f25CC != 0x9B && hero_list[k1]->f2F28 != 0) {
                            held.on = hero_list[k1]->f2F28->f4 != 0;
                        }
                        if (held.on) {
                            alive++;
                            if (hero_list[k1]->f2E20 > 0.0f && !(hero_list[k1]->f2E20 <= 0.0f) &&
                                hero_list[k1]->f25CC != 0x39 &&
                                hero_list[k1]->f25CC != 0x68 &&
                                hero_list[k1]->f25CC != 0x6A &&
                                hero_list[k1]->f25CC != 0x76 &&
                                hero_list[k1]->f25CC != 0x7A &&
                                hero_list[k1]->f25CC != 0x7B &&
                                hero_list[k1]->f25CC != 0x7E &&
                                hero_list[k1]->f25CC != 0x7F &&
                                hero_list[k1]->f25CC != 0x94 &&
                                hero_list[k1]->f25CC != 0x99 &&
                                func_0053F550(hero_list[k1]) == 0) {
                                if (best != -1) {
                                    best = -1;
                                    tie = 1;
                                    break;
                                }
                                best = k1;
                                tie = 0;
                            }
                        }
                    }
                }
                if (tie == 0) {
                    match_results.f20 = best;
                } else {
                    match_results.f20 = -1;
                    if (match_stats.f6C >= 2 && alive < 2) {
                        match_stats.f60 = 1;
                    } else {
                        match_stats.f60 = 8;
                    }
                }
            } else if (match_rules->f22 != 0 && match_rules->f32 == 0) {
                s32 best = -1;
                s32 best1 = -1000;
                s32 best2 = -1000;
                s32 tie = 0;

                for (ta = 0; ta < 10; ta++) {
                    s32 sum1 = 0;
                    s32 sum2 = 0;

                    for (ma = 0; ma < 10; ma++) {
                        if ((match_setup->f104[ma] != 0xFF && match_setup->fFA[ma] == ta) ||
                            (online_session_state.f803[ma][0] != 0 && online_session_state.f8A3[ma] == ta)) {
                            sum1 += match_results.f6A4[ma] - match_results.f6CC[ma];
                            sum2 += match_results.f6B8[ma];
                        }
                    }
                    if (best1 < sum1 || (sum1 == best1 && sum2 < best2)) {
                        best1 = sum1;
                        best2 = sum2;
                        best = ta;
                        tie = 0;
                    } else if (sum1 == best1 && sum2 == best2) {
                        tie = 1;
                    }
                }
                if (tie == 0) {
                    match_results.f1C = best;
                } else {
                    match_results.f1C = -1;
                    match_stats.f60 = 2;
                }
            } else {
                s32 best = -1;
                s32 best1 = -1000;
                s32 tie = 0;

                for (m = 0; m < 10; m++) {
                    if (match_setup->f104[m] != 0xFF) {
                        s32 score = match_results.f6A4[m] - match_results.f6CC[m];

                        if (best1 < score) {
                            best1 = score;
                            best = m;
                            tie = 0;
                        } else if (score == best1) {
                            if (match_results.f6B8[m] < match_results.f6B8[best]) {
                                best1 = score;
                                best = m;
                                tie = 0;
                            } else if (match_results.f6B8[m] == match_results.f6B8[best]) {
                                tie = 1;
                            }
                        }
                    }
                }
                if (tie == 0) {
                    if (match_rules->f32 == 0) {
                        match_results.f1C = *(const s32 *)(cell = &match_results.f500[best]);
                    }
                    match_results.f20 = best;
                } else {
                    match_results.f1C = -1;
                    match_results.f20 = -1;
                    match_stats.f60 = 2;
                }
            }
        } else if (match_rules->f1A != 0 || mode == 1) {
            s32 most = 0;
            s32 best = -1;
            s32 tie = 0;

            for (k2 = 0; k2 < 10; k2++) {
                if (most < match_stats.f64C[k2]) {
                    most = match_stats.f64C[k2];
                    best = k2;
                    tie = 0;
                } else if (match_stats.f64C[k2] == most) {
                    best = -1;
                    tie = 1;
                }
            }
            if (tie == 0) {
                match_results.f1C = best;
            } else {
                match_results.f1C = -1;
                match_stats.f60 = 5;
            }
        } else if (match_rules->f1B != 0 || match_rules->f1C != 0 || mode == 0) {
            if (match_rules->f1C != 0) {
                s32 most = 0;
                s32 best = -1;
                s32 tie = 0;

                for (k3 = 0; k3 < match_stats.fC; k3++) {
                    if (most < match_stats.f5F0[k3]) {
                        most = match_stats.f5F0[k3];
                        best = k3;
                        tie = 0;
                    } else if (match_stats.f5F0[k3] == most) {
                        best = -1;
                        tie = 1;
                    }
                }
                if (tie == 0) {
                    match_results.f1C = best;
                } else {
                    match_results.f1C = -1;
                    match_stats.f60 = 6;
                }
            } else {
                s32 most = 0;
                s32 best = -1;
                s32 tie = 0;

                for (k4 = 0; k4 < match_stats.fC; k4++) {
                    if (most < match_stats.f580[k4]) {
                        most = match_stats.f580[k4];
                        best = k4;
                        tie = 0;
                    } else if (match_stats.f580[k4] == most) {
                        best = -1;
                        tie = 1;
                    }
                }
                if (tie == 0) {
                    match_results.f1C = best;
                } else {
                    match_results.f1C = -1;
                    match_stats.f60 = 4;
                }
            }
        } else if (match_rules->f1D != 0 || mode == 3) {
            if (match_rules->f22 != 0) {
                s32 most = 0;
                s32 best = -1;
                s32 tie = 0;

                for (t = 0; t < 10; t++) {
                    s32 sum = 0;

                    for (mb = 0; mb < 10; mb++) {
                        if ((match_setup->f104[mb] != 0xFF && match_setup->fFA[mb] == t) ||
                            (online_session_state.f803[mb][0] != 0 && online_session_state.f8A3[mb] == t)) {
                            sum += (s32)match_stats.f4F4[mb];
                        }
                    }
                    if (most < sum) {
                        most = sum;
                        best = t;
                        tie = 0;
                    } else if (sum == most) {
                        best = -1;
                        tie = 1;
                    }
                }
                if (tie == 0) {
                    match_results.f1C = best;
                } else {
                    match_results.f1C = -1;
                    match_stats.f60 = 7;
                }
            } else {
                s32 most = 0;
                s32 best = -1;
                s32 tie = 0;

                for (k5 = 0; k5 < 10; k5++) {
                    if (match_setup->f104[k5] != 0xFF && hero_list[k5] != 0) {
                        s32 score = match_stats.f4F4[k5];

                        if (most < score) {
                            most = score;
                            best = k5;
                            tie = 0;
                        } else if (score == most) {
                            best = -1;
                            tie = 1;
                        }
                    }
                }
                if (tie == 0) {
                    match_results.f20 = best;
                } else {
                    match_results.f20 = -1;
                    match_stats.f60 = 7;
                }
            }
        }
        match_results.f14 = match_stats.f60;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        do {
            match_results.f1C = match_stats.f10;
            match_results.f20 = match_stats.f14;
        } while (0);
        break;
    }
    callback_list_append(&D_00221220, match_result_banner_draw, local_hero_get(0)->f2EF0);
    for (k6 = 0, last = hero_list[0]; k6 < 10; k6++, last = hero_list[k6]) {
        if (last != 0) {
            if (match_results.f20 != -1) {
                if (last->f2F10 != match_results.f20) {
                    last->f41E = 180;
                }
            } else if (match_results.f1C != -1 && last->f2F14 != match_results.f1C) {
                last->f41E = 180;
            }
        }
    }
    func_0045DE88();
    func_0045D108();
}
