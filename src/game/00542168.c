#include "common.h"

typedef struct {
    u8 pad0[0x188];
    u8 f188;
    u8 f189;
} Pad;

typedef struct {
    s32 f0;
    u32 f4;
} Link;

typedef struct {
    u8 pad0[0x25CC];
    s32 f25CC;
    u8 pad25D0[0x850];
    f32 f2E20;
    u8 pad2E24[0xCC];
    void *f2EF0;
    u8 pad2EF4[0xC];
    Pad *f2F00;
    u8 pad2F04[0x10];
    s32 f2F14;
    u8 pad2F18[0x10];
    Link *f2F28;
} Player;

/* A line of the list of the last kills. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Line;

/* What everybody has done in the match. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    Line f20[3];
    u8 pad5C[8];
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    u8 pad74[0x3A4];
    s16 f418[10];
    s16 f42C[10];
    s16 f440[10];
    u8 pad454[0x78];
    f32 f4CC[10];
    f32 f4F4[10];
    u8 pad51C[0x64];
    s16 f580[10];
    u8 pad594[0x5C];
    u8 f5F0[10];
    u8 pad5FA[0x52];
    u8 f64C[10];
} Match;

typedef struct {
    u8 f0;
    u8 pad1[15];
} Seat;

typedef struct {
    u8 pad0[0x194];
    u8 f194;
    u8 pad195[0x83];
    s32 f218;
    u8 pad21C[0x34];
    u8 f250;
    u8 pad251[7];
    s32 f258;
    u8 pad25C[0x79];
    u8 f2D5;
    u8 pad2D6[0x52D];
    Seat f803[10];
    u8 f8A3[10];
    u8 pad8AD[0xD57];
    s16 f1604;
} Game;

typedef struct {
    u8 pad0[0xFA];
    u8 fFA[10];
    u8 f104[10];
    u8 pad10E[0x9B];
    u8 f1A9;
} Setup;

typedef struct {
    u8 pad0[0xA];
    u8 fA;
    u8 padB[0xE];
    u8 f19;
    u8 f1A;
    u8 f1B;
    u8 f1C;
    u8 f1D;
    s8 f1E;
    u8 pad1F[3];
    u8 f22;
    u8 f23;
    s8 f24;
    u8 pad25[0xD];
    u8 f32;
} Rules;

typedef struct {
    u8 v;
} Flag;

typedef struct {
    char f0[0x30];
} Text;

extern s32 *D_0021DDA4;
extern s32 D_0021DDAC;
extern s32 D_0021DE80;
extern Setup *D_0021DFE8;
extern Rules *D_0021DFF0;
extern s32 D_0021EDBC;
extern s32 D_0021EDC8;
extern s32 D_0021EDD4;
extern s32 D_00222060;
extern s32 D_00221220;
extern Player *D_003367B8[];
extern Match D_00354630;
extern Game D_00172160;
extern Text D_00354C98[];
extern s32 D_00354E78[];

u8 D_00220DF8 = 0;

extern void func_0011A9EC(void *, void *);
extern void func_00438CD0(Pad *);
extern void func_00438F58(s32, Pad *);
extern void func_004493E8(void *, void (*)(void *), void *);
extern void func_00453608(void *, s32, s32);
extern void func_0045CA60(s32, s32, s32);
extern void func_0045CC28(void);
extern s32 func_0045D950(s16, s16, s32);
extern void func_00490400(Pad *);
extern Player *func_00510BE8(s32);
extern s32 func_0053F550(Player *);
extern s32 func_0053FAC8(void);
extern void func_00540B40(s32);
extern void func_00541060(void *);
extern void func_005412A0(void *);
extern void func_005419D0(void *);
extern void func_00541B68(void);
extern void func_00541E88(void);
extern void func_005420D0(void);
extern void func_00543FB0(s32);
extern void func_00546A68(void);
extern void func_00546C48(void);
extern void func_00546FA8(void);
extern void func_005471B0(void);
extern void func_00547380(void);
extern void func_00547670(void);

/* Tells whether a player is in a state in which he takes no part, alive or not. */
#define IS_OUT(player)                                                                                   \
    ((player)->f2E20 <= 0.0f || (player)->f25CC == 0x39 || (player)->f25CC == 0x68 ||                    \
     (player)->f25CC == 0x6A || (player)->f25CC == 0x76 || (player)->f25CC == 0x7A ||                    \
     (player)->f25CC == 0x7B || (player)->f25CC == 0x7E || (player)->f25CC == 0x7F ||                    \
     (player)->f25CC == 0x94 || (player)->f25CC == 0x99 || func_0053F550(player))

