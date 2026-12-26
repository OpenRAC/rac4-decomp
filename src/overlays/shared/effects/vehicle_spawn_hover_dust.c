/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x67];
    u8 state;
} Ground;

typedef struct {
    u8 pad000[0x2B0];
    Ground *moby;
    u8 pad2B4[0x34];
    f32 speed;
} Body;

typedef struct {
    u8 pad000[0x170];
    Body *body;
    u8 pad174[0xB8];
    f32 ground_z;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    u8 padB0[0x3140];
} Player;

s32 hover_dust_rise_time_min = 5;
extern s32 vehicle_dust_stay_frames_min[2];
extern s32 vehicle_dust_fall_frames_min[2];
s32 hover_dust_rise_time_max = 10;
extern s32 vehicle_dust_stay_frames_max[2];
extern s32 vehicle_dust_fall_frames_max[2];
extern Player hero_pointer_list_l05[];
extern s32 *hero_count_ptr;

extern s32 lerp_int(s32, s32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern f32 lerp_float(f32, f32, f32);
extern void particle_spawn_type2(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

/* The vector of two pairs of lanes. */
static __inline__ vu0_q pack(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* x, or 0 if it is negative. */
static __inline__ f32 at_least_0(f32 x) {
    return x > 0.0f ? x : 0.0f;
}

/* How far x is on the way from low to high. */
static __inline__ f32 fraction(f32 x, f32 low, f32 high) {
    return (x - low) / (high - low);
}

/* How near a height is to the ground: 1 on it, 0 at the range. */
static __inline__ f32 lowness(f32 height, f32 range) {
    return (range - at_least_0(height)) / range;
}

/* The square of the distance between two points. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q v = vu0_sub_xyz(a, b);

    v = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());
    saved[0] = v;
    return vu0_read_x(v);
}

/* The square of the distance from a point to the nearest player. */
static __inline__ f32 nearest_player(vu0_q point) {
    f32 best = 10000.0f;
    Player *player;
    s32 i;

    for (i = 0, player = &hero_pointer_list_l05[0]; i < *hero_count_ptr; player = &hero_pointer_list_l05[++i]) {
        f32 distance = distance2(player->position, point);

        if (distance < best) {
            best = distance;
        }
    }
    return best;
}

/* Spawns dust on the ground under a hovering vehicle, except in vehicle states 7, 8, 10 and 11.
   The lower it hovers and the nearer a player is, the more dust and the faster it moves. */
void vehicle_spawn_hover_dust(Moby *moby) {
    Vars *vars = moby->vars;
    Body *body = vars->body;
    vu0_q ground_point;
    f32 distance;
    f32 fade;
    f32 low_factor;
    f32 strength;
    s32 count;
    s32 i;

    if (body->speed <= 0.0f) {
        return;
    }
    if (body->moby->state == 7 || body->moby->state == 8 || body->moby->state == 10 || body->moby->state == 11) {
        return;
    }
    ground_point = vu0_add_xyz(vu0_set_z(moby->position, vu0_load_x(vars->ground_z)), pack(vu0_xy_const(0, 0), vu0_z_const(0x3E800000)));
    distance = nearest_player(ground_point);
    if (distance > 4096.0f) {
        return;
    }
    distance = sqrt_asm(distance);
    if (distance < 40.0f) {
        fade = 1.0f;
    } else {
        fade = 1.0f - fraction(distance, 40.0f, 64.0f);
    }
    low_factor = lowness(vu0_lane_z(moby->position) - vars->ground_z - 2.0f, 6.0f) * 0.5f;
    strength = low_factor * fade;
    if (strength < 0.0f) {
        return;
    }
    strength = strength < 1.0f ? strength : 1.0f;
    count = lerp_int(0, 10, strength);
    for (i = 0; i < count; i++) {
        f32 heading[2];
        vu0_q velocity;
        vu0_q drag;
        vu0_q *way = &velocity;
        vu0_q *slowing = &drag;
        vu0_q lanes;
        f32 angle;
        f32 speed;
        f32 size;
        s32 rise;
        s32 stay;
        s32 fall;
        s32 vf15;

        rise = rand_int(hover_dust_rise_time_min, hover_dust_rise_time_max);
        stay = (s32)(rand_range(vehicle_dust_stay_frames_min[0], vehicle_dust_stay_frames_max[0]) * strength) + 1;
        fall = rand_int(vehicle_dust_fall_frames_min[0], vehicle_dust_fall_frames_max[0]);
        angle = rand_angle();
        speed = lerp_float(0.05f, 0.125f, strength + rand_range(-0.1f, 0.1f));
        lanes = vu0_call_c60(angle, vf15);
        heading[0] = vec_x(lanes);
        heading[1] = vec_x(__builtin_prot3w(lanes));
        velocity = vu0_set_xyz(velocity, vu0_join(vu0_quad_floats(heading[1] * speed, heading[0] * speed), vu0_pair_const_q(0, 0)));
        size = lerp_float(0.0f, 1.0f, strength);
        size += rand_range(0.0f, 0.5f);
        velocity = vu0_set_w(velocity, vu0_w_float(size));
        drag = vu0_scale_xyz(velocity, vu0_lit_x(0.5f));
        drag = vu0_add_z(drag, vu0_float_x((rise + stay + fall) * 0.00041666667f));
        size = lerp_float(0.0f, 1.5f, strength);
        size += rand_range(0.0f, 0.5f);
        drag = vu0_set_w(drag, vu0_w_float(size));
        particle_spawn_type2(&ground_point, way, slowing, 0x50606870, 0x30A0C0C0, rise, stay, fall, 0x17);
    }
}
