#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad0[0x34];
    u16 mode_flags;
    u8 pad36[0xAC - 0x36];
    struct Vars *vars;
} Moby;

typedef struct Vars {
    f32 progress;
    s32 team_index;
    s32 other_team;
    u8 padC[4];
    s32 owner;
    u8 pad14[0x18];
    s32 f2C;
    u8 pad30[4];
    s32 f34;
    u8 pad38[0x18];
    s32 f50;
} Vars;

typedef struct Target {
    u8 pad0[0x27B];
    u8 f27B;
} Target;

typedef struct Player Player;
typedef struct PlayerClass {
    u8 pad0[0x3C];
    void (*set_state)(Player *, s32, s32, s32, s32);
} PlayerClass;

struct Player {
    u8 pad0[0x14];
    PlayerClass *cls;
    u8 pad18[0x25CC - 0x18];
    s32 state;
    u8 pad25D0[0x266D - 0x25D0];
    u8 is_local;
    u8 pad266E[0x2EF0 - 0x266E];
    Moby *moby;
    u8 pad2EF4[8];
    Target *target;
};

extern Player *hero_pointers[];
extern s32 multiplayer_match_mode;
extern void moby_set_state(Moby *, s32, s32);
extern void crank_event_send_progress(f32, Moby *, s32, s32, s32, s32, s32);

typedef struct {
    u8 on;
} Flag;

/* 1 while the player sits in a vehicle that is in use and is in its seated state. */
static __inline__ u8 in_vehicle_state(Player *player) {
    Flag result;

    if (player->target != NULL) {
        result.on = 0;
        if (player->target->f27B != 0) {
            result.on = player->state == 0x31;
        }
    } else {
        result.on = 0;
    }
    return result.on;
}

/* Releases the player gripping the crank: clears its flag, puts it back in its normal state unless it
   is in a vehicle, sends the crank back to state 1 and, with announce set on a local player, sends the
   progress events. */
void crank_release_player(Moby *crank, s32 announce) {
    Vars *vars = crank->vars;
    Player *player = NULL;

    if (vars->owner >= 0) {
        player = hero_pointers[vars->owner];
    }
    if (player != NULL) {
        player->moby->mode_flags &= 0x7FFF;
        if (!in_vehicle_state(player)) {
            player->cls->set_state(player, 0, 1, 0, 1);
        }
        moby_set_state(crank, 1, -1);
        if (announce != 0 && player->is_local != 0) {
            if (multiplayer_match_mode == 1) {
                if (!(vars->progress >= 1.0f && vars->other_team != 1) && !(vars->progress <= -1.0f && vars->other_team != 0)) {
                    crank_event_send_progress(vars->progress, crank, vars->team_index, vars->other_team, 1, 1, 250);
                }
            } else {
                crank_event_send_progress(vars->progress, crank, vars->team_index, vars->other_team, 1, 1, 250);
            }
            if (vars->f34 != 0) {
                crank_event_send_progress(0.0f, crank, vars->team_index, vars->other_team, 1, 1, vars->f50 * 1000);
            }
        }
    }
    vars->f2C = 0;
    vars->owner = -1;
}
