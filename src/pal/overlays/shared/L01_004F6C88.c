/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

/* The parts of a moby read here: its place, the object it belongs to and its axes. */
typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xB8 - 0x20];
    void *owner;
    u8 padBC[4];
    vu0_q basis[3];
} Moby;

/* What a vehicle can be asked for. */
typedef struct {
    u8 pad00[0x40];
    vu0_q *(*velocity)(void *);
} VehicleOps;

/* The vehicle's own data: how it stands and where its four feet are. */
typedef struct {
    f32 height;
    u8 pad04[8];
    f32 lift;
    u8 pad10[0xF];
    u8 fallFrames;
    u8 pad20[0x14];
    f32 fallSpeed;
    u8 pad38[2];
    u8 soundTimer;
    u8 pad3B[0x11];
    VehicleOps *ops;
    u8 pad50[0x78];
    s16 ground[4];
    u8 padD0[0x110];
    vu0_q offsets[4];
    u8 pad220[0x50];
    vu0_q feet[4];
    u8 landed[4];
    f32 depths[4];
    u8 pad2C4[0x14];
    f32 impact[4];
} Vars;

extern s32 timer_tick_byte(void *);
extern void func_00474368(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern vu0_q vector_limit_length(vu0_q, f32);
extern f32 walker_ground_height(vu0_q, s32 *, f32);
extern s32 walker_foot_above_deep_surface(Vars *, s32, s32 *);
extern void walker_clip_foot_target(Moby *, Vars *, vu0_q *);
extern void walker_foot_land_effects(Moby *, Vars *, s32, s32);
extern void walker_spawn_skid_dust(Moby *, Vars *, s32);

/* The smaller of two numbers. */
static __inline__ f32 least(f32 a, f32 b) {
    return b < a ? b : a;
}

/* Half of a number. */
static __inline__ f32 half(f32 a) {
    return a / 2.0f;
}

/* A vector laid flat. */
static __inline__ vu0_q flat(vu0_q v) {
    return vu0_set_z(v, vu0_const_x(0));
}

/* How far the body runs ahead of its feet: its velocity on the ground, scaled, two and a half units at most. */
static __inline__ vu0_q lead_of(const vu0_q *v, f32 scale) {
    return vector_limit_length(vu0_scale_xyz(flat(*v), vu0_float_x(scale)), 2.5f);
}

static __inline__ s32 below(f32 a, f32 b) {
    return a < b;
}

static __inline__ s32 above(f32 a, f32 b) {
    return b < a;
}

static __inline__ s32 up_to(f32 a, f32 b) {
    return a <= b;
}

/* Moves the four feet of a walking vehicle: each one hangs under the body and follows it, and lands where the ground is. */
void walker_update_airborne_feet(Moby *moby, Vars *vars) {
    vu0_q reach;
    vu0_q drift;
    vu0_q way;
    vu0_q point;
    vu0_q ones;
    s32 landed;
    vu0_q step;
    vu0_q wanted;
    s32 kind;
    s32 i;
    f32 fall_ratio;
    f32 rest_drop;
    f32 spread;
    f32 drop;
    f32 high;
    f32 ground;
    vu0_q *velocity = vars->ops->velocity(moby->owner);

    timer_tick_byte(&vars->soundTimer);
    if (vars->fallFrames < 2) {
        vars->fallFrames++;
        if (vars->fallFrames == 2) {
            *velocity = vu0_max_z(*velocity, vu0_load_x(vars->fallSpeed));
        } else {
            *velocity = vu0_max_z(*velocity, vu0_float_x(vars->fallSpeed * half(vars->fallFrames)));
        }
    }
    fall_ratio = fabs_asm(vu0_lane_z(*velocity)) / vars->fallSpeed;
    fall_ratio = least(fall_ratio, 1.0f);
    rest_drop = vars->height + vars->lift - 0.03f;
    if (vu0_lane_z(*velocity) > 0.0f) {
        fall_ratio *= fall_ratio;
        spread = lerp_float_pal(2.0f, 3.5f, fall_ratio);
        drop = lerp_float_pal(1.5f, rest_drop, fall_ratio);
        drift = *velocity;
        drift = lead_of(&drift, fall_ratio * -5.0f);
    } else {
        ground = collision_ground_height(moby->position, 0, 0, 0.5f, 8.0f);
        if (vu0_lane_z(moby->position) - ground < 1.5f) {
            vars->fallFrames = 1;
            func_00474368(moby, 2, -1);
        }
        fall_ratio *= 1.5f;
        fall_ratio = least(fall_ratio, 1.0f);
        fall_ratio *= fall_ratio;
        spread = lerp_float_pal(2.0f, 3.5f, fall_ratio);
        drop = lerp_float_pal(1.5f, rest_drop, fall_ratio);
        drift = *velocity;
        drift = lead_of(&drift, fall_ratio * 7.0f);
    }
    ones = vu0_ones();
    for (i = 0; i < 4; i++) {
        way = flat(*(vars->offsets + i));
        way = vu0_resize_word_by(&way, spread, &ones);
        way = vu0_set_z(way, vu0_load_x_spilled(-drop));
        point = vu0_add_xyz(vu0_turn_point(way, moby->basis, moby->position), drift);
        landed = vars->landed[i];
        way = point;
        if (landed != 0 && !(u8)above(vec_z(way), vu0_lane_z(*(vars->feet + i)))) {
            continue;
        }
        if (vu0_lane_z(*velocity) < 0.0f) {
            wanted = way;
            walker_clip_foot_target(moby, vars, &wanted);
            way = vu0_set_xy(way, wanted);
        }
        vars->landed[i] = 0;
        if (walker_foot_above_deep_surface(vars, i, 0) == 0) {
            vars->ground[i] = -1;
        }
        step = vu0_sub_xyz(way, *(vars->feet + i));
        reach = vector_limit_length(vu0_scale_lit(step, 0.6f), 0.90000004f);
        high = fabs_asm(vec_z(step));
        reach = vu0_add_z(reach, vu0_float_x(vu0_lane_z(*velocity)));
        reach = vu0_max_z(reach, vu0_float_x(-high));
        reach = vu0_min_z(reach, vu0_float_x(high));
        *(vars->feet + i) = vu0_add_xyz(*(vars->feet + i), reach);
        ground = walker_ground_height(*(vars->feet + i), &kind, drop + 1.5f);
        vars->depths[i] = ground;
        if ((u8)below(vec_z(*(vars->feet + i)), ground + 0.001f)) {
            *(vars->feet + i) = vu0_set_z(*(vars->feet + i), vu0_float_x(ground));
            if (vu0_lane_z(*velocity) < 0.0f) {
                vars->landed[i] = 1;
                vars->ground[i] = kind;
                vars->impact[i] = -vu0_lane_z(*velocity);
                walker_foot_land_effects(moby, vars, i, kind);
                walker_foot_land_effects(moby, vars, i, kind);
                if (vars->soundTimer == 0) {
                    sound_play_moby_pal(1, 0, moby);
                    vars->soundTimer = 8;
                }
            }
        } else if (kind == 14 && (u8)up_to(vec_z(*(vars->feet + i)), ground + 0.2f)) {
            walker_spawn_skid_dust(moby, vars, i);
        } else if (walker_foot_above_deep_surface(vars, i, &kind)) {
            vars->ground[i] = kind;
            if (walker_foot_above_deep_surface(vars, i, 0) == 0) {
                walker_foot_land_effects(moby, vars, i, kind);
                walker_foot_land_effects(moby, vars, i, kind);
            }
        }
    }
}
