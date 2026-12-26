/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x20];
    f32 height[4];
    f32 phase[4];
    f32 rate[4];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q matrix[3];
} Moby;

extern s32 multiplayer_match_mode, D_0021EE58;
f32 jump_pad_spark_rate_range[2] = {1.5f, 2.0f};
f32 jump_pad_spark_height_range[2] = {3.0f, 4.0f};
f32 rising_sparks_speed_range[2] = {1.0f, 4.0f};
f32 rising_sparks_size_range[2] = {0.1f, 0.3f};
s32 rising_sparks_colors[2] = {0x70002080, 0x7000FFFF};
s32 rising_sparks_lifetime_range[2] = {0x1E, 0x5A};
f32 rising_sparks_radius_range[2] = {0.1f, 0.75f};
extern s32 rising_sparks_spawn_odds;
extern vu0_q rising_sparks_base_velocity;
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern u8 *particle_spawn_type_3c(vu0_q, vu0_q, s32, f32, s32, u8, s32, s32, s32);

/* Moves the four sparks of the moby on and now and then throws a new one from a point of a circle around it, along its
 * up axis. place is read before it is set, as on the disc: only its w is left. */
void rising_sparks_update(Moby *moby) {
    f32 pair[2];
    vu0_q place, speed, from, way;
    s32 i, count, color, vf15;
    Vars *vars;
    f32 angle, radius, size;

    if (multiplayer_match_mode == 0 && D_0021EE58 == 1) {
        return;
    }
    vars = moby->vars;
    for (i = 0; i < 4; i++) {
        vars->phase[i] += vars->rate[i];
        if (vars->phase[i] >= 1.0f) {
            vars->phase[i] = 0.0f;
            vars->rate[i] = rand_range_pal(jump_pad_spark_rate_range[0], jump_pad_spark_rate_range[1]) * 0.020000001f;
            vars->height[i] = rand_range_pal(jump_pad_spark_height_range[0], jump_pad_spark_height_range[1]);
        }
    }
    if (rand_below_pal(rising_sparks_spawn_odds) == 0) {
        return;
    }
    way = rising_sparks_base_velocity;
    way = vu0_set_z(way, vu0_float_x(rand_range_pal(rising_sparks_speed_range[0], rising_sparks_speed_range[1]) * 0.020000001f));
    speed = vu0_turn(way, moby->matrix);
    angle = rand_angle_pal();
    radius = rand_range_pal(rising_sparks_radius_range[0], rising_sparks_radius_range[1]);
    vu0_sin_cos(angle, pair, vf15);
    place = vu0_set_xyz(place, vu0_pack(vu0_pair_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const(0, 0)));
    from = vu0_add_xyz(vu0_turn(place, moby->matrix), moby->position);
    count = (rand_int_pal(rising_sparks_lifetime_range[0], rising_sparks_lifetime_range[1]) * 5 + 2) / 6;
    size = rand_range_pal(rising_sparks_size_range[0], rising_sparks_size_range[1]);
    color = rand_below_pal(2) ? rising_sparks_colors[0] : rising_sparks_colors[1];
    particle_spawn_type_3c(from, speed, color, size, count, rand_below_pal(0xFF), 0, 0x40, 0);
}
