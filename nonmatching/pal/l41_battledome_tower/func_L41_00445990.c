/* cflags: @divpad -mvu0-use-vf0-vf5 */
/* PAL near miss. MATCH, only with the dead store or dead read marked FAKEMATCH.
 * Check: python3 tools/check_func.py --version pal func_L41_00445990 nonmatching/pal/l41_battledome_tower/func_L41_00445990.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    f32 f14;
    s32 f18;
    s32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    s16 f2C;
    u8 f2E;
    u8 pad2F;
    s32 f30;
    s32 f34;
    s16 f38[4];
} Area;

typedef struct {
    u8 pad0[0x50];
    Area f50;
} Vars;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x8B];
    Vars *fAC;
} Moby;

typedef struct {
    u8 pad0[0x27B];
    u8 f27B;
} Ride;

typedef struct {
    u8 pad0[0xA0];
    vu0_q fA0;
    u8 padB0[0x408 - 0xB0];
    s16 f408;
    u8 pad40A[0x25CC - 0x40A];
    s32 f25CC;
    u8 pad25D0[0x266D - 0x25D0];
    u8 f266D;
    u8 pad266E[0x2E20 - 0x266E];
    f32 f2E20;
    u8 pad2E24[0x2EF4 - 0x2E24];
    s32 f2EF4;
    u8 pad2EF8[4];
    Ride *f2EFC;
    u8 pad2F00[0x10];
    s32 f2F10;
    s32 f2F14;
    u8 pad2F18[0x2FB4 - 0x2F18];
    s32 f2FB4;
    u8 pad2FB8[0x32];
    u8 f2FEA;
    u8 pad2FEB[0x31F0 - 0x2FEB];
} Player;

typedef struct {
    u8 pad0[0x22];
    s8 f22;
    u8 pad23[0xA];
    s8 f2D;
    s8 f2E;
} Rules;

typedef struct {
    u8 pad0[0x218];
    s32 f218;
} Game;

typedef struct {
    u8 pad0[0x64];
    s32 f64;
} Session;

extern Game D_001721E0;
extern s32 *D_0021DE2C;
extern Rules *D_0021E078;
extern Player *D_00344C38[];
extern Session D_0036D600;
extern s32 D_00398298[];
extern Player D_003A7AA0[];

extern s32 func_00453E20(void *, s32, s32);
extern s32 func_00454480(s32, s32, f32);
extern s32 func_00472DF8(void *, s32, void *);
extern void func_004E2A48(s32);
extern s32 func_004E2EF0(s32, s32, void *);
extern s32 func_00540958(void *);
extern void func_L00_005CABB0(s32, s32, s32, s32);
extern s32 func_L41_00444B68(s16);
extern s32 func_L41_00444C58(Moby *, s32);
extern void func_L41_00444CA0(Moby *, s32, s32);
extern s32 func_L41_00444D18(Moby *, s32);
extern void func_L41_00444D60(Moby *, s32, s32);
extern s32 func_L41_004458E8(void *);
extern s64 func_L41_0062A580(s32);

/* Whether at most one side is inside: by team, or by player. */
static inline s32 isLone(Rules *rules, s32 total, s32 teams) {
    if (rules->f22 != 0) {
        if (teams < 2) return 1;
        return 0;
    }
    if (total < 2) return 1;
    return 0;
}

typedef struct { u8 f; } Flag;

static inline s32 isRiding(Player *player) {
    Flag riding;

    riding.f = 0;
    if (player->f2EFC != 0 && player->f2EFC->f27B != 0) {
        riding.f = player->f25CC == 0x31;
    }
    return riding.f;
}

static inline f32 lengthSquaredXY(vu0_q v) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(v));
    return vu0_read_x(sum[0]);
}

/* Starts the sound of a slot unless it plays already, and stops the one before it. */
static inline void playSound(Moby *moby, Vars *vars, Player *player, s64 kind) {
    if (vars->f50.f38[player->f2FEA] == -1 || func_L41_00444B68(vars->f50.f38[player->f2FEA]) != (s32)kind) {
        if (vars->f50.f38[player->f2FEA] != -1) {
            func_004E2A48(vars->f50.f38[player->f2FEA]);
        }
        vars->f50.f38[player->f2FEA] = func_004E2EF0(kind, 4, moby);
    }
}

