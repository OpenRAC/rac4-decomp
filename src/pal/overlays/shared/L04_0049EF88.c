/* cflags: @divpad -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_04.h"
#include "names/pal/levels.h"

/* What the vehicle does at the moment. The smoke reads how fast it goes. */
typedef struct {
    u8 pad0[0x250];
    vu0_q velocity;
    u8 pad260[0x2B8 - 0x260];
    s32 driver; /* 0: no smoke at all */
    u8 pad2BC[0x2F0 - 0x2BC];
    f32 speed; /* along its front, negative when it drives back */
} Vehicle;

typedef struct {
    u8 pad0[0x2D0];
    Vehicle *data;
    u8 pad2D4[0x2E0 - 0x2D4];
    f32 f2E0; /* how hard it turns */
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad0[0x16C];
    u8 *f16C;
} ParticleTextureTable;

extern s32 is_multiplayer[1];

/* The places of the three exhausts on the vehicle. */
extern vu0_q hover_vehicle_exhaust_points[];
vu0_q *hover_vehicle_exhaust_points_ptr = hover_vehicle_exhaust_points;

extern ParticleTextureTable D_00295558;

/* Random numbers from the first value to the second. */
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);

/* Three kinds of particles: a spark, a small cloud and a cloud that grows. */
extern u8 *particle_spawn_smoke_puff(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);
extern void particle_spawn_growing(vu0_q *, vu0_q *, s32, s32, f32, s32);
extern u8 *particle_spawn_drifting_smoke(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, s32, s32);

/*
 * A direction without its height: only the part along the ground counts for
 * the way the smoke is blown.
 */
static __inline__ void flat(vu0_q *out, vu0_q v) {
    *out = v;
    *out = vu0_set_z(*out, vu0_const_x(0));
}

/*
 * A third of a number, for a frame of 1/50 second: 1.2 times what it is
 * at 60 frames a second.
 */
static __inline__ f32 third(f32 x) {
    return x * (0.33333334f * 1.2f);
}

/*
 * A color from its red, blue and opacity; green is red.
 */
static __inline__ s32 grey(s32 red, s32 blue, s32 alpha) {
    s32 color = (blue << 16) | ((red << 8) | (alpha << 24));

    return color | red;
}

/*
 * A time in frames at 60 frames a second as frames at 50, rounded.
 */
static __inline__ s32 frames_at_50(s32 frames) {
    return (frames * 5 + 2) / 6;
}

/*
 * Half of a vector.
 */
static __inline__ vu0_q halved(vu0_q v) {
    return vu0_scale_lit(v, 0.5f);
}

/* Smoke behind the three exhausts of a vehicle, thicker the faster it moves and turns; at speed sparks fly off too. */
void hover_vehicle_spawn_exhaust_smoke(Moby *moby) {
    Vars *vars = moby->vars;
    Vehicle *data = vars->data;
    f32 power;
    vu0_q way;
    vu0_q drift;
    s32 i;

    if (data->driver == 0) {
        return;
    }
    {
        f32 top = 0.33333334f * 1.2f;
        power = fabs_asm(data->speed) / top + fabs_asm(vars->f2E0) * 200.0f;
    }
    power = power < 1.0f ? power : 1.0f;
    power = power > 0.4f ? power : 0.4f;
    flat(&way, moby->basis[0]);
    vu0_normalize(&way);
    {
        f32 z = vu0_lane_at((f32 *)&data->velocity + 2);
        drift = halved(data->velocity);
        drift = vu0_set_z(drift, vu0_float_x(z * 0.25f));
    }
    for (i = 0; i < 3; i++) {
        vu0_q point = vu0_turn_point(hover_vehicle_exhaust_points_ptr[i], moby->basis, moby->position);
        vu0_q speed = vu0_sub_xyz(drift, vu0_scale_xyz(way, vu0_float_x(third(power) * 0.3f)));
        s32 shade = rand_int_pal(16, 32);
        s32 color = grey(shade, shade + 8, 0x7F);
        s32 spin = rand_int_pal(0, 2) - 1;

        particle_spawn_drifting_smoke(&point, 0.05f, 0.8f, 1.01f, rand_range_pal(0.25f, 0.4f) * 210000.0f, spin, &speed, color, 0);
        if (power > 0.5f) {
            point = vu0_sub_xyz(point, vu0_scale_lit(data->velocity, 0.333f));
        } else {
            point = vu0_sub_xyz(point, halved(data->velocity));
        }
        shade = rand_int_pal(32, 64);
        color = grey(shade, shade, 0x40);
        particle_spawn_growing(&point, &speed, color, 0x101010, rand_range_pal(0.5f, 0.75f) * 210000.0f, frames_at_50(rand_int_pal(15, 20)));
        if (power > 0.5f) {
            point = vu0_sub_xyz(point, vu0_scale_lit(data->velocity, 0.333f));
            shade = rand_int_pal(18, 36);
            color = grey(shade, shade + 8, 0x7F);
            spin = rand_int_pal(0, 2) - 1;
            particle_spawn_drifting_smoke(&point, 0.1f, 0.85f, 1.02f, rand_range_pal(0.3f, 0.5f) * 210000.0f, spin, &speed, color, 0);
            if (is_multiplayer[0] != 1 && data->speed > 0.0f && power > 0.7f) {
                vu0_q step;
                s32 size = i != 2 ? 30 : 45;
                s32 grow = i != 2 ? -10 : -15;
                s32 j;

                step = speed = vu0_scale_lit(data->velocity, 0.95f);
                vu0_normalize(&step);
                step = vu0_scale_xyz(vu0_scale_lit(step, 0.08f), vu0_float_x(power * 2.0f - 1.0f));
                for (j = 0; j < 6; j++) {
                    u8 *puff;

                    point = vu0_sub_xyz(point, step);
                    puff = particle_spawn_smoke_puff(&point, &speed, 0x30FFFFFF, 0x288F8F8F, 2, size, grow, 1);
                    if (puff != 0) {
                        puff[2] = D_00295558.f16C[0];
                    }
                    size = (s32)(size * 0.8f);
                }
            }
        }
    }
}