/* Tells whether somebody plays a player. */
static inline u8 is_present(Player *player) {
    s32 gone = 0x9B;
    Flag present;

    present.v = 0;
    if (player->f25CC != gone && player->f2F28 != NULL) {
        present.v = player->f2F28->f4 != 0;
    }
    return present.v;
}

/* A switch of the rules. */
static inline s32 is_on(s8 value) {
    return value;
}

/* Lets go of the pads of all local players. */
static inline void release_pads(void) {
    s32 i;

    for (i = 0; i < *D_0021DDA4; i++) {
        Player *player = func_00510BE8(i);

        if (player != NULL) {
            if (player->f2F00 != NULL) {
                func_00438F58(0, player->f2F00);
                player->f2F00->f188 = 0;
                player->f2F00->f189 = 0;
                func_00490400(player->f2F00);
            }
            func_00438CD0(player->f2F00);
        }
    }
}

/* Draws the list of the last kills and lets its lines grow old. */
static inline void update_lines(void) {
    if (D_00354630.f1C != 0 && D_0021DFE8 != NULL) {
        s32 i;

        func_004493E8(&D_00221220, func_00541060, NULL);
        for (i = 0; i < 3; i++) {
            if (D_00354630.f20[i].f10 != 0) {
                D_00354630.f20[i].f10--;
            } else if (D_00354630.f20[i].fC != 0) {
                if (--D_00354630.f20[i].fC == 0) {
                    D_00354630.f1C--;
                }
            }
        }
    }
}

