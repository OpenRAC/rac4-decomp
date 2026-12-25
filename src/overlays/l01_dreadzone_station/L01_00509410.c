/* cflags: -G16 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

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

typedef struct Vars {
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
} Vars;

typedef struct Moby {
    u8 pad0[0x24];
    Class *class_;
    u8 pad28[8];
    u8 alpha;
    u8 pad31[5];
    u16 flags;
    u8 pad38[0x31];
    u8 f69;
    u8 pad6A[6];
    f32 size;
    u8 pad74[0x38];
    Vars *vars;
} Moby;

extern vu0_q station_boss_arena_center;
extern s32 station_boss_hero_defeat_count;
s32 station_boss_phase_health_floors[4] = {0, 0, 0, 0};
s32 D_00222730[4] = {0, 0, 0, 0};
extern s32 game_frame_count[1];
extern u8 D_0039FFA8[];

extern s32 rand_below(s32);
extern void func_00484098(Moby *);
extern void func_004844E0(Moby *, void *, s32);
extern void func_00488870(Moby *, f32, f32, f32, f32);
extern void func_004888E0(Moby *, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_00488980(Moby *, f32, f32, f32);
extern void func_L00_00658440(s32);
extern void func_L01_0050A1A8(Moby *);
extern void func_L01_00569EA0(void *);
extern void func_L01_005917F0(Moby *, s32);
extern void func_L01_005B0B70(Moby *, s32, s32, s32, s32, s32, s32, s32, s32);

/* Sets up a large walking enemy: its place, speeds, target, health with the limits of its stages, and what its four sides carry. */
void func_L01_00509410(Moby *moby) {
    Vars *vars = moby->vars;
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
    func_00484098(moby);
    func_L00_00658440(0x75B1);
    func_00488870(moby, 1.75f, 1.0f, 2.0f, 6.0f);
    func_004888E0(moby, 0.0125f, 0.025f, 0.125f, 0.5f, 0.10000001f, 0.6666667f, 0.25833336f);
    func_00488980(moby, 0.0077570193f, 0.0077570193f, 0.41887906f);
    drive = &vars->drive;
    drive->f10 = 0.5f;
    drive->f14 = 2.0f;
    drive->flags |= 2;
    drive->flags &= ~8;
    drive->flags |= 0x100;
    func_004844E0(moby, D_0039FFA8, 0);
    func_L01_005B0B70(moby, -1, -1, 5, -1, 0xFFFF, 0xFFFF, -1, -1);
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
    func_L01_005917F0(moby, station_boss_hero_defeat_count);
    station_boss_phase_health_floors[0] = (s32)((f32)health->life * 3.0f / 6.0f);
    station_boss_phase_health_floors[1] = (s32)((f32)health->life * 2.0f / 6.0f);
    station_boss_phase_health_floors[2] = (s32)((f32)health->life / 6.0f);
    D_00222730[0] = (s32)((f32)health->life * 5.0f / 6.0f);
    D_00222730[1] = (s32)((f32)health->life * 4.0f / 6.0f);
    D_00222730[2] = (s32)((f32)health->life * 3.0f / 6.0f);
    for (i = 0; i < 3; i++) {
        station_boss_phase_health_floors[i] /= 4;
        D_00222730[i] /= 4;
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
    func_L01_00569EA0(vars->path);
    moby->size = moby->class_->size * 1.875f;
    func_L01_0050A1A8(moby);
    moby->f69 = 0;
    vars->f730 = 0;
    vars->sides[0] = rand_below(2);
    vars->sides[1] = rand_below(2);
    vars->sides[2] = rand_below(2);
    vars->sides[3] = rand_below(2);
    vars->f810 = game_frame_count[0];
    vars->f808 = 1.0f;
}
