/* cflags: @divpad -mvu0-use-vf0-vf6 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* A joint of the body that this object steers itself. */
typedef struct {
    vu0_q place;
    vu0_q turn;
    vu0_q pad20[2];
} Joint;

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} Model;

/* An object. */
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x24 - 0x20];
    Model *model;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 pad31;
    s16 f32_;
    u16 mode_flags;
    u16 f36;
    u8 pad38[0x70 - 0x38];
    f32 scale;
    u8 pad74[0xBE - 0x74];
    u8 fBE;
    u8 padBF[0xF8 - 0xBF];
    f32 yaw;
} Moby;

/* The status record of the object. */
typedef struct {
    u8 pad00[0x2DE];
    u8 f2DE;
} Status;

/* What the object keeps for itself. */
typedef struct {
    void *f00;
    u8 pad04[0x10 - 0x04];
    s32 f10;
    u8 pad14[0x2C - 0x14];
    s32 f2C;
    u8 pad30[0x50 - 0x30];
    u8 f50[0x64 - 0x50];
    f32 f64;
    u8 pad68[0x8C - 0x68];
    u8 f8C;
    u8 pad8D[0xF4 - 0x8D];
    f32 fF4;
    s32 fF8;
    u8 padFC[0x2E0 - 0xFC];
    Status *status;
    f32 f2E4;
    f32 f2E8;
    f32 f2EC;
    u8 pad2F0;
    u8 f2F1;
    u8 pad2F2;
    u8 f2F3;
    s32 f2F4;
    f32 f2F8;
    f32 f2FC;
    f32 f300;
    f32 f304;
    f32 f308;
    f32 f30C;
    s32 f310;
    s32 f314;
    s32 f318;
    s32 f31C;
    u8 pad320[4];
    f32 f324;
    s32 f328;
    s32 f32C;
    s32 f330;
    u8 pad334[4];
    f32 f338;
    u8 f33C;
    u8 f33D;
    u8 pad33E[2];
    s32 f340;
    f32 lean;
    f32 bend;
    u8 pad34C[0x358 - 0x34C];
    s32 f358;
    u8 pad35C[3];
    u8 f35F;
    u8 pad360[0x10];
    u8 f370[6];
    u8 f376;
    u8 f377;
    s32 f378[6];
    u8 pad390[0x3D0 - 0x390];
    Joint first[2];
    Joint second[2];
    Joint f4D0;
    Joint f510;
    Joint f550;
} Vars;

/* Makes the quaternion of a turn by angle about the axis with the given number. */
static __inline__ void axis_turn(vu0_q *out, s32 axis, f32 angle) {
    s32 vf15;

    *out = vu0_turn_axis(axis, angle, vf15);
}

extern s32 multiplayer_match_mode[2];
extern s32 D_003AB9A4[];
s32 ridden_vehicle_first_modifier_joints[2] = {0, 2};
s32 ridden_vehicle_second_modifier_joints[2] = {1, 3};
extern s8 *match_rules;
extern void moby_add_joint_modifier(Moby *, s32, Joint *);
extern void moby_set_target_flags(Moby *, s32);
extern void moby_set_skin_bits(Moby *, s32);
extern void autoaim_table_add_moby(Moby *, s32);
extern Status *vehicle_state_create(s32, Moby *);
extern void vehicle_stats_init(Status *, f32, f32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern void walker_hide_and_drop_extras(Moby *);

/* Reads the size of an object. */
static __inline__ void size_of(const Moby *moby, f32 *size) {
    *size = moby->yaw;
}

/* Gives a new object its status record, its joints and its first animation. */
s32 ridden_vehicle_init(Moby *moby, Vars *vars) {
    Status *status;
    s32 i, n;
    f32 size, still;

    moby->f30 = 0xFF;
    if (multiplayer_match_mode[0] == 1) {
        moby->f32_ = 0x1FF;
    } else {
        moby->f32_ = 0x7E;
    }
    vars->fF8 = 2;
    vars->fF4 = 36.0f;
    moby->f36 |= 0x10;
    moby->scale = moby->model->scale;
    moby->mode_flags |= 0x100;
    vars->f00 = vars->f50;
    moby->mode_flags |= 0x5020;
    if (multiplayer_match_mode[0] != 1) {
        vars->f10 = 0;
    }
    vars->f2C = 0;
    vars->f64 = 0.95f;
    vars->f8C = 3;
    moby_set_target_flags(moby, 2);
    moby->fBE &= 0xE7;
    moby_set_skin_bits(moby, 0);
    autoaim_table_add_moby(moby, -1);
    if (multiplayer_match_mode[0] == 0 && multiplayer_match_mode[1] == 0) {
        D_003AB9A4[0] = 0;
    }
    status = vehicle_state_create(0x2038, moby);
    vars->status = status;
    if (multiplayer_match_mode[0] == 1) {
        vehicle_stats_init(status, 300.0f, 5.0f, 15.0f);
    } else {
        vehicle_stats_init(status, 400.0f, 4.0f, 20.0f);
    }
    vars->f300 = 0.0f;
    size_of(moby, &size);
    vars->f2F8 = size;
    vars->f2E4 = size;
    vars->f2E8 = vu0_lane_z(moby->position);
    vars->f2EC = 1.0f;
    vars->f2FC = 0.0f;
    vars->f304 = 0.0f;
    vars->f308 = 0.0f;
    vars->f30C = 0.0f;
    for (i = 0; i < 2; i++) {
        moby_add_joint_modifier(moby, ridden_vehicle_first_modifier_joints[i], &vars->first[i]);
        axis_turn(&vars->first[i].turn, 1, 0.0f);
        moby_add_joint_modifier(moby, ridden_vehicle_second_modifier_joints[i], &vars->second[i]);
    }
    vars->f2F1 = 0;
    vars->f310 = 0;
    vars->f314 = 0;
    vars->f318 = 0;
    vars->f31C = 0;
    vars->f324 = moby->yaw;
    vars->f328 = 0;
    vars->f32C = 0;
    vars->f330 = 0;
    vars->f33D = 0;
    for (n = 0; n < 6; n++) {
        vars->f370[n] = 0;
        vars->f378[n] = 0;
    }
    vars->f376 = 0;
    vars->f377 = 0;
    vars->f340 = 0xFF;
    vars->f338 = 1.0f;
    moby_add_joint_modifier(moby, 10, &vars->f4D0);
    moby_add_joint_modifier(moby, 0x19, &vars->f510);
    vars->lean = still = 0.0f;
    axis_turn(&vars->f510.turn, 1, still);
    moby_add_joint_modifier(moby, 0x1B, &vars->f550);
    vars->bend = still;
    axis_turn(&vars->f550.turn, 1, still);
    vars->f2F3 = 0x40;
    vars->f33C = 0x40;
    status->f2DE = 0;
    vars->f2F4 = 0;
    vars->f358 = 0;
    if (multiplayer_match_mode[0] == 1 && vars->f35F && match_rules[3] == 0) {
        vars->f35F = 0;
    }
    if (vars->f35F) {
        moby_set_state(moby, 1, -1);
    } else {
        moby_set_state(moby, 2, -1);
        walker_hide_and_drop_extras(moby);
    }
    return 1;
}
