#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} MobyClass;

typedef struct {
    u8 pad0[0x6A];
    s16 f6A;
    s16 f6C;
    u8 pad6E[0x72];
    u8 fE0;
    u8 padE1[3];
    f32 fE4;
    s32 fE8;
    u8 padEC[4];
    u32 fF0;
    u8 padF4[0xC];
    f32 f100;
    f32 f104;
    u8 pad108[0xC];
    f32 f114;
    u8 pad118[0x199];
    u8 f2B1;
    u8 pad2B2[6];
    u8 f2B8;
    u8 pad2B9[0x8F];
    f32 health;
    s32 base_health;
    u8 f350;
    u8 f351;
    u8 f352;
    u8 pad353[9];
    f32 center_height;
    u8 pad360[0x18];
    u8 f378;
    u8 pad379;
    u8 f37A;
    u8 pad37B[3];
    u8 f37E;
    u8 pad37F[0x61];
    u8 nav_target;
    u8 pad3E1[0x7F];
    u8 f460;
    u8 f461;
    u8 pad462[0x32];
    f32 circle_turn_rate;
    u8 pad498[0x26];
    u8 attack_flags;
    u8 pad4BF[0x1F];
    u8 f4DE;
    u8 pad4DF;
    vu0_q home_position;
} TrooperVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    MobyClass *class_data;
    u8 pad28[0xC];
    u16 mode_flags;
    u16 f36;
    u8 pad38[0x38];
    f32 scale;
    u8 pad74[0x38];
    TrooperVars *vars;
} TrooperMoby;

typedef struct {
    u8 pad0[0x160];
    u64 f160;
} Sub39EF08;

extern Sub39EF08 trooper_motion_params;

extern s32 rand_below(s32);
extern void func_L01_005A8C40(TrooperMoby *);
extern void func_00484098(TrooperMoby *);
extern void moby_motion_set_collision_size(TrooperMoby *, f32, f32, f32, f32);
extern void moby_motion_set_speed_params(TrooperMoby *, f32, f32, f32, f32, f32, f32, f32);
extern void moby_motion_set_turn_rates(TrooperMoby *, f32, f32, f32);
extern void moby_motion_set_anim_sets(TrooperMoby *, Sub39EF08 *, s32);
extern void nav_target_init(void *, vu0_q *, u32, f32, f32);
extern void moby_set_target_flags(TrooperMoby *, s32);
extern void moby_reaction_vars_setup(TrooperMoby *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void spawn_link_clear(TrooperMoby *);
extern void func_004887D8(TrooperMoby *, s32);
extern void moby_unit_disable(TrooperMoby *);
extern void moby_set_state(TrooperMoby *, s32, s32);
extern void moby_pool_release(TrooperMoby *);
extern f32 rand_range_signed(f32, f32);

/* On state 0, sets up the trooper: physics, health, attack damage defaults and home point, then
   picks its starting state. Returns 1 when it did, else 0. */
s32 trooper_init(TrooperMoby *moby) {
    TrooperVars *pvars;
    s32 a0;

    if (moby->state != 0) {
        return 0;
    }

    pvars = moby->vars;
    if (rand_below(2) != 0) {
        moby->mode_flags |= 0x8000;
    }

    func_L01_005A8C40(moby);
    func_00484098(moby);
    moby_motion_set_collision_size(moby, 1.0f, 0.4f, 1.0f, 2.0f);
    moby_motion_set_speed_params(moby, 0.004166667f, 0.004166667f, 0.033333335f, 0.116666675f, 0.0f, 0.0f, 0.0f);
    moby_motion_set_turn_rates(moby, 0.0069813174f, 0.0069813174f, 0.20943953f);
    moby_motion_set_anim_sets(moby, &trooper_motion_params, 0);

    trooper_motion_params.f160 |= 8;
    trooper_motion_params.f160 |= 0x10;
    pvars->f100 = 0.75f;
    pvars->f104 = 1.25f;
    pvars->fF0 |= 0x202;
    pvars->f114 = 15.0f;
    nav_target_init(&pvars->nav_target, &moby->position, 0x8300, 1.0f, 4.0f);
    pvars->f6A = 1;
    pvars->f6C = 3;
    moby_set_target_flags(moby, 8);

    pvars->f378 = 0x14;
    pvars->f37A = 0xE;
    pvars->f37E = 0;
    pvars->center_height = 1.5f;
    pvars->base_health = (pvars->base_health < 2) ? 0xF : pvars->base_health;
    pvars->health = (f32)pvars->base_health;
    pvars->f350 = (pvars->f350 != 0) ? pvars->f350 : 0xA;
    pvars->f351 = (pvars->f351 != 0) ? pvars->f351 : 2;
    pvars->f352 = (pvars->f352 != 0) ? pvars->f352 : 3;

    moby_reaction_vars_setup(moby, 0xD, -1, 0, 0xC, 0xFFFF, 0xFFFF, -1, -1);
    pvars->fE4 = 1.5f;
    pvars->fE8 = 4;
    pvars->f2B1 = 1;
    pvars->fE0 = 0;
    moby->f36 |= 0x10;
    moby->scale = moby->class_data->scale * 0.85f;
    pvars->home_position = moby->position;
    pvars->circle_turn_rate = rand_range_signed(10.0f, 30.0f);
    pvars->attack_flags = 1;
    pvars->f2B8 = 0;

    if (pvars->f460 != 0) {
        spawn_link_clear(moby);
        if (pvars->f4DE != 0) {
            func_004887D8(moby, 0);
            moby_set_state(moby, 0x11, -1);
        } else if (pvars->f461 == 0) {
            moby_unit_disable(moby);
            moby_set_state(moby, 0xE, -1);
        } else {
            moby_set_state(moby, 0xF, -1);
        }
    } else {
        spawn_link_clear(moby);
        moby_pool_release(moby);
        moby_unit_disable(moby);
        moby_set_state(moby, 0x10, -1);
    }
    return 1;
}
