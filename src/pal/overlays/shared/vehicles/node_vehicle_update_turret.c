/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Cls;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Timer;

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x50];
    f32 f50;
    s32 f54;
    u8 f58;
    u8 pad59[0x7E - 0x59];
    s16 f7E;
    u8 pad80[0x200 - 0x80];
    s32 f200;
    u8 pad204[8];
    Moby *target;
    s32 f210;
    s32 f214;
    f32 f218;
    s32 team;
    u8 pad220[4];
    s32 autoaim_slot;
    f32 base_yaw;
    f32 f22C;
    f32 f230;
    s32 f234;
    s32 f238;
    s32 f23C;
    u8 pad240[4];
    s32 barrel_index;
} NodeTurretVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Cls *class_data;
    u8 pad28[0xC];
    u16 mode_flags;
    u16 f36;
    u8 pad38[0x10];
    f32 anim_speed;
    u8 pad4C[8];
    u8 anim_id;
    u8 anim_flags;
    u8 pad56[0x11];
    u8 f67;
    u8 pad68[0xC];
    u16 f74;
    u8 pad76[0x22];
    s32 collision;
    u8 pad9C[0x10];
    NodeTurretVars *pvars;
    u8 padB0[0xC];
    s16 class_id;
    u8 fBE;
    u8 padBF[0x31];
    vu0_q fF0;
};

typedef struct {
    u8 pad0[0x28];
    s32 f28;
} Guber;

typedef struct {
    vu0_q q;
} Point;

typedef struct {
    s32 joint[4];
} Barrels;

typedef struct {
    s32 f0;
    s32 f4;
} Colors;

extern s32 multiplayer_match_mode;
extern const s32 guber_uid_none;
extern Barrels node_vehicle_turret_barrel_joints;
extern Colors D_L01_003BDDC8[];

extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern void moby_set_anim_frame_pal(void *, s32, f32);
extern void moby_set_anim(void *, s32, s32, f32);
extern void func_00474368(void *, s32, s32);
extern f32 angle_approach_accel_pal(f32 *, f32, f32 *, f32, f32, f32, s32);
extern void sound_stop_moby_voices(Moby *, s32);
extern Guber *moby_get_guber(Moby *);
extern s32 anim_passed_frame_mp(void *, f32);
extern void autoaim_table_add_moby(Moby *, s32);
extern Moby *shot_1b1e_spawn(void *, vu0_q *, vu0_q *, s32, s32, f32, f32, void *, s32, s32, f32);
extern void node_vehicle_turn_to_target(void *);
extern s32 turret_slot_find_free(void);
extern void moby_make_guber(void *, s32, s32);