/* Notes that a player has left the area, once. */
static inline void noteAway(Moby *moby, s32 index) {
    if (func_L41_0062A580(index) > 0 && func_L41_00444D18(moby, index) == 0) {
        func_L41_00444D60(moby, index, D_001721E0.f218);
    }
}

/* Counts the players inside the area, plays their sounds and blends the colour of the area from their teams. */
void func_L41_00445990(Moby *moby) {
    s32 counts[10];
    f32 times[10];
    vu0_q offset;
    Vars *vars = moby->fAC;
    s32 total = 0;
    s32 teams = 0;
    s32 only;
    s32 i;
    s32 index;
    s32 color;
    s32 inside;
    s32 *colors;
    Player *player;
    Player **players;

    func_00453E20(counts, 0, sizeof(counts));
    func_00453E20(times, 0, sizeof(times));
    for (player = D_00344C38[0], i = 0; i < 10; i++, player = D_00344C38[i]) {
        if (player != 0 && !(player->f2E20 <= 0.0f) && player->f25CC != 0x39 && player->f25CC != 0x68
            && player->f25CC != 0x6A && player->f25CC != 0x76 && player->f25CC != 0x7A && player->f25CC != 0x7B
            && player->f25CC != 0x7E && player->f25CC != 0x7F && player->f25CC != 0x94 && player->f25CC != 0x99
            && func_00540958(player) == 0 && player->f2EF4 == 0 && !isRiding(player)
            && func_L41_004458E8(player) != 0) {
            inside = func_00472DF8(&player->fA0, vars->f50.f30, &offset) != 0;
            if (inside && vars->f50.f2E != 0 && lengthSquaredXY(offset) > 1.0f) {
                inside = 0;
            }
            if (inside && moby->f20 == 4) {
                total++;
                times[i] = 0.020000001f;
                if (counts[player->f2F14] == 0) {
                    teams++;
                }
                counts[player->f2F14]++;
            }
        }
    }
    only = isLone(D_0021E078, total, teams);
    if (D_0021E078->f2D != 0 || only) {
        players = D_00344C38;
        for (i = 0, player = players[i]; i < 10; i++, player = players[i]) {
            if (player != 0) {
                index = player->f2F10;
                if (D_0021E078->f2E != 0 && times[index] > 0.0f) {
                    if (player->f408 < 2) {
                        s32 level = D_0021E078->f2E / 25;

                        player->f408 = 2;
                        player->f2FB4 = level < 5 ? level : 4;
                    }
                }
                if (player->f266D != 0) {
                    if (times[index] > 0.0f) {
                        if (func_L41_0062A580(index) <= 0 && D_0036D600.f64 == 0
                            && func_L41_00444C58(moby, index) == 0) {
                            func_L41_00444CA0(moby, index, D_001721E0.f218);
                        }
                        playSound(moby, vars, player, 4);
                        if (!only) {
                            func_L00_005CABB0(0x29AE, 0x325, 0x5DC, 2);
                        }
                    } else {
                        noteAway(moby, index);
                        playSound(moby, vars, player, 5);
                    }
                }
            }
        }
    } else {
        Player *other;
        s32 index;

        player = D_003A7AA0;
        for (i = 0, other = player; i < *D_0021DE2C; i++, other = &player[i]) {
            index = other->f2F10;
            if (func_L41_0062A580(index) > 0 && func_L41_00444D18(moby, index) == 0) {
                func_L41_00444D60(moby, index, D_001721E0.f218);
            }
            playSound(moby, vars, other, 5);
        }
        /* FAKEMATCH: a dead store, no code: it is the base's last mention, so that cse2 keeps the base and its two copies apart. */
        other = player;
    }
    colors = D_00398298;
    color = colors[10];
    if (teams != 0 && (D_0021E078->f2D != 0 || only)) {
        s32 team;

        for (team = 0; team < 10; team++) {
            if (counts[team] > 0) {
                f32 share = 1.0f / (f32)teams;

                color = func_00454480(color, colors[team], share);
                if (teams == 1) {
                    vars->f50.f2C = team;
                }
            }
        }
    }
    vars->f50.f1C = color | 0x1F000000;
    vars->f50.f18 = func_00454480(vars->f50.f18, vars->f50.f1C, 0.05f);
}
