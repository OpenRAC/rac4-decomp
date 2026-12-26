/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 render;
    s32 color;
    u8 angle;
    u8 kind;
} Particle;

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

f32 fire_burst_flame_start_size = 0.3f;
f32 fire_burst_flame_end_size = 1.0f;
u8 fire_burst_flame_alpha = 0x30;
s32 fire_burst_alternate_texture_odds = 2;
extern u8 *D_00298A58__pal[];
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern Particle *particle_spawn_falling_flame(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern Particle *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern void particle_spawn_random_drift(vu0_q *);
extern void fire_burst_spark_spawn(vu0_q *);

/* The vector at an address. */
static __inline__ vu0_q get(const vu0_q *v) {
    return *v;
}

/* v with w. */
static __inline__ vu0_q vec_with_w(vu0_q v, f32 w) {
    return vu0_set_w(v, vu0_w_float(w));
}

/* Whether a point is more than 2 above a height. */
static __inline__ s32 is_above(vu0_q *p, f32 height) {
    return height + 2.0f < vu0_lane_z(*(const vu0_q *)p);
}

/* Spawns count sparks and smoke puffs of a fire burst around a point if it is near enough to be seen, and now and
 * then one of two ground effects below it. */
void fire_burst_spawn_effects(vu0_q position, vu0_q velocity, s32 life, f32 ground, f32 radius, f32 spin, s32 rays, s32 rings,
                        s32 count, s32 size, s32 smoke) {
    vu0_q p, v;
    vu0_q way;
    vu0_q sphere = vec_with_w(position, radius + radius);
    s32 i;
    f32 range;
    Particle *spark;

    range = 128.0f;
    if (size > 64) {
        range = size;
    }
    if (camera_test_sphere(sphere, range, 0) < 0) {
        return;
    }
    if (count > 0) {
        for (i = count; i != 0; i--) {
            vector_random_speed_pal(&p, radius * 0.15f, radius * 0.4f);
            way = 0;
            p = vu0_add_xyz(p, position);
            v = 0;
            way = vu0_add_xyz(way, get(&velocity));
            v = way;
            if (smoke == 0 || rand_below_pal(smoke)) {
                spark = particle_spawn_falling_flame(&p, &v, (life * 5 + 2) / 6, 0x808080, rand_int_pal(-5, 5), fire_burst_flame_alpha, 0, 0,
                                      fire_burst_flame_start_size * radius * 210000.0f, fire_burst_flame_end_size * radius * 210000.0f, rand_range_pal(spin * 0.000400000019f, -0.000800000038f));
                if (spark != 0) {
                    spark->kind = (size >> 5) * 16 + 2;
                    if (smoke == 0 && rand_below_pal(fire_burst_alternate_texture_odds)) {
                        spark->texture = D_00298A58__pal[91][0];
                        spark->render = 0x48;
                    } else {
                        spark->texture = D_00298A58__pal[91][4];
                        spark->render = rand_below_pal(4) ? 0x44 : 0x48;
                    }
                }
            } else {
                Particle *puff;

                radius *= 0.8f;
                puff = particle_spawn_size_color_blend(&p, &v, (life * 5 + 2) / 6, rand_int_pal(-1, 2), 0x7F407FFF, 0x407FFF,
                                     fire_burst_flame_end_size * radius * 210000.0f, fire_burst_flame_end_size * radius * 210000.0f, rand_range_pal(spin * 1.5f, spin), 0);
                if (puff != 0) {
                    puff->kind = (size >> 5) * 16 + 2;
                    puff->texture = D_00298A58__pal[97][3];
                }
            }
        }
    }
    if (ground == -100000.0f || (u8)is_above(&position, ground)) {
        if (rays != 0 && !rand_below_pal(10 - rays)) {
            fire_burst_spark_spawn(&position);
        }
        if (rings != 0 && !rand_below_pal(20 - rings)) {
            particle_spawn_random_drift(&position);
        }
    }
}