/* Whether this is the first run of the current state. */
static inline s32 enterState(Moby *moby) {
    s32 first = (moby->fBE ^ 1) & 1;

    if (first != 0) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Runs the turret: idle, opening, aiming, firing at its target and dead. */
void node_vehicle_update_turret(Moby *moby) {
    NodeTurretVars *vars = moby->pvars;
    s32 slot = vars->team;

    moby->anim_flags |= 0x10;
    if (moby->state != 0) {
        Guber *guber = moby_get_guber(moby);

        vars->team = slot;
        if (guber != 0) {
            guber->f28 = slot;
        }
    }
    if ((moby->f36 & 0x8000) && slot != -2) {
        moby->f36 = (moby->f36 & 0x87FF) | (slot << 11);
    }
    switch (moby->state) {
    case 0: {
        Timer *t;

        moby_make_guber(moby, -1, 1);
        if (multiplayer_match_mode == 1) {
            vars->autoaim_slot = turret_slot_find_free();
            if (vars->autoaim_slot >= 0) {
                autoaim_table_add_moby(moby, vars->autoaim_slot);
            }
        }
        t = (Timer *)&vars->f200;
        vars->f200 = guber_uid_none;
        t->f4 = 0;
        t->f8 = 0;
        vars->target = 0;
        vars->f210 = 0;
        vars->f214 = 0;
        vars->f22C = 0.0f;
        vars->f218 = 15.0f;
        vars->f230 = 1.0f;
        vars->f234 = 540;
        vars->f238 = 90;
        vars->team = -2;
        vars->f23C *= 1000;
        vars->base_yaw = ((f32 *)&moby->fF0)[2];
        moby->collision = 0;
        moby->mode_flags &= 0xEFFF;
        if (moby->class_id == 0x2557) {
            moby->f74 |= 3;
            moby->f36 = (moby->f36 & 0xD7FF) | 0xD000;
        }
        func_00474368(moby, 1, -1);
        moby_set_anim_frame_pal(moby, 0, 0.0f);
        break;
    }
    case 1:
        vars->f7E = slot;
        if (enterState(moby)) {
            moby->mode_flags &= 0xEFFF;
            moby->collision = 0;
            if (moby->anim_id != 0) {
                if (moby->class_id == 0x2557) {
                    if (moby->anim_id != 4) {
                        moby_set_anim(moby, 4, 5, 0.0f);
                    }
                    moby->anim_speed = 1.0f;
                } else {
                    if (moby->anim_id != 1) {
                        moby_set_anim(moby, 1, 5, 0.0f);
                    }
                    moby->anim_speed = -1.0f;
                }
            }
        }
        if (moby->class_id == 0x2557) {
            angle_approach_accel_pal(&((f32 *)&moby->fF0)[2], vars->base_yaw, &vars->f22C, 0.0050265486f, 0.0050265486f, 0.25132743f, 0);
        }
        if (moby->anim_flags & 2) {
            moby_set_anim_frame_pal(moby, 0, 0.0f);
            if (moby->class_id == 0x2557) {
                moby->fF0 = 0;
                ((f32 *)&moby->fF0)[2] = vars->base_yaw;
            }
        }
        break;
    case 2:
        node_vehicle_turn_to_target(moby);
        if (enterState(moby)) {
            moby->mode_flags |= 0x1000;
            moby->collision = moby->class_data->f10;
            if (moby->anim_id != 1) {
                moby_set_anim(moby, 1, 5, 0.0f);
            }
            moby->anim_speed = 1.0f;
        }
        if (moby->anim_flags & 2) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 3:
        node_vehicle_turn_to_target(moby);
        if (enterState(moby)) {
            moby->mode_flags |= 0x1000;
            moby->collision = moby->class_data->f10;
            if (moby->anim_id != 2) {
                moby_set_anim(moby, 2, 1, 0.0f);
            }
            moby->anim_speed = 1.0f;
        }
        if (moby->anim_flags & 2) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        node_vehicle_turn_to_target(moby);
        if (enterState(moby)) {
            moby->mode_flags |= 0x1000;
            moby->collision = moby->class_data->f10;
            if (moby->anim_id != 3) {
                moby_set_anim(moby, 3, 2, 0.0f);
            }
            if (moby->class_id == 0x2557) {
                moby->anim_speed = 0.7f;
            } else {
                moby->anim_speed = 0.3f;
            }
        }
        if (vars->target != 0) {
            Barrels barrels = node_vehicle_turret_barrel_joints;

            if (anim_passed_frame_mp(moby, moby->class_id == 0x2557 ? 4.0f : 1.0f) != 0) {
                vu0_q m[4];
                Point muzzle;
                Point velocity;

                moby_joint_world_matrix_pal(moby, barrels.joint[vars->barrel_index], m);
                if (moby->class_id == 0x2557) {
                    if (++vars->barrel_index >= 4) {
                        vars->barrel_index = 0;
                    }
                }
                velocity.q = vu0_sub_xyz(vu0_add_z(vars->target->position, vu0_const_x(0x3F000000)), m[3]);
                velocity.q = vu0_resize_at(&velocity.q, 0.90000004f);
                muzzle.q = m[3];
                shot_1b1e_spawn(moby, &muzzle.q, &velocity.q, vars->f58, D_L01_003BDDC8[vars->team].f4, 0.15f,
                                  (f32)vars->f234 * 0.017453292f * 0.020000001f, vars->target, vars->f238,
                                  vars->team, vars->f230);
            }
        }
        if (moby->anim_flags & 2) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 6:
        if (enterState(moby)) {
            moby->mode_flags &= 0xEFFF;
            moby->collision = 0;
        }
        if (moby->f67 != 0) {
            func_00474368(moby, 1, -1);
            moby_set_anim_frame_pal(moby, 0, 0.0f);
        }
        if (!(moby->mode_flags & 1)) {
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby->collision = 0;
            sound_stop_moby_voices(moby, 1);
        }
        break;
    case 7:
        if (enterState(moby)) {
            moby->mode_flags &= 0xEFFF;
            moby->collision = 0;
        }
        if (moby->f67 != 0) {
            func_00474368(moby, 1, -1);
            if (moby->anim_id != 0) {
                moby_set_anim(moby, 0, 1, 0.0f);
            }
        }
        if (!(moby->mode_flags & 1)) {
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby->collision = 0;
            sound_stop_moby_voices(moby, 1);
        }
        break;
    }
    if (moby->f67 != 0) {
        vars->f50 = vars->f54;
        moby->f67 = 0;
    }
}