/* Updates the match: the messages, the time, and every rule by which somebody can win it. */
void func_00542168(void) {
    if (D_00354630.f64 != 0) {
        s32 i;

        for (i = 0; i < *D_0021DDA4; i++) {
            Player *player = func_00510BE8(i);

            if (player != NULL) {
                if (player->f2F00 != NULL) {
                    func_00438F58(0, player->f2F00);
                    player->f2F00->f188 = 0;
                    player->f2F00->f189 = 0;
                    func_00490400(player->f2F00);
                }
                func_00438CD0(player->f2F00);
            }
            /* FAKEMATCH: a statement that does nothing. Its loop note stands in front of the end label of the loop, so the
             * compiler aligns that label to 8 bytes, as on the disc. */
            do { } while (0);
        }
        func_004493E8(&D_00221220, func_005412A0, func_00510BE8(0)->f2EF0);
        update_lines();
        func_00546FA8();
        func_00547670();
        if (D_00172160.f218 - D_00354630.f64 < 5000) {
            return;
        }
        if (D_0021EDBC != 0) {
            return;
        }
        if (D_00172160.f2D5 != 0) {
            if (D_00172160.f258 != 0) {
                D_0021DE80 = 1;
            } else {
                D_0021DE80 = 4;
            }
        } else {
            D_0021DE80 = 5;
        }
        func_0045CC28();
        D_0021EDC8 = 0;
        release_pads();
        D_0021DDAC = *D_0021DDA4;
         *D_0021DDA4 = 1;
        func_0045CA60(0, 1, -1);
        return;
    }
    if (D_00222060 != 0) {
        s32 i;

        for (i = 0; i < D_00222060; i++) {
            if (--D_00354E78[i] == 0) {
                D_00222060--;
                if (i < D_00222060) {
                    D_00354E78[i] = D_00354E78[D_00222060];
                    func_0011A9EC(&D_00354C98[i], &D_00354C98[D_00222060]);
                }
            }
        }
        func_004493E8(&D_00221220, func_005419D0, NULL);
    }
    D_00354630.fC = func_0053FAC8();
    if (is_on(D_0021DFF0->fA)) {
        D_00354630.f68 = D_00354630.fC;
    }
    if (D_00354630.f6C == 0 || D_00354630.f70 == 0) {
        func_005420D0();
        func_00547380();
    }
    if (D_0021DFE8 != NULL) {
        switch (D_0021DFE8->f1A9) {
            case 0:
            if (D_0021DFF0->fA == 0 && D_0021DFF0->f23 == 0) {
                func_0045D950(0x2F58, 0x639, 2);
            }
            break;
            case 1:
            func_0045D950(0x2F73, 0x654, 2);
            break;
            case 2:
            func_0045D950(0x2F77, 0x658, 2);
            break;
            case 3:
            func_0045D950(0x2F6B, 0x64C, 2);
            break;
            case 4:
            func_0045D950(0x2F6D, 0x64E, 2);
            break;
        }
    }
    if (D_00354630.f4 == -1) {
        D_00354630.f4 = D_00172160.f218;
        D_00354630.f8 = 1;
        if (D_00172160.f250) {
            func_00540B40(-1);
        }
    }
    if (D_0021EDD4 == 1 && D_00172160.f218 - D_00354630.f4 > 1000) {
        if (D_0021DFF0->f32) {
            func_00541B68();
        }
        func_00541E88();
    }
    if (D_00220DF8 || (D_00354630.f0 != -1 && D_00172160.f218 - D_00354630.f4 >= D_00354630.f0)) {
        func_00543FB0(1);
    }
    {
        s32 time = D_00172160.f218 - D_00354630.f4;

        if (D_00172160.f194 == 0 && time > 0 && time > D_00172160.f1604 * 1000) {
            func_00546A68();
        }
    }
    if (D_00172160.f250 && D_00354630.f64 == 0) {
        if (D_00172160.f258 == 0 && D_00172160.f218 > 30000) {
            if (is_on(D_0021DFF0->f22)) {
                if (D_00354630.f70 >= 2) {
                    s32 counts[10];
                    s32 teams = 0;
                    s32 last = -1;
                    s32 i;

                    func_00453608(counts, 0, sizeof(counts));
                    for (i = 0; i < 10; i++) {
                        if (D_0021DFE8->f104[i] != 0xFF && D_003367B8[i] != NULL && is_present(D_003367B8[i])) {
                            s32 team = D_003367B8[i]->f2F14;

                            if ((u32)team < 10) {
                                if (counts[team] == 0) {
                                    last = team;
                                    teams++;
                                }
                                counts[team]++;
                            }
                        }
                    }
                    if (teams == 1 && last != -1) {
                        D_00354630.f10 = last;
                        func_00543FB0(9);
                    }
                }
            } else if (D_00354630.f6C >= 2) {
                s32 players = 0;
                s32 last = -1;
                s32 i;

                for (i = 0; i < 10; i++) {
                    if (D_0021DFE8->f104[i] != 0xFF && D_003367B8[i] != NULL && is_present(D_003367B8[i])) {
                        players++;
                        last = i;
                    }
                }
                if (players == 1 && last != -1) {
                    D_00354630.f14 = last;
                    func_00543FB0(9);
                }
            }
        }
        {
            s32 tie = 0;
            s32 best = -1;
            s32 limit = D_0021DFF0->f1B * 10;
            if (limit > 0) {
                s32 i;

                for (i = 0; i < D_00354630.fC; i++) {
                    if (D_00354630.f580[i] >= limit) {
                        if (best == -1 && tie == 0) {
                            best = i;
                        } else {
                            best = -1;
                            tie = 1;
                        }
                    }
                }
                if (best != -1 || tie == 1) {
                    D_00354630.f10 = best;
                    func_00543FB0(4);
                }
            }
        }
        if (D_0021DFF0->f1A) {
            s32 tie = 0;
            s32 best = -1;
            s32 i;

            for (i = 0; i < 10; i++) {
                if (D_00354630.f64C[i] >= (u32)is_on(D_0021DFF0->f1A)) {
                    if (best == -1) {
                        if (tie == 0) {
                            best = i;
                        } else {
                            best = -1;
                            tie = 1;
                        }
                    } else {
                        best = -1;
                        tie = 1;
                    }
                }
            }
            if (best != -1 || tie == 1) {
                D_00354630.f10 = best;
                func_00543FB0(5);
            }
        }
        if (D_0021DFF0->f1C) {
            s32 best = -1;
            s32 tie = 0;
            s32 i;

            for (i = 0; i < D_00354630.fC; i++) {
                s32 most = D_00354630.f68;

                if (!(most & 1)) {
                    most--;
                    most = most > -1 ? most : 0;
                }
                if (D_00354630.f5F0[i] > most / 2) {
                    if (best == -1 && tie == 0) {
                        best = i;
                    } else {
                        best = -1;
                        tie = 1;
                    }
                }
            }
            if (best != -1 || tie == 1) {
                D_00354630.f10 = best;
                func_00543FB0(6);
            }
        }
        if (D_0021DFF0->f19) {
            s32 teams = is_on(D_0021DFF0->f22);
            s32 tie = 0;
            s32 team = -1;
            s32 best = -1;
            s32 sum;
            s32 i;

            i = 0;
            /* FAKEMATCH: a test that leaves no code, as the one below: it ends the block of i = 0, so that gcse
             * puts the load of D_0021DFE8 behind it. */
            if (teams) {
                sum = D_0021DFF0->f1A;
            }
            /* The disc reads f22 again on every pass and moves nothing out of this loop: a goto loop, which loop.c
             * does not see. The do-while gives its references their weight when registers are given out. */
            do {
next:
                if (teams && !is_on(D_0021DFF0->f32)) {
                    s32 j;

                    /* The do-while gives sum one reference more when registers are given out. */
                    do {
                        sum = 0;
                    } while (0);
                    /* FAKEMATCH: a test that leaves no code: flow drops the dead load, jump2 the branch. While insns
                     * are scheduled it ends the block of sum = 0, which so stays in front of the addresses that
                     * loop.c moves out of the loop. */
                    if (D_0021DFF0 != NULL) {
                        teams = D_0021DFE8->f1A9;
                    }

                    for (j = 0; j < 10; j++) {
                        if ((D_0021DFE8->f104[j] != 0xFF && D_0021DFE8->fFA[j] == i) ||
                            (D_00172160.f803[j].f0 && D_00172160.f8A3[j] == i)) {
                            sum += D_00354630.f418[j] - D_00354630.f440[j];
                        }
                    }
                    if (sum >= (s8)D_0021DFF0->f19) {
                        if (team == -1 && tie == 0) {
                            team = i;
                        } else {
                            team = -1;
                            tie = 1;
                        }
                    }
                } else if (D_0021DFE8->f104[i] != 0xFF) {
                    Player *player = D_003367B8[i];

                    if (player != NULL && D_00354630.f418[i] - D_00354630.f440[i] >= (s8)D_0021DFF0->f19) {
                        if (best == -1 && tie == 0) {
                            if (!is_on(D_0021DFF0->f32)) {
                                team = player->f2F14;
                            }
                            best = i;
                        } else {
                            team = -1;
                            best = -1;
                            tie = 1;
                        }
                    }
                }
                i++;
            } while (0);
            if (i < 10) {
                teams = is_on(D_0021DFF0->f22);
                goto next;
            }

            if (team != -1 || best != -1 || tie == 1) {
                D_00354630.f10 = team;
                D_00354630.f14 = best;
                func_00543FB0(2);
            }
        }
        if (D_0021DFF0->f1D) {
            f32 limit = D_0021DFF0->f1D * 30.0f;

            if (is_on(D_0021DFF0->f22)) {
                s32 tie = 0;
                s32 best = -1;
                s32 other_tie = 0;
                s32 other = -1;
                s32 i;

                for (i = 0; i < 10; i++) {
                    f32 first = 0.0f;
                    f32 second = 0.0f;
                    s32 j;

                    for (j = 0; j < 10; j++) {
                        if ((D_0021DFE8->f104[j] != 0xFF && D_0021DFE8->fFA[j] == i) ||
                            (D_00172160.f803[j].f0 && D_00172160.f8A3[j] == i)) {
                            first += D_00354630.f4CC[j];
                            second += D_00354630.f4F4[j];
                        }
                    }
                    if (first >= limit) {
                        if (best == -1 && tie == 0) {
                            best = i;
                        } else {
                            best = -1;
                            tie = 1;
                        }
                    }
                    if (second >= limit) {
                        if (other == -1 && other_tie == 0) {
                            other = i;
                        } else {
                            other = -1;
                            other_tie = 1;
                        }
                    }
                }
                if ((best != -1 && other_tie == 0) || tie == 1) {
                    D_00354630.f10 = best;
                    func_00543FB0(7);
                }
            } else {
                s32 tie = 0;
                s32 team = -1;
                s32 best = -1;
                s32 other_tie = 0;
                s32 other = -1;
                s32 i;

                for (i = 0; i < 10; i++) {
                    if (D_0021DFE8->f104[i] != 0xFF && D_003367B8[i] != NULL) {
                        if (D_00354630.f4CC[i] >= limit) {
                            if (best == -1 && tie == 0) {
                                team = D_003367B8[i]->f2F14;
                                best = i;
                            } else {
                                team = -1;
                                best = -1;
                                tie = 1;
                            }
                        }
                        if (D_00354630.f4F4[i] >= limit) {
                            if (other == -1 && other_tie == 0) {
                                other = i;
                            } else {
                                other = -1;
                                other_tie = 1;
                            }
                        }
                    }
                }
                if ((best != -1 && other_tie == 0) || tie == 1) {
                    D_00354630.f10 = team;
                    D_00354630.f14 = best;
                    func_00543FB0(7);
                }
            }
        }
        if (D_0021DFF0->f1E || D_0021DFF0->f24 < 0) {
            s32 team = -1;
            s32 last = -1;
            s32 alive = 0;
            s32 total = 0;
            s32 teams = 0;
            s32 i;

            for (i = 0; i < 10; i++) {
                s32 nobody = 0xFF;

                if (D_0021DFE8->f104[i] != nobody && D_003367B8[i] != NULL && is_present(D_003367B8[i])) {
                    Player *player = D_003367B8[i];
                    total++;
                    if (player->f2E20 > 0.0f && !IS_OUT(player)) {
                        last = i;
                        alive++;
                        if (team == -1) {
                            teams++;
                            team = D_003367B8[i]->f2F14;
                        } else if (team != D_003367B8[i]->f2F14) {
                            teams++;
                        } else {
                            last = -1;
                        }
                    }
                }
            }
            if (is_on(D_0021DFF0->f22) && teams < 2) {
                if ((D_00354630.f70 >= 2 || teams == 0) && (D_00354630.f6C < 2 || total >= 2)) {
                    D_00354630.f10 = team;
                    func_00543FB0(8);
                }
            } else if (!D_0021DFF0->f22 && alive < 2) {
                if ((D_00354630.f6C >= 2 || alive == 0) && (D_00354630.f6C < 2 || total >= 2)) {
                    D_00354630.f14 = last;
                    func_00543FB0(8);
                }
            }
        }
    }
    update_lines();
    func_00547670();
    func_00546C48();
    func_00546FA8();
    func_005471B0();
}
