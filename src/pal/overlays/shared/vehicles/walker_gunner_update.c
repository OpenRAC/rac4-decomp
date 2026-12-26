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
    PlayerHooks *methods;
    u8 pad0018[0x2655];
    u8 is_local;
    u8 pad266E[0x88E];
    vu0_q *view_camera;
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
} Vehicle;

typedef struct {
    u8 pad000[0x2E0];
    Vehicle *vehicle;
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
    f32 aim_yaw;
    f32 aim_pitch;
    f32 yaw_speed;
    f32 pitch_speed;
    f32 f334;
    s32 f338;
    u8 gunner_view;
    u8 f33D;
    u8 pad33E[0x38];
    u8 f376;
    u8 f377;
    s32 f378[6];
    u8 pad390[0x20];
    vu0_q f3B0;
    vu0_q f3C0;
} WalkerGunVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x47];
    u8 f67;
    u8 pad68[0x44];
    WalkerGunVars *pvars;
    u8 padB0[0x10];
    vu0_q basis[3];
    vu0_q fF0;
} Moby;

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
} View;

extern View walker_driver_camera_back_vectors;
View *walker_driver_camera_backs = &walker_driver_camera_back_vectors;

extern void camera_scripted_start(s32, vu0_q, vu0_q *, s32, s32, s32);
extern void camera_set_fov(s32, s32, s32, f32, f32, f32, f32);
extern void walker_gunner_camera_update(Moby *, WalkerGunVars *);
extern s32 walker_find_aim_target(Moby *, WalkerGunVars *, Player *, vu0_q *);
extern void walker_add_lock_target(Moby *, WalkerGunVars *, s32);
extern vu0_q walker_mark_locked_targets(Moby *, WalkerGunVars *, Player *, vu0_q, s32 *, s32);
extern s32 walker_next_target(Moby *, WalkerGunVars *, vu0_q *);
extern s32 shot_net_note_fired(Player *, s32, u8, s32, vu0_q *, s32);
extern f32 angle_spring_step(f32 *, f32 *, f32, f32, f32, f32, s32);

/* Clears the turret's trigger state and its six targets. */
static __inline__ void reset_targets(WalkerGunVars *vars, Vehicle *owner) {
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
void walker_gunner_update(Moby *moby) {
    WalkerGunVars *vars = moby->pvars;
    Vehicle *owner = vars->vehicle;
    Player *player = owner->f2BC;

    if (player->is_local != 0) {
        if (vars->gunner_view == 0x40 || vars->gunner_view == 0x7F) {
            s32 slot;

            vars->aim_yaw = ((f32 *)&moby->fF0)[2];
            vars->aim_pitch = 0;
            vars->yaw_speed = 0;
            vars->pitch_speed = 0;
            reset_targets(vars, owner);
            owner->f240.x = 0;
            owner->f240.y = vars->aim_pitch;
            owner->f240.z = vars->aim_yaw;
            owner->f230 = owner->f240;
            slot = player->methods->f4C(player);
            vars->gunner_view = slot;
            if (vars->f2F3 == vars->gunner_view) {
                vars->f2F3 = 0x40;
            }
            camera_scripted_start(vars->gunner_view, player->view_camera[0], &player->view_camera[1], 1, 0, 0);
            vars->f3B0 = vu0_sub_xyz(player->view_camera[0], moby->position);
            vars->f3C0 = player->view_camera[1];
            vars->f334 = ((f32 *)&moby->position)[2];
            camera_set_fov(vars->gunner_view, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
        } else {
            do {
                walker_gunner_camera_update(moby, vars);
            } while (0);
            if (owner->f2E8 > 0.0f && moby->f67 != 10 && moby->f67 != 11 && moby->f67 != 7 && moby->f67 != 8) {
                vu0_q turn, spot;
                s32 fired = vars->f33D != 0;

                walker_add_lock_target(moby, vars, walker_find_aim_target(moby, vars, player, &turn));
                spot = walker_mark_locked_targets(moby, vars, player, turn, &vars->f338, 0);
                if (fired) {
                    s32 target = walker_next_target(moby, vars, &spot);

                    shot_net_note_fired(player, 0x10, vars->f33D, target, &spot, 0);
                    vars->f33D = 0;
                }
                owner->f230.y = vars->aim_pitch;
                owner->f230.z = vars->aim_yaw;
            }
        }
    } else if (vars->gunner_view == 0x40) {
        reset_targets(vars, owner);
        vars->gunner_view = 0x7F;
        vars->f3B0 = vu0_turn(walker_driver_camera_backs->f10, moby->basis);
        vars->f3C0 = moby->fF0;
        vars->f334 = ((f32 *)&moby->position)[2];
        owner->f240.x = 0;
        owner->f240.y = vars->aim_pitch;
        owner->f240.z = vars->aim_yaw;
    } else {
        if (vars->gunner_view != 0x7F && moby->f67 == 9) {
            Aim *aim = player->f2F00;
            aim->f100.z = 0; aim->f100.w = 0; aim->f100.x = 0; aim->f100.y = 0;
        }
        angle_spring_step(&vars->aim_yaw, &vars->yaw_speed, owner->f240.z, 0.020943953f, 0.0034906587f, 0.10471976f, 0);
        angle_spring_step(&vars->aim_pitch, &vars->pitch_speed, owner->f240.y, 0.020943953f, 0.0034906587f, 0.06981318f, 0);
    }
}
