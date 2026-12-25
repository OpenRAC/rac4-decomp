/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0xC];
    f32 fC;
    s16 f10, f12, f14, f16;
} Part;

typedef struct {
    u8 f0, f1;
    u8 pad2[0xE];
    Moby *f10, *f14;
    s32 f18;
    u8 f1C[1];
} Vars;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Class;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[3];
    Class *f24;
    u8 pad28[8];
    u8 f30;
    u8 pad31[3];
    u16 f34;
    u8 pad36[0x62];
    s32 f98, f9C;
    u8 padA0[0xC];
    void *fAC;
};

typedef struct {
    u8 pad0[0x2F14];
    s32 f2F14;
} Player;

typedef struct {
    s32 f0, f4;
} Pair;

extern s32 game_frame_count;
extern u8 *match_rules;
extern Player *D_00344C38[];
extern Pair team_colors[];

extern void moby_delete(Moby *);
extern Moby *func_L41_003E29F8(vu0_q, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, f32, f32, s32);
extern Moby *moby_spawn(s32, s32);
extern void func_0047B9B8(void *, void *);
extern void fill_words(void *, s32, s32);
extern void func_004E1A58(Moby *, s32);
extern void func_L00_005C07A8(Moby *, s32, s32);
extern void func_L01_005A0228(void *, void *, s32, s32, f32);
extern void func_L41_003E3210(Moby *);

/* Says whether a team is played, or stands against the only team that is. */
static __inline__ s32 team_needed(Vars *vars) {
    s32 needed = 0;
    s32 teams = 0;
    s32 last = 10;
    u8 seen[10];
    s32 i;
    Player *player;

    fill_words(seen, 0, 10);
    player = D_00344C38[0];
    for (i = 0; i < 10; player = D_00344C38[++i]) {
        if (player != NULL) {
            if (player->f2F14 == vars->f0) {
                needed = 1;
                break;
            }
            if (!seen[player->f2F14]) {
                teams++;
            }
            seen[player->f2F14] = 1;
            last = player->f2F14;
        }
    }
    if (!needed && teams < 2) {
        switch (last) {
        case 0:
            if (vars->f0 == 1) {
                needed = 1;
            }
            break;
        case 1:
            if (vars->f0 == 0) {
                needed = 1;
            }
            break;
        case 2:
            if (vars->f0 == 3) {
                needed = 1;
            }
            break;
        case 3:
            if (vars->f0 == 2) {
                needed = 1;
            }
            break;
        }
    }
    return needed;
}

/* Runs a team's base object: places it on the ground with its two parts, and removes all three when its team is not in the game. */
void func_L41_003E2C68(Moby *moby) {
    Vars *vars = moby->fAC;

    if (moby->f20 == 0) {
        vu0_q position = moby->f10;
        s32 team = vars->f0;
        s32 count = vars->f1 != 0;
        s32 had;
        f32 height;

        moby_delete(moby);
        if (match_rules[0x12] == 0) {
            return;
        }
        moby = func_L41_003E29F8(position, team, count);
        vars = moby->fAC;
        vars->f10 = NULL;
        vars->f14 = NULL;
        vars->f18 = 0;
        moby->f30 = 0xFF;
        had = moby->f98 != 0;
        moby->f98 = 0;
        moby->f9C |= 1;
        height = collision_ground_height(moby->f10, 0, 1.0f, 32.0f, 0) + 0.15f;
        moby->f10 = vu0_set_z(moby->f10, vu0_float_x(height));
        if (had) {
            moby->f98 = moby->f24->f10;
        }
        if (vars->f1) {
            vars->f10 = moby_spawn(0xE49, 0x30);
            if (vars->f10 != NULL) {
                Part *part;

                vars->f10->f10 = moby->f10;
                vars->f10->f30 = 0xFF;
                part = vars->f10->fAC;
                if (part != NULL) {
                    part->f10 = vars->f0;
                    part->f12 = vars->f0;
                    part->fC = 1.0f;
                }
            }
        }
        vars->f14 = moby_spawn(0x20BB, 0x80);
        if (vars->f14 != NULL) {
            func_0047B9B8(vars->f14, moby);
        }
        moby->f34 &= ~0x40;
        moby->f20++;
        return;
    }
    if ((game_frame_count & 0xF) == (((s32)moby >> 8) & 0xF) && !team_needed(vars)) {
        if (vars->f10 != NULL) {
            Part *part = vars->f10->fAC;

            if (part != NULL) {
                part->f16 = 1;
            }
            vars->f10->f34 |= 0x41;
            vars->f10->f34 &= ~0x1000;
            vars->f10->f98 = 0;
            func_004E1A58(vars->f10, 1);
        }
        if (vars->f14 != NULL) {
            vars->f14->f34 |= 0x41;
            vars->f14->f34 &= ~0x1000;
            vars->f14->f98 = 0;
            func_004E1A58(vars->f14, 1);
        }
        moby->f34 |= 0x41;
        moby->f34 &= ~0x1000;
        moby->f98 = 0;
        func_004E1A58(moby, 1);
        moby_delete(moby);
        return;
    }
    func_L00_005C07A8(moby, 0x13, vars->f0 == 10 ? -1 : vars->f0);
    func_L01_005A0228(moby, vars->f1C, team_colors[vars->f0].f0, team_colors[vars->f0].f4, 0.104719765f);
    func_L41_003E3210(moby);
}
