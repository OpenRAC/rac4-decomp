/* cflags: -mvu0-use-vf0-vf10 */
#include "common.h"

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

extern Results D_001E0DF8;
extern Counts D_00354630;
extern Session D_001721E0;
extern Player *D_003367B8[];
extern Setup *D_0021E070__pal;
extern Rules *D_0021E078;
extern s32 D_00221320;

extern void func_0011A518(void *, s32, s32);
extern void func_0011A9EC(void *, void *);
extern void func_004392C8(Pad *);
extern void func_00439550(s32, Pad *);
extern void func_00449A28(void *, void (*)(), s32);
extern void func_0045D908(void);
extern void func_0045E6A0(void);
extern void func_00490EB8(Pad *);
extern Player *func_00511CC0(s32);
extern s32 func_00513820(Player *);
extern s32 func_00540958(Player *);
extern void func_00542758();
extern s32 func_00548108(s32);
extern void func_00548100(void);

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
 * out the winning team or player by the rules in force, and hands the players who lost 150 frames of waiting. */
void func_00545A90(s32 reason, s32 arg1) {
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

    D_00354630.f8 = 2;
    D_00354630.f64 = arg1;
    D_00354630.f60 = reason;
    func_00548100();
    func_0011A518(&D_001E0DF8, 0, sizeof(D_001E0DF8));
    D_001E0DF8.f0 = 5;
    D_001E0DF8.f8 = D_0021E070__pal->f1A9;
    D_001E0DF8.f4 = D_0021E070__pal->f1AA;
    D_001E0DF8.f18 = D_0021E078->f22;
    if (D_0021E070__pal->f1A9 == 0) {
        D_001E0DF8.fC = D_0021E078->f23 != 0 || D_0021E078->fA != 0;
    }
    D_001E0DF8.f14 = reason;
    mode = D_0021E070__pal->f1A9;
    if (D_00354630.f658->f80 == 0) {
        D_001E0DF8.f7A8 = D_00354630.f658->f100;
        D_001E0DF8.f7AC = D_00354630.f658->f104;
    } else {
        D_001E0DF8.f7AC = D_00354630.f658->f100;
        D_001E0DF8.f7A8 = D_00354630.f658->f104;
    }
    if (D_00354630.f65C != 0) {
        D_001E0DF8.f24 = D_0021E078->f1A;
    }
    for (i = 0; i < 10; i++) {
        if (D_0021E070__pal != 0 && is_set(D_0021E070__pal->f0[i][0])) {
            D_001E0DF8.f810[i] = D_0021E070__pal->f174[i];
            func_0011A9EC(D_001E0DF8.f410[i], D_0021E070__pal->f0[i]);
        } else {
            D_001E0DF8.f810[i] = -1;
            D_001E0DF8.f410[i][0] = 0;
        }
        if (is_set(D_001E0DF8.f18) && is_known(mode) && D_003367B8[i] == 0 &&
            is_set(D_001721E0.f803[i][0])) {
            u32 team;

            D_001E0DF8.f810[i] = D_001721E0.f8B0[i];
            func_0011A9EC(D_001E0DF8.f410[i], D_001721E0.f803[i]);
            /* FAKEMATCH: cell is one variable for this place and for the winner's team below. Set in two blocks, it gets its register from
             * global-alloc; with a pointer of its own local-alloc gives it $v0 before the team, which the disc has in $v0. */
            cell = &D_001721E0.f8A3[i];
            team = *(const u8 *)cell;
            D_001E0DF8.f500[i] = team;
            add_member(&D_001E0DF8, team, i);
            D_001E0DF8.f4D8[i] = 1;
        }
        D_001E0DF8.f4B0[i] = 0;
        player = D_003367B8[i];
        if (player != 0) {
            if (is_set(player->f266D)) {
                D_001E0DF8.f4B0[i] = 1;
                if (player->f2F00 != 0) {
                    func_00439550(0, player->f2F00);
                    player->f2F00->f188 = 0;
                    player->f2F00->f189 = 0;
                    func_00490EB8(player->f2F00);
                }
                func_004392C8(player->f2F00);
            }
            D_001E0DF8.f500[i] = func_00513820(D_003367B8[i]);
            D_001E0DF8.f28[D_003367B8[i]->f2F14].f0[D_001E0DF8.f28[D_003367B8[i]->f2F14].f50] = i;
            D_001E0DF8.f28[D_003367B8[i]->f2F14].f50++;
        } else if (is_set((u8)D_0021E078->f32)) {
            D_001E0DF8.f500[i] = i;
        }
        for (j = 0; j < 9; j++) {
            D_001E0DF8.f528[i][j] = D_00354630.fA8[i][j];
            D_001E0DF8.f5DC[i][j] = D_00354630.f15C[i][j];
        }
        D_001E0DF8.f690[i] = D_00354630.f3C8[i];
        D_001E0DF8.f6A4[i] = D_00354630.f418[i];
        D_001E0DF8.f6B8[i] = D_00354630.f42C[i];
        D_001E0DF8.f6CC[i] = D_00354630.f440[i];
        D_001E0DF8.f6E0[i] = D_00354630.f454[i];
        D_001E0DF8.f6F4[i] = D_00354630.f468[i];
        D_001E0DF8.f708[i] = D_00354630.f47C[i];
        D_001E0DF8.f71C[i] = D_00354630.f490[i];
        D_001E0DF8.f726[i] = D_00354630.f49A[i];
        D_001E0DF8.f730[i] = D_00354630.f4A4[i];
        D_001E0DF8.f73A[i] = D_00354630.f4AE[i];
        D_001E0DF8.f744[i] = D_00354630.f4B8[i];
        D_001E0DF8.f74E[i] = D_00354630.f4C2[i];
        D_001E0DF8.f758[i] = D_00354630.f4CC[i];
        D_001E0DF8.f780[i] = D_00354630.f51C[i];
        D_001E0DF8.f838[i] = D_00354630.f64C[i];
        D_001E0DF8.f860[i] = D_00354630.f544[i];
        D_001E0DF8.f874[i] = D_00354630.f558[i];
        if (i < 10) {
            D_001E0DF8.f28[i].f60 = D_00354630.f580[i];
        }
    }
    D_001E0DF8.f10 = D_001721E0.f218 - D_00354630.f4;
    if (D_00354630.f0 != -1) {
        D_001E0DF8.f10 = D_00354630.f0 < D_001E0DF8.f10 ? D_00354630.f0 : D_001E0DF8.f10;
    }
    for (k0 = 0; k0 < 10; k0++) {
        D_001E0DF8.f7C0[k0] = func_00548108(k0);
        if (D_001E0DF8.f8 == 4 && D_003367B8[k0] != 0) {
            D_001E0DF8.f500[k0] = func_00513820(D_003367B8[k0]);
        }
    }
    switch (reason) {
    case 1:
    case 10:
        D_001E0DF8.f1C = -1;
        D_001E0DF8.f20 = -1;
        if (D_0021E078->f19 != 0 || D_0021E078->f1E != 0 || mode == 2 || mode == 4) {
            if (D_0021E078->f1E != 0) {
                s32 best = -1;
                s32 tie = 0;
                s32 alive = 0;

                for (k1 = 0; k1 < 10; k1++) {
                    s32 slot = D_0021E070__pal->f104[k1];

                    if (slot != 0xFF && D_003367B8[k1] != 0) {
                        Holds held;

                        held.on = 0;
                        if (D_003367B8[k1]->f25CC != 0x9B && D_003367B8[k1]->f2F28 != 0) {
                            held.on = D_003367B8[k1]->f2F28->f4 != 0;
                        }
                        if (held.on) {
                            alive++;
                            if (D_003367B8[k1]->f2E20 > 0.0f && !(D_003367B8[k1]->f2E20 <= 0.0f) &&
                                D_003367B8[k1]->f25CC != 0x39 &&
                                D_003367B8[k1]->f25CC != 0x68 &&
                                D_003367B8[k1]->f25CC != 0x6A &&
                                D_003367B8[k1]->f25CC != 0x76 &&
                                D_003367B8[k1]->f25CC != 0x7A &&
                                D_003367B8[k1]->f25CC != 0x7B &&
                                D_003367B8[k1]->f25CC != 0x7E &&
                                D_003367B8[k1]->f25CC != 0x7F &&
                                D_003367B8[k1]->f25CC != 0x94 &&
                                D_003367B8[k1]->f25CC != 0x99 &&
                                func_00540958(D_003367B8[k1]) == 0) {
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
                    D_001E0DF8.f20 = best;
                } else {
                    D_001E0DF8.f20 = -1;
                    if (D_00354630.f6C >= 2 && alive < 2) {
                        D_00354630.f60 = 1;
                    } else {
                        D_00354630.f60 = 8;
                    }
                }
            } else if (D_0021E078->f22 != 0 && D_0021E078->f32 == 0) {
                s32 best = -1;
                s32 best1 = -1000;
                s32 best2 = -1000;
                s32 tie = 0;

                for (ta = 0; ta < 10; ta++) {
                    s32 sum1 = 0;
                    s32 sum2 = 0;

                    for (ma = 0; ma < 10; ma++) {
                        if ((D_0021E070__pal->f104[ma] != 0xFF && D_0021E070__pal->fFA[ma] == ta) ||
                            (D_001721E0.f803[ma][0] != 0 && D_001721E0.f8A3[ma] == ta)) {
                            sum1 += D_001E0DF8.f6A4[ma] - D_001E0DF8.f6CC[ma];
                            sum2 += D_001E0DF8.f6B8[ma];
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
                    D_001E0DF8.f1C = best;
                } else {
                    D_001E0DF8.f1C = -1;
                    D_00354630.f60 = 2;
                }
            } else {
                s32 best = -1;
                s32 best1 = -1000;
                s32 tie = 0;

                for (m = 0; m < 10; m++) {
                    if (D_0021E070__pal->f104[m] != 0xFF) {
                        s32 score = D_001E0DF8.f6A4[m] - D_001E0DF8.f6CC[m];

                        if (best1 < score) {
                            best1 = score;
                            best = m;
                            tie = 0;
                        } else if (score == best1) {
                            if (D_001E0DF8.f6B8[m] < D_001E0DF8.f6B8[best]) {
                                best1 = score;
                                best = m;
                                tie = 0;
                            } else if (D_001E0DF8.f6B8[m] == D_001E0DF8.f6B8[best]) {
                                tie = 1;
                            }
                        }
                    }
                }
                if (tie == 0) {
                    if (D_0021E078->f32 == 0) {
                        D_001E0DF8.f1C = *(const s32 *)(cell = &D_001E0DF8.f500[best]);
                    }
                    D_001E0DF8.f20 = best;
                } else {
                    D_001E0DF8.f1C = -1;
                    D_001E0DF8.f20 = -1;
                    D_00354630.f60 = 2;
                }
            }
        } else if (D_0021E078->f1A != 0 || mode == 1) {
            s32 most = 0;
            s32 best = -1;
            s32 tie = 0;

            for (k2 = 0; k2 < 10; k2++) {
                if (most < D_00354630.f64C[k2]) {
                    most = D_00354630.f64C[k2];
                    best = k2;
                    tie = 0;
                } else if (D_00354630.f64C[k2] == most) {
                    best = -1;
                    tie = 1;
                }
            }
            if (tie == 0) {
                D_001E0DF8.f1C = best;
            } else {
                D_001E0DF8.f1C = -1;
                D_00354630.f60 = 5;
            }
        } else if (D_0021E078->f1B != 0 || D_0021E078->f1C != 0 || mode == 0) {
            if (D_0021E078->f1C != 0) {
                s32 most = 0;
                s32 best = -1;
                s32 tie = 0;

                for (k3 = 0; k3 < D_00354630.fC; k3++) {
                    if (most < D_00354630.f5F0[k3]) {
                        most = D_00354630.f5F0[k3];
                        best = k3;
                        tie = 0;
                    } else if (D_00354630.f5F0[k3] == most) {
                        best = -1;
                        tie = 1;
                    }
                }
                if (tie == 0) {
                    D_001E0DF8.f1C = best;
                } else {
                    D_001E0DF8.f1C = -1;
                    D_00354630.f60 = 6;
                }
            } else {
                s32 most = 0;
                s32 best = -1;
                s32 tie = 0;

                for (k4 = 0; k4 < D_00354630.fC; k4++) {
                    if (most < D_00354630.f580[k4]) {
                        most = D_00354630.f580[k4];
                        best = k4;
                        tie = 0;
                    } else if (D_00354630.f580[k4] == most) {
                        best = -1;
                        tie = 1;
                    }
                }
                if (tie == 0) {
                    D_001E0DF8.f1C = best;
                } else {
                    D_001E0DF8.f1C = -1;
                    D_00354630.f60 = 4;
                }
            }
        } else if (D_0021E078->f1D != 0 || mode == 3) {
            if (D_0021E078->f22 != 0) {
                s32 most = 0;
                s32 best = -1;
                s32 tie = 0;

                for (t = 0; t < 10; t++) {
                    s32 sum = 0;

                    for (mb = 0; mb < 10; mb++) {
                        if ((D_0021E070__pal->f104[mb] != 0xFF && D_0021E070__pal->fFA[mb] == t) ||
                            (D_001721E0.f803[mb][0] != 0 && D_001721E0.f8A3[mb] == t)) {
                            sum += (s32)D_00354630.f4F4[mb];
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
                    D_001E0DF8.f1C = best;
                } else {
                    D_001E0DF8.f1C = -1;
                    D_00354630.f60 = 7;
                }
            } else {
                s32 most = 0;
                s32 best = -1;
                s32 tie = 0;

                for (k5 = 0; k5 < 10; k5++) {
                    if (D_0021E070__pal->f104[k5] != 0xFF && D_003367B8[k5] != 0) {
                        s32 score = D_00354630.f4F4[k5];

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
                    D_001E0DF8.f20 = best;
                } else {
                    D_001E0DF8.f20 = -1;
                    D_00354630.f60 = 7;
                }
            }
        }
        D_001E0DF8.f14 = D_00354630.f60;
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
            D_001E0DF8.f1C = D_00354630.f10;
            D_001E0DF8.f20 = D_00354630.f14;
        } while (0);
        break;
    }
    func_00449A28(&D_00221320, func_00542758, func_00511CC0(0)->f2EF0);
    for (k6 = 0, last = D_003367B8[0]; k6 < 10; k6++, last = D_003367B8[k6]) {
        if (last != 0) {
            if (D_001E0DF8.f20 != -1) {
                if (last->f2F10 != D_001E0DF8.f20) {
                    last->f41E = 150;
                }
            } else if (D_001E0DF8.f1C != -1 && last->f2F14 != D_001E0DF8.f1C) {
                last->f41E = 150;
            }
        }
    }
    func_0045E6A0();
    func_0045D908();
}
