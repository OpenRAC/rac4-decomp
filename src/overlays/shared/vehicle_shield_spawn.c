/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct { u32 f0, f4; } Colors;
typedef struct { u8 pad0[0x24]; f32 scale; } Class;
typedef struct Player Player;
typedef struct Moby Moby;
typedef struct {
    Player *f0;
    Moby *f4;
    u8 pad8[4];
    f32 fC, f10, f14;
    u32 f18, f1C;
    vu0_q f20;
} Vars;
struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Class *class_data;
    u8 pad28[8];
    u8 f30, f31;
    s16 f32;
    u16 mode_flags;
    u8 pad36[0x3A];
    f32 scale;
    u8 pad74[0x38];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
    vu0_q fF0;
};
typedef struct { u8 pad0[0x10]; vu0_q f10; } Body;
struct Player {
    u8 pad0[0x210];
    vu0_q f210;
    u8 pad220[0x50];
    vu0_q down;
    u8 pad280[0x30];
    Body *f2B0;
    u8 pad2B4[0x28];
    s16 f2DC;
};

extern struct { s32 value; } multiplayer_match_mode;
extern f32 D_003AB5A8[];
extern Colors team_colors[];
extern Player *func_0053CC88(void *);
extern Moby *moby_spawn(s32, s32);
extern s32 vehicle_color_get(s32);
extern void moby_set_state(Moby *, s32, s32);
extern void vehicle_shield_update(Moby *);

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    v = vu0_mul(v, v);
    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(v, vu0_ones()), saved));
}

/* Puts a shield in front of a player's vehicle or turret, sized for it and in the team's colour; returns it, or 0. */
Moby *vehicle_shield_spawn(void *owner, Moby *target, s32 team) {
    Player *player = func_0053CC88(owner);
    Moby *moby;
    Vars *vars;
    vu0_q centre;
    vu0_q step;

    if (player == 0 || (moby = moby_spawn(0x276E, 0x30)) == 0) {
        return 0;
    }
    vars = moby->vars;

    moby->f30 = 0xFF;
    moby->f31 = 0;
    moby->f32 = 0x80;
    moby->mode_flags |= 0x101;
    vars->f0 = player;
    vars->f4 = target;
    moby->fF0 = target->fF0;
    moby->basis[0] = target->basis[0];
    moby->basis[1] = target->basis[1];
    moby->basis[2] = target->basis[2];
    step = target->basis[2];
    centre = target->position;
    centre = vu0_add_xyz(centre, vu0_scale_xyz(step, vu0_const_x(0x3ED70A3D)));
    vars->fC = 3.4f;
    vars->f20 = centre;
    vars->f10 = D_003AB5A8[player->f2DC];
    vars->f14 = vars->fC * length(moby->basis[0]);
    moby->scale = moby->class_data->scale * vars->f14;
    step = vu0_scale_xyz(moby->basis[2], vu0_const_x(0x3FB47AE1));
    step = vu0_scale_xyz(step, vu0_load_x(vars->f14));
    moby->position = vu0_sub_xyz(vars->f20, step);
    if (multiplayer_match_mode.value != 1) {
        team = 0;
    } else if (team < 0 || team == 10) {
        team = 10;
    }
    vars->f18 = team_colors[team].f4 & 0xFFFFFF;
    vars->f1C = vehicle_color_get(team) | 0xFF000000;
    moby_set_state(moby, 1, -1);
    player->f2B0->f10 = player->down;
    player->f210 = player->down;
    vehicle_shield_update(moby);
    return moby;
}
