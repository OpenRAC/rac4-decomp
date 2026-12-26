/* cflags: -G16 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Class {
    u8 pad0[0x24];
    f32 size;
} Class;

typedef struct Drive {
    s32 flags;
    u8 pad4[0xC];
    f32 f10;
    f32 f14;
} Drive;

typedef struct Health {
    f32 left;
    s32 life;
    u8 parts[3];
    u8 padB[9];
    f32 f14;
    u8 pad18[0x14];
    s16 f2C;
    u8 pad2E[2];
    u8 f30;
    u8 pad31;
    u8 f32_;
    u8 pad33[3];
    u8 f36;
    u8 pad37[5];
    u8 f3C;
    u8 pad3D[7];
    u8 f44;
    u8 pad45[0x33];
    s32 flags;
} Health;

typedef struct Target {
    u8 pad0[0x1A];
    s16 f1A;
    s16 f1C;
    u8 pad1E[0x26];
    f32 f44;
} Target;

typedef struct Glow {
    u8 pad0[4];
    f32 f4;
    s32 flags;
} Glow;

typedef struct StationBossVars {
    u8 pad0[0x50];
    Drive drive;
    u8 pad68[0x280 - 0x68];
    Health health;
    u8 pad2FC[0x310 - 0x2FC];
    Target target;
    u8 pad358[0x3F0 - 0x358];
    Glow glow;
    u8 pad3FC[0x5B0 - 0x3FC];
    u8 path[0x60];
    s32 f610;
    u8 pad614[0x730 - 0x614];
    s32 f730;
    u8 pad734[0x18];
    s32 handle;
    u8 pad750[0x808 - 0x750];
    f32 f808;
    u8 pad80C[4];
    s32 f810;
    u8 pad814[0x10];
    s32 sides[4];
} StationBossVars;

typedef struct Moby {
    u8 pad0[0x24];
    Class *class_;
    u8 pad28[8];
    u8 alpha;
    u8 pad31[5];
    u16 flags;
    u8 pad38[0x31];
    u8 state_type;
    u8 pad6A[6];
    f32 size;
    u8 pad74[0x38];
    StationBossVars *vars;
} Moby;

extern vu0_q station_boss_arena_center;
extern s32 station_boss_hero_defeat_count;
s32 station_boss_phase_health_floors[4] = {0, 0, 0, 0};
s32 station_boss_health_thresholds[4] = {0, 0, 0, 0};
extern s32 game_frame_count[1];
extern u8 station_boss_anim_sets[];

extern s32 rand_below_pal(s32);
extern void func_00484A60(Moby *);
extern void moby_motion_set_anim_sets_pal(Moby *, void *, s32);
extern void moby_motion_set_collision_size(Moby *, f32, f32, f32, f32);
extern void moby_motion_set_speed_params(Moby *, f32, f32, f32, f32, f32, f32, f32);
extern s32 moby_motion_set_turn_rates(Moby *, f32, f32, f32);
extern void func_L00_0065B7A8(s32);
extern void station_boss_revive(Moby *);
extern void func_L01_0056CA60(void *);
extern void moby_scale_damage_vars_by_difficulty(Moby *, s32);
extern void moby_reaction_vars_setup(Moby *, s32, s32, s32, s32, s32, s32, s32, s32);

/* Sets up a large walking enemy: its place, speeds, target, health with the limits of its stages, and what its four sides carry. */
void func_L01_0050B5B8__pal(Moby *moby) {
    StationBossVars *vars = moby->vars;
    Drive *drive;
    Target *target;
    Health *health;
    Glow *glow;
    s32 i;

    moby->alpha = 0xFF;
    {
        vu0_q xy = vu0_pair_const_q(0x441DC000, 0x445A4000);
        vu0_q zw = vu0_pair_const_q(0x43FD8000, 0);

        station_boss_arena_center = vu0_join(xy, zw);
    }
    vars->handle = -1;
    func_00484A60(moby);
    func_L00_0065B7A8(0x75B1);
    moby_motion_set_collision_size(moby, 1.75f, 1.0f, 2.0f, 6.0f);
    moby_motion_set_speed_params(moby, 0.018000001f, 0.036000002f, 0.15f, 0.6f, 0.120000005f, 0.8000001f, 0.31000003f);
    moby_motion_set_turn_rates(moby, 0.011170108f, 0.011170108f, 0.50265485f);
    drive = &vars->drive;
    drive->f10 = 0.5f;
    drive->f14 = 2.0f;
    drive->flags |= 2;
    drive->flags &= ~8;
    drive->flags |= 0x100;
    moby_motion_set_anim_sets_pal(moby, station_boss_anim_sets, 0);
    moby_reaction_vars_setup(moby, -1, -1, 5, -1, 0xFFFF, 0xFFFF, -1, -1);
    target = &vars->target;
    target->f44 = 2.25f;
    target->f1C = 0x20;
    target->f1A = 1;
    health = &vars->health;
    health->f2C = 8;
    health->f30 = 0x14;
    health->f32_ = 0xE;
    health->f14 = 1.25f;
    health->flags |= 0x80;
    health->flags &= ~0x100;
    health->flags &= ~0x800000;
    health->flags &= ~0x400;
    health->flags &= ~0x20;
    health->f36 = 0;
    health->f3C = 1;
    health->f44 = 1;
    if (health->life < 2) {
        health->life = 3000;
        vars->health.left = (f32)vars->health.life;
    }
    moby_scale_damage_vars_by_difficulty(moby, station_boss_hero_defeat_count);
    station_boss_phase_health_floors[0] = (s32)((f32)health->life * 3.0f / 6.0f);
    station_boss_phase_health_floors[1] = (s32)((f32)health->life * 2.0f / 6.0f);
    station_boss_phase_health_floors[2] = (s32)((f32)health->life / 6.0f);
    station_boss_health_thresholds[0] = (s32)((f32)health->life * 5.0f / 6.0f);
    station_boss_health_thresholds[1] = (s32)((f32)health->life * 4.0f / 6.0f);
    station_boss_health_thresholds[2] = (s32)((f32)health->life * 3.0f / 6.0f);
    for (i = 0; i < 3; i++) {
        station_boss_phase_health_floors[i] /= 4;
        station_boss_health_thresholds[i] /= 4;
    }
    vars->health.life /= 4;
    vars->health.left = (f32)vars->health.life;
    for (i = 0; i < 3; i++) {
        if (vars->health.parts[i] < 2) {
            vars->health.parts[i] = 2;
        }
    }
    glow = &vars->glow;
    glow->f4 = 4.0f;
    glow->flags |= 4;
    moby->flags |= 0x10;
    vars->f610 = 0;
    func_L01_0056CA60(vars->path);
    moby->size = moby->class_->size * 1.875f;
    station_boss_revive(moby);
    moby->state_type = 0;
    vars->f730 = 0;
    vars->sides[0] = rand_below_pal(2);
    vars->sides[1] = rand_below_pal(2);
    vars->sides[2] = rand_below_pal(2);
    vars->sides[3] = rand_below_pal(2);
    vars->f810 = game_frame_count[0];
    vars->f808 = 1.0f;
}
