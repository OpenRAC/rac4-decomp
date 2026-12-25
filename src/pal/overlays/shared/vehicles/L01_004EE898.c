/* cflags: -mvu0-use-vf0-vf5 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Player Player;

typedef struct {
    u8 pad00[0x4C];
    s32 (*f4C)(Player *);
} PlayerHooks;

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 pad000[0x100];
    Vec4 f100;
} Aim;

struct Player {
    u8 pad0000[0x14];
    PlayerHooks *f14;
    u8 pad0018[0x2655];
    u8 f266D;
    u8 pad266E[0x88E];
    vu0_q *f2EFC;
    Aim *f2F00;
};

typedef struct {
    u8 pad000[0x230];
    Vec4 f230;
    Vec4 f240;
    u8 pad250[0x68];
    void *f2B8;
    Player *f2BC;
    u8 pad2C0[0x28];
    f32 f2E8;
} Owner;

typedef struct {
    u8 pad000[0x2E0];
    Owner *f2E0;
    u8 pad2E4[0xD];
    u8 f2F1;
    u8 f2F2;
    u8 f2F3;
    u8 pad2F4[0x14];
    f32 f308;
    u8 pad30C[4];
    f32 f310;
    f32 f314;
    u8 pad318[0xC];
    f32 f324;
    f32 f328;
    f32 f32C;
    f32 f330;
    f32 f334;
    s32 f338;
    u8 f33C;
    u8 f33D;
    u8 pad33E[0x38];
    u8 f376;
    u8 f377;
    s32 f378[6];
    u8 pad390[0x20];
    vu0_q f3B0;
    vu0_q f3C0;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 pad20[0x47];
    u8 f67;
    u8 pad68[0x44];
    Vars *fAC;
    u8 padB0[0x10];
    vu0_q fC0[3];
    vu0_q fF0;
} Moby;

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
} View;

extern View D_L01_003AB850;
View *walker_driver_camera_backs = &D_L01_003AB850;

extern void func_L01_00522D40(s32, vu0_q, vu0_q *, s32, s32, s32);
extern void func_0043A710(s32, s32, s32, f32, f32, f32, f32);
extern void walker_gunner_camera_update(Moby *, Vars *);
extern s32 walker_find_aim_target(Moby *, Vars *, Player *, vu0_q *);
extern void walker_add_lock_target(Moby *, Vars *, s32);
extern vu0_q func_L01_004EDD38(Moby *, Vars *, Player *, vu0_q, s32 *, s32);
extern s32 walker_next_target(Moby *, Vars *, vu0_q *);
extern s32 func_L01_006BA920(Player *, s32, u8, s32, vu0_q *, s32);
extern f32 angle_spring_step(f32 *, f32 *, f32, f32, f32, f32, s32);

/* Clears the turret's trigger state and its six targets. */
static __inline__ void reset_targets(Vars *vars, Owner *owner) {
    s32 i;

    vars->f2F1 = 0;
    vars->f310 = 0;
    vars->f314 = 0;
    vars->f33D = 0;
    vars->f376 = 0;
    vars->f377 = 0;
    for (i = 0; i < 6; i++) {
        vars->f378[i] = 0;
    }
    if (owner->f2B8 == 0) {
        vars->f308 = 0;
    }
}

/* Runs a manned turret: takes the player's slot when he gets in, aims and fires while he is in it, and lets the barrel drift back when he is not.
   The do { } while (0) round one call is needed for the registers of moby and owner. */
void func_L01_004EE898(Moby *moby) {
    Vars *vars = moby->fAC;
    Owner *owner = vars->f2E0;
    Player *player = owner->f2BC;

    if (player->f266D != 0) {
        if (vars->f33C == 0x40 || vars->f33C == 0x7F) {
            s32 slot;

            vars->f324 = ((f32 *)&moby->fF0)[2];
            vars->f328 = 0;
            vars->f32C = 0;
            vars->f330 = 0;
            reset_targets(vars, owner);
            owner->f240.x = 0;
            owner->f240.y = vars->f328;
            owner->f240.z = vars->f324;
            owner->f230 = owner->f240;
            slot = player->f14->f4C(player);
            vars->f33C = slot;
            if (vars->f2F3 == vars->f33C) {
                vars->f2F3 = 0x40;
            }
            func_L01_00522D40(vars->f33C, player->f2EFC[0], &player->f2EFC[1], 1, 0, 0);
            vars->f3B0 = vu0_sub_xyz(player->f2EFC[0], moby->f10);
            vars->f3C0 = player->f2EFC[1];
            vars->f334 = ((f32 *)&moby->f10)[2];
            func_0043A710(vars->f33C, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
        } else {
            do {
                walker_gunner_camera_update(moby, vars);
            } while (0);
            if (owner->f2E8 > 0.0f && moby->f67 != 10 && moby->f67 != 11 && moby->f67 != 7 && moby->f67 != 8) {
                vu0_q turn, spot;
                s32 fired = vars->f33D != 0;

                walker_add_lock_target(moby, vars, walker_find_aim_target(moby, vars, player, &turn));
                spot = func_L01_004EDD38(moby, vars, player, turn, &vars->f338, 0);
                if (fired) {
                    s32 target = walker_next_target(moby, vars, &spot);

                    func_L01_006BA920(player, 0x10, vars->f33D, target, &spot, 0);
                    vars->f33D = 0;
                }
                owner->f230.y = vars->f328;
                owner->f230.z = vars->f324;
            }
        }
    } else if (vars->f33C == 0x40) {
        reset_targets(vars, owner);
        vars->f33C = 0x7F;
        vars->f3B0 = vu0_turn(walker_driver_camera_backs->f10, moby->fC0);
        vars->f3C0 = moby->fF0;
        vars->f334 = ((f32 *)&moby->f10)[2];
        owner->f240.x = 0;
        owner->f240.y = vars->f328;
        owner->f240.z = vars->f324;
    } else {
        if (vars->f33C != 0x7F && moby->f67 == 9) {
            Aim *aim = player->f2F00;
            aim->f100.z = 0; aim->f100.w = 0; aim->f100.x = 0; aim->f100.y = 0;
        }
        angle_spring_step(&vars->f324, &vars->f32C, owner->f240.z, 0.020943953f, 0.0034906587f, 0.10471976f, 0);
        angle_spring_step(&vars->f328, &vars->f330, owner->f240.y, 0.020943953f, 0.0034906587f, 0.06981318f, 0);
    }
}
