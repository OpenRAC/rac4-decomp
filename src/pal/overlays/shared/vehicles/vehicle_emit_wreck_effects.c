/* cflags: -mvu0-use-vf0-vf2  */
#include "common.h"
#include "vu0.h"
#include "pal/effect_0041B550.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct { u8 net_id[0x2C8]; s32 detonate_time; } Vehicle;
typedef struct { u8 p0[0x67]; u8 f67; } Obj;

extern s32 level_game_time_pal[];
extern s32 rand_below_pal(s32);
extern f32 rand_range_pal(f32, f32);
extern void moby_joint_world_position_pal(Obj *, s32, vu0_q *);
extern void fire_burst_spawn_effects(vu0_q, vu0_q, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern s32 explosion_spawn(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);
extern s32 D_L00_00222390;
f32 vehicle_wreck_fire_min_size = 0.7f;
f32 D_L01_00220934 = -11.0f;
f32 vehicle_wreck_fire_rise_speed = 3.0f;


/* While the moby is in state 9 with time left, emits particles at three of its points and, at one picked at random, a small explosion. */
void vehicle_emit_wreck_effects(Vehicle *vehicle, Obj *moby, s32 choices, s32 *ids)
{
    s32 i;
    s32 burst;
    vu0_q point;
    vu0_q vel;
    f32 size;

    if (moby->f67 != 9) {
        return;
    }
    if (vehicle->detonate_time - 100 < level_game_time_pal[0]) {
        return;
    }
    burst = rand_below_pal(15) ? -1 : rand_below_pal(choices);
    vel = vu0_join(vu0_pair_const_q(0, 0), vu0_z_and_zero(vehicle_wreck_fire_rise_speed * 0.020000001f));
    for (i = 0; i < 3; i++) {
        size = rand_range_pal(vehicle_wreck_fire_min_size, vehicle_wreck_fire_min_size + 0.3f);
        moby_joint_world_position_pal(moby, ids[i], &point);
        fire_burst_spawn_effects(point, vel, -100000.0f, size, D_L01_00220934, 10, 2, 0, 2, 0x40, 0);
        fire_burst_spawn_effects(point, vel, -100000.0f, size, D_L01_00220934, 20, 2, 0, 2, 0x40, 0);
        if (burst == i) {
            explosion_spawn(*(PalEffectQuad *)&point, 0, 5, 0, 5, 10, 0, 0, 0.5f, 0.0f, 0.0f, 2.0f,
                0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                *(PalEffectQuad *)&D_L00_00222390);
        }
    }
}
