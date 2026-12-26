#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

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
    u8 pad2B2[0x12];
    f32 f2C4;
    u8 pad2C8[0x80];
    f32 health;
    s32 base_health;
    u8 f350;
    u8 f351;
    u8 pad352[0xA];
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
    f32 f498;
    s16 f49C;
    s16 f49E;
    u8 pad4A0[0x1C];
    u8 f4BC;
    u8 pad4BD[3];
    vu0_q home_position;
} ExploderVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x15];
    u16 f36;
    u8 pad38[0x2C];
    u8 f64;
    u8 pad65[0xF];
    u16 f74;
    u8 pad76[0x36];
    ExploderVars *vars;
} ExploderMoby;

extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern u8 D_0039F1C8[];

extern void func_00484098(ExploderMoby *);
extern void moby_motion_set_collision_size(ExploderMoby *, f32, f32, f32, f32);
extern void moby_motion_set_speed_params(ExploderMoby *, f32, f32, f32, f32, f32, f32, f32);
extern void moby_motion_set_turn_rates(ExploderMoby *, f32, f32, f32);
extern void moby_motion_set_anim_sets(ExploderMoby *, void *, s32);
extern void nav_target_init(void *, vu0_q *, u32, f32, f32);
extern void moby_set_target_flags(ExploderMoby *, s32);
extern void moby_reaction_vars_setup(ExploderMoby *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void spawn_link_clear(ExploderMoby *);
extern void moby_unit_disable(ExploderMoby *);
extern void moby_set_state(ExploderMoby *, s32, s32);
extern void moby_pool_release(ExploderMoby *);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);

static inline s32 get_mask(s32 a, s32 b) { return a | (b << 5); }
/* On state 0, sets up this enemy: motion, health, damage defaults, a random collision mask and
   its starting state. Returns 1 when it did, else 0. */
s32 exploder_init(ExploderMoby *moby) {
    ExploderVars *pvars;
    s32 s0;
    s32 v0;

    if (moby->state != 0) {
        return 0;
    }

    pvars = moby->vars;
    if (multiplayer_match_mode == 0 && coop_campaign_active == 1) {
        moby->f64 = 0;
    }

    func_00484098(moby);
    moby_motion_set_collision_size(moby, 1.0f, 0.4f, 1.0f, 2.0f);
    moby_motion_set_speed_params(moby, 0.004166667f, 0.004166667f, 1.0f / 60.0f, 0.050000004f, 0.0f, 0.0f, 0.0f);
    moby_motion_set_turn_rates(moby, 0.0069813174f, 0.0069813174f, 0.20943953f);
    moby_motion_set_anim_sets(moby, D_0039F1C8, 0);

    pvars->f104 = 1.25f;
    pvars->fF0 |= 0x102;
    pvars->f100 = 0.75f;
    pvars->f114 = 15.0f;
    nav_target_init(&pvars->nav_target, &moby->position, 0x8000, 1.0f, 4.0f);
    pvars->f6A = 1;
    pvars->f6C = 3;
    moby_set_target_flags(moby, 8);

    pvars->f378 = 0x14;
    pvars->f37A = 0xE;
    pvars->f37E = 0;
    pvars->center_height = 0.3f;
    pvars->base_health = (pvars->base_health < 2) ? 7 : pvars->base_health;
    pvars->health = (f32)pvars->base_health;
    pvars->f350 = (pvars->f350 != 0) ? pvars->f350 : 0xA;
    pvars->f351 = (pvars->f351 != 0) ? pvars->f351 : 3;

    moby_reaction_vars_setup(moby, 8, -1, 2, 4, 0xFFFF, 0xFFFF, -1, -1);
    pvars->f2B1 = 1;
    pvars->f2C4 = 1.0f;
    pvars->fE8 = 4;
    pvars->fE4 = 1.5f;
    pvars->fE0 = 0;
    moby->f36 |= 0x10;

    if (pvars->f460 != 0) {
        spawn_link_clear(moby);
        if (pvars->f461 == 0) {
            moby_unit_disable(moby);
            moby_set_state(moby, 9, -1);
        } else {
            moby_set_state(moby, 0xA, -1);
        }
    } else {
        spawn_link_clear(moby);
        moby_pool_release(moby);
        moby_unit_disable(moby);
        moby_set_state(moby, 0xB, -1);
    }

    pvars->home_position = moby->position;
    pvars->circle_turn_rate = (pvars->circle_turn_rate != -1.0f) ? pvars->circle_turn_rate : rand_range_signed(10.0f, 30.0f);
    pvars->f4BC = 1;
    pvars->f498 = rand_range(0.7f, 1.3f);

    s0 = rand_int(0, 4);
    v0 = rand_int(0, 3);
    *(s32 *)&pvars->f49C = (1 << s0) | (1 << (v0 + 0x10));

    if (rand_range(0.0f, 1.0f) < 0.1f) {
        *(s32 *)&pvars->f49C = (s32)pvars->f49E << 16;
    }
    moby->f74 |= get_mask(pvars->f49C, pvars->f49E);
    return 1;
}
