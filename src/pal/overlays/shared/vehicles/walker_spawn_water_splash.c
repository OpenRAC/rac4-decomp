/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x8C];
    u8 *sprite;
} ParticleTable;

typedef struct {
    u8 pad00[0x2C8];
    s32 detonate_time;
} Vehicle;

typedef struct {
    u8 pad00[8];
    Vehicle *(*get)(void *);
} VehicleOps;

typedef struct {
    u8 pad00[0x4C];
    VehicleOps *ops;
} VehicleVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x12];
    s16 radius;
    u8 pad34[0x78];
    VehicleVars *vars;
    u8 padB0[8];
    void *target;
} VehicleMoby;

extern ParticleTable particle_texture_table;
extern s32 draw_camera;
extern s32 effect_sphere_is_visible(s32 *, vu0_q *, f32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern vu0_q vector_random_in_box(f32);
extern void water_ripple_spawn(vu0_q *, s32, s32, f32, f32);
extern void particle_spawn_drifting_puff_pal(vu0_q *, f32 *, s32, f32, f32);
extern u8 *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, s32, f32, f32, f32);

/* Spawns rings, ripples and flying droplets around a point offset from a vehicle that is in view. */
void walker_spawn_water_splash(VehicleMoby *moby, vu0_q *offset, s32 ripples, s32 droplets, s32 rings) {
    f32 heading[2];
    vu0_q position;
    vu0_q velocity;
    vu0_q pair;
    f32 scale;
    s32 i;
    s32 vf15;
    s32 j;
    s32 k;
    u32 side;
    f32 angle;
    f32 speed;
    f32 up;
    f32 spread;
    f32 x;
    f32 y;
    u8 *particle;

    if (effect_sphere_is_visible(&draw_camera, &moby->position, moby->radius, 5.0f) == -1) {
        return;
    }
    scale = lerp_float_pal(3.0f, 7.0f, (moby->vars->ops->get(moby->target)->detonate_time - 0x64) / 80.0f);
    for (i = 0; i < rings; i++) {
        {
            vu0_q at = moby->position;
            position = vu0_add_xyz(*offset, at);
        }
        water_ripple_spawn(&position, 3, 0, rand_range_pal(scale * 0.75f, scale * 1.25f), 1.025f);
    }
    for (j = 0; j < ripples; j++) {
        position = vu0_add_xyz(moby->position, *offset);
        pair = vector_random_in_box(0.3f);
        position = vu0_add_xy(position, pair);
        particle_spawn_drifting_puff_pal(&position, (f32 *)offset + 2, -1, rand_range_pal(0.3f, 0.6f) * scale * 0.5f, 5250.0f);
    }
    for (k = 0; k < droplets; k++) {
        vu0_q *vp = &velocity;
        vu0_q *pp = &position;
        angle = rand_angle_pal();
        speed = rand_range_pal(0.040000003f, 0.10000001f);
        vu0_sin_cos(angle, heading, vf15);
        x = heading[0] * speed;
        y = heading[1] * speed;
        up = rand_range_pal(0.080000006f, 0.14000002f);
        velocity = vu0_join(vu0_xy_floats(y, x), vu0_z_float(up));
        spread = vec_x(velocity) * 8.0f;
        up = -rand_range_pal(0.0f, 0.2f);
        pair = vu0_join(vu0_quad_floats(spread, spread), vu0_z_float(up));
        position = vu0_add_xyz(moby->position, pair);
        particle = particle_spawn_size_color_blend(pp, vp, (rand_int_pal(0x3C, 0x78) * 5 + 2) / 6, 2, 0x80808080, 0x808080, 0,
                                 0.3f * 210000.0f, rand_range_pal(0.3f * 0.5f, 0.3f) * 210000.0f, 10.0f);
        if (particle != 0) {
            particle[3] = 0x44;
            particle[2] = *particle_texture_table.sprite;
        }
    }
}
