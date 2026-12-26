/* cflags: @divpad -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf7  */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

#ifndef MIN
#define MIN(a, b) min_f(a, b)
#endif
#ifndef MAX
#define MAX(a, b) max_f(a, b)
#endif
#define CLAMP(x, lo, hi) MAX(MIN(x, hi), lo)
#define ABSF(x) fabs_asm(x)
typedef union { vu0_q q; f32 f[4]; } Vec;
typedef struct { f32 x, y, z, w; } Axes;
typedef struct { f32 sine, cosine; } SinCos;
typedef struct { u8 pad0[0x50]; } HitQuery;
typedef struct { vu0_q f0; u8 pad10[0x30]; } LedgeHit;
typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x34];
    u8 anim_id;
    u8 pad55[0x67];
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
    vu0_q fF0;
} Moby;

struct Hero;
typedef struct { f32 rate; } TickScale;
typedef struct {
    u8 pad0[0x38];
    void (*f38)(struct Hero *);
    void (*set_state)(struct Hero *, s32, s32, s32, s32);
} HeroMethods;
typedef struct { f32 x, y, z; u8 padC[0x38]; f32 strength, damping; u8 pad4C[0x64]; } Joint;
typedef struct { u8 pad0[0x18]; f32 f18; } HeroAim;
typedef struct { u8 pad0[0x1D4]; s32 f1D4; } HeroPad;
typedef struct { s32 count; u8 pad4[0xC]; Vec points[1]; } Path;
typedef struct { u8 pad0[0x10]; Path *path; u8 pad14[4]; s32 f18; u8 pad1C[4]; } GrindRail;
typedef struct { u8 pad0[0x10]; u8 f10; u8 pad11[0xB]; Moby *f1C; } Sound;
typedef struct { u8 pad0[0x2E]; s8 f2E; } Gadget;
typedef struct { u8 pad0[0x18]; s32 end_frame; u8 pad1C[0x10]; } HeroAttackTiming;
typedef struct { u8 pad0[0xC]; s32 fC; u8 pad10[0x290]; } PlayerStats;
typedef struct { u8 pad0[0xA8]; u8 fA8[0x100]; } GameSettings;

typedef struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0x88];
    Vec position;
    Vec rotation;
    f32 fC0;
    f32 fC4;
    u8 padC8[0x28];
    vu0_q fF0;
    f32 f100;
    f32 f104;
    f32 f108;
    u8 pad10C[0x24];
    vu0_q velocity;
    u8 pad140[0x10];
    Vec f150;
    Vec f160;
    vu0_q f170;
    u8 pad180[0x20];
    vu0_q f1A0;
    f32 f1B0;
    f32 f1B4;
    u8 pad1B8[0x4C];
    f32 radius;
    u8 pad208[0x68];
    vu0_q down;
    vu0_q ground_position;
    u8 pad290[0x38];
    f32 ground_height;
    f32 height_above_ground;
    u8 pad2D0[0xC];
    f32 f2DC;
    u8 pad2E0[0x4];
    f32 f2E4;
    u8 pad2E8[0x16];
    s16 airborne_frames;
    u8 pad300[0x60];
    s32 f360;
    u8 pad364[0xC];
    s32 state_frames;
    s32 f374;
    s32 f378;
    s32 f37C;
    u8 pad380[0x20];
    s16 no_collision_timer;
    u8 pad3A2[0x10];
    s16 respawn_timer;
    u8 pad3B4[0x6];
    s16 input_lock_timer;
    u8 pad3BC[0x26];
    s16 platform_turn_block_timer;
    u8 pad3E4[0x10];
    s32 f3F4;
    u8 pad3F8[0x2A];
    s16 hit_immunity_timer;
    u8 pad424[0x13];
    u8 f437;
    u8 pad438[0x8];
    Vec rail_position;
    u8 pad450[0x30];
    vu0_q next_rail_position;
    vu0_q rail_jump_target;
    Path *rail;
    s32 rail_point;
    f32 rail_t;
    u8 pad4AC[0x4];
    s32 rail_off_frames;
    f32 rail_speed;
    s32 rail_direction;
    f32 rail_yaw;
    f32 rail_pitch;
    s32 rail_loops;
    f32 rail_yaw_offset;
    s32 f4CC;
    s32 is_switching_rail;
    Path *next_rail;
    s32 next_rail_point;
    f32 next_rail_t;
    s32 next_rail_loops;
    f32 rail_slope_speed;
    s32 rail_switch_frames;
    s32 rail_slope_state;
    f32 rail_base_speed;
    u8 pad4F4[0x10];
    s32 rail_jump_targeted;
    u8 pad508[0x4];
    f32 rail_hit_speed;
    f32 rail_lean;
    f32 rail_lean_velocity;
    u8 pad518[0x4];
    f32 rail_snap_step;
    u8 pad520[0x18];
    s32 rail_falling_frames;
    s16 rail_turn_direction;
    u8 pad53E[0xB6];
    s16 strafe_timer;
    u8 pad5F6[0x2];
    f32 strafe_move_heading;
    u8 pad5FC[0x44];
    f32 anim_speed;
    u8 pad644[0x4];
    s32 anim_flags;
    s32 f64C;
    u8 pad650[0x8];
    f32 anim_frame;
    u8 pad65C[0x224];
    Joint joints[4];
    u8 padB40[0xC40];
    f32 target_speed;
    f32 speed;
    u8 pad1788[0x8];
    vu0_q target_direction;
    f32 target_yaw;
    u8 pad17A4[0x4];
    f32 turn_angle;
    u8 pad17AC[0x64];
    vu0_q input_direction;
    vu0_q push_back_direction;
    u8 pad1830[0x4];
    s32 f1834;
    s32 has_input;
    f32 input_yaw;
    f32 push_back_yaw;
    u8 pad1844[0x8];
    s16 attack_index;
    u8 pad184E[0x122];
    vu0_q f1970;
    u8 pad1980[0x30];
    f32 camera_heading;
    u8 pad19B4[0x12C];
    s32 view_mode;
    u8 pad1AE4[0x12C];
    Vec scripted_walk_target;
    vu0_q scripted_walk_direction;
    u8 pad1C30[0x4];
    s32 teleport_pending;
    s32 teleport_delay_frames;
    Moby *teleport_destination;
    u8 pad1C40[0x8];
    s32 float_idle_delay;
    u8 pad1C4C[0xB4];
    f32 lowest_height;
    u8 pad1D04[0x8];
    u8 jump_landed_frames;
    u8 pad1D0D[0x93];
    vu0_q f1DA0;
    vu0_q ledge_edge;
    u8 pad1DC0[0x10];
    f32 ledge_start_height;
    u8 pad1DD4[0x1C];
    f32 smoothed_stick_axes;
    u8 pad1DF4[0xC];
    f32 position_spring_velocity;
    u8 pad1E04[0x2C];
    s32 bubble_timer;
    u8 pad1E34[0x8];
    f32 float_vertical_velocity;
    u8 pad1E40[0xA];
    s16 water_burst_timer;
    u8 pad1E4C[0x34];
    f32 fall_gravity;
    u8 pad1E84[0x4];
    f32 fall_spin_rate_x;
    f32 fall_spin_rate_y;
    f32 fall_spin_target_x;
    f32 fall_spin_target_y;
    f32 glide_spring_velocity;
    u8 pad1E9C[0x4];
    f32 grapple_pull_speed;
    Moby *grapple_target;
    u8 pad1EA8[0x4];
    f32 grapple_arrive_frames;
    f32 grapple_distance;
    s32 grapple_arriving;
    u8 pad1EB8[0x4];
    f32 pull_rope_length;
    f32 pull_rope_target_length;
    u8 pad1EC4[0x4C];
    Moby *gadget_target;
    u8 pad1F14[0x5C];
    s32 f1F70;
    u8 pad1F74[0x395];
    u8 f2309;
    u8 pad230A[0xE];
    s32 weapon_id;
    u8 pad231C[0x2A8];
    f32 time_scale;
    u8 pad25C8[0x4];
    s32 state;
    s32 substate;
    u8 pad25D4[0x4];
    s32 previous_state;
    u8 pad25DC[0x4];
    s32 previous_state_frames;
    u8 pad25E4[0x74];
    u8 f2658;
    u8 gravity_mode;
    u8 pad265A[0x8];
    u8 f2662;
    u8 pad2663[0x1];
    u8 item_switch_blocked;
    u8 pad2665[0x8];
    u8 is_local;
    u8 pad266E[0x67A];
    f32 view_camera_yaw;
    u8 pad2CEC[0x4];
    vu0_q view_camera_basis;
    u8 pad2D00[0x30];
    s32 f2D30;
    u8 pad2D34[0x8];
    s32 f2D3C;
    u8 pad2D40[0xC8];
    f32 stick_amount;
    u8 pad2E0C[0x10];
    f32 f2E1C;
    u8 pad2E20[0x14];
    s16 f2E34;
    u8 pad2E36[0x1E];
    s16 dash_cooldown;
    u8 pad2E56[0x78];
    u8 crouch_throwing;
    u8 pad2ECF[0x1];
    u8 crouch_kept;
    u8 pad2ED1[0x1F];
    Moby *moby;
    u8 pad2EF4[0x8];
    HeroAim *view_camera;
    HeroPad *pad;
    u8 pad2F04[0xC];
    s32 player_index;
    u8 pad2F14[0xAC];
    f32 speed_scale;
} Hero;

extern TickScale hero_motion_rate_scale;
extern TickScale seconds_per_frame;
extern TickScale seconds_per_frame_squared;
typedef struct { s32 v; } S4;
extern S4 D_0021EE28;
typedef struct { s32 v; } S5;
extern S5 is_online_game;
extern s32 grind_rail_count;
extern GrindRail *grind_rails;
extern s32 D_002212B0[2];
extern f32 D_00229C98[];
extern Moby *found_mobys[];
extern f32 hero_gait_speed_bands[][4];
extern HeroAttackTiming hero_attack_timings[];
extern u8 hero_swim_anim_speeds[];
extern const f32 D_003D4270[];
extern PlayerStats hero_stats[];
extern GameSettings game_settings;

extern s32 rumble_start_id(u32, void *);
extern s32 timer_tick(s32 *);
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_distance(f32, f32);
extern Sound *sound_from_handle(s16);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 quadratic_solve(f32 *, f32 *, f32, f32, f32);
extern void damage_record_init(void *, Moby *, s32, vu0_q, f32);
extern void moby_damage_sphere(Moby *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern void moby_damage_queue_hit(Moby *, Moby *, s32, f32, vu0_q, vu0_q);
extern f32 math_approach(f32 *, f32, f32);
extern f32 game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern void vector_spring(vu0_q *, vu0_q *, f32 *, f32, f32, f32);
extern f32 angle_sub_directed(f32, f32, s32);
extern f32 angle_approach_directed(f32, f32, f32 *, s32);
extern f32 angle_spring_step(f32 *, f32, f32 *, f32, f32, f32, s32);
extern s32 moby_is_crate(Moby *);
extern void particle_spawn_falling_drop(vu0_q *, vu0_q *, s32, f32, f32);
extern void *particle_spawn_over_floor(vu0_q *, vu0_q *, s32, f32, f32);
extern s32 step_index(Path *, s32, s32, s32);
extern s32 path_step_point_by_distance(Path *, vu0_q *, s32 *, f32 *, f32, s32);
extern s32 path_project_point(Path *, vu0_q *, vu0_q *, s32 *, f32 *, s32, f32, f32, f32);
extern void sound_stop_handle(s32);
extern s32 sound_play_class_on_moby(s32, s32, Moby *, s32);
extern vu0_q vector_limit_length_xy(vu0_q, f32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void stick_axes_update(Hero *, Axes *, f32 *, f32);
extern f32 anim_blend_table_value(Hero *, void *, s32);
extern void hero_rotate_about_center(Hero *, f32, f32, f32);
extern void hero_spawn_water_ripple(Hero *, s32, s32);
extern void hero_spawn_wake_puffs(Hero *, s32, s32);
extern void hero_emit_gray_particles(Hero *, s32, s32);
extern void hero_spawn_particle_burst(Hero *, s32, s32, s32);
extern s32 hero_find_ledge(Hero *, vu0_q *, vu0_q *, void *);
extern s32 hero_anim_passed_frame(Hero *, f32);
extern void hero_read_stick_movement(Hero *, s32, f32);
extern void hero_update_target_speed(Hero *);
extern void hero_rotate(Hero *, f32, f32, f32);
extern void hero_turn_to_heading(Hero *, s32, f32, f32, f32);
extern void hero_approach_speed(Hero *, f32, f32);
extern void hero_set_velocity_from_speed(Hero *, f32);
extern void hero_set_velocity_in_direction(Hero *, vu0_q *);
extern void hero_slide_off_steep_slope(Hero *);
extern void hero_block_steep_ground(Hero *, s32);
extern void hero_steer_velocity(Hero *, f32);
extern void hero_update_vertical_speed(Hero *);
extern void hero_update_ground_movement(Hero *);
extern void hero_pick_lock_on_target(Hero *, f32, f32, f32);
extern void hero_update_joint_leans(Hero *);
extern void hero_brake_ground_velocity(Hero *, f32);
extern f32 hero_local_heading(Hero *, vu0_q *, s32);
extern void hero_keep_loop_sound(Hero *, s32, Moby *, s32);
extern void hero_teleport(Hero *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern void hero_stop_before_drop(Hero *, f32, f32, f32);
extern void hero_spawn_rising_particles(Hero *);
extern void hero_throw_held_item(Hero *);
extern void hero_update_float_height(Hero *);
extern void hero_set_anim(Hero *, s32, s32, f32, s32);
extern void hero_apply_gravity(f32, Hero *, vu0_q *, vu0_q *);
extern void hero_project_to_ground_plane(Hero *, vu0_q *, vu0_q *);
extern f32 hero_get_ground_speed(Hero *, vu0_q *);
extern f32 hero_get_point_height(Hero *, vu0_q *);
extern void hero_set_point_height(Hero *, vu0_q *, vu0_q *, f32);
extern void hero_set_ground_length(Hero *, vu0_q *, vu0_q *, f32);
extern s32 func_005271C0(Hero *);
extern void hero_update_standing(Hero *);
extern void hero_update_walking(Hero *);
extern void hero_air_update(Hero *);
extern void hero_swing_update(Hero *);
extern void hero_jump_attack_update(Hero *);
extern void hero_melee_attack_update(Hero *);
extern void hero_melee_attack_boosted_update(Hero *);
extern void func_0052F450(Hero *);
extern void hero_swim_update(Hero *);
extern Gadget *weapon_def_get(s32, s32);
extern s32 coll_sphere_mobys(vu0_q *, s32, Moby *, f32, void *);
extern s32 moby_is_hero_rammable(Moby *);

/* Returns the smaller of a and b. */
static __inline__ f32 min_f(f32 a, f32 b) { return a > b ? b : a; }
/* Returns the larger of a and b. */
static __inline__ f32 max_f(f32 a, f32 b) { return a < b ? b : a; }
/* The length of v. */
static __inline__ f32 vec_length(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* Returns the length of v (x, y, z) as a vector register value. */
static __inline__ vu0_q length_s(vu0_q v) {
    vu0_q saved[2];
    return vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved);
}
/* Returns the distance from b to a as a vector register value. */
static __inline__ vu0_q distance_q(const vu0_q *a, const vu0_q *b) {
    return length_s(vu0_sub_xyz(*a, *b));
}
/* Returns the length of v in the xy plane. */
static __inline__ f32 vec_length_xy(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* Returns the dot product of the x, y and z of a and b. */
static __inline__ f32 vec_dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    saved[0] = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), &saved[0]);
    return vu0_read_x(saved[0]);
}

/* Returns the squared distance between a and b. */
static __inline__ f32 vec_distance_sq(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    saved[0] = vu0_sum_slot_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones(), &saved[0]);
    return vu0_read_x(saved[0]);
}

/* Stores the vector a in v. */
static __inline__ void vec_copy(vu0_q *v, vu0_q a) { *v = a; }
/* Returns a minus b on x, y and z. */
static __inline__ vu0_q vec_sub(vu0_q a, vu0_q b) { return vu0_sub_xyz(a, b); }

/* vu0_set_z and vu0_set_xyz with the new lanes as the first argument: a call that makes them runs before the vector is read. */
static __inline__ vu0_q vec_set_z(vu0_q lane, vu0_q v) {
    return vu0_set_z(v, lane);
}

/* Returns v with its x, y and z taken from a. */
static __inline__ vu0_q vec_set_xyz(vu0_q a, vu0_q v) {
    return vu0_set_xyz(v, a);
}

/* Returns v with its w lane set to w. */
static __inline__ vu0_q vec_set_w(vu0_q v, f32 w) {
    return vu0_set_w(v, vu0_w_float(w));
}

/* Returns v with its z lane zeroed. */
static __inline__ vu0_q set_z(vu0_q v, s32 z) { return vec_set_z(vu0_const_x(0x00000000), v); }
/* vec_polar(angle, length): (cos, sin, 0, 0) of angle times length. */
static __inline__ vu0_q polar_q(vu0_q lanes, f32 length) {
    f32 pair[4];
    vu0_lanes_xy(lanes, pair);
    return vu0_pack(vu0_pair_floats(pair[1] * length, pair[0] * length), vu0_pair_const(0, 0));
}
#define vec_polar(angle, length) __extension__({ f32 length_ = (length); polar_q(vu0_call_c60(angle, vf15), length_); })

/* Returns a minus b, with the arguments given in the order b, a. */
static __inline__ vu0_q sub_from(vu0_q b, vu0_q a) { return vu0_sub_xyz(a, b); }
/* Solves for the times of motion with acceleration a, speed b and offset c; returns the solver's
   count of roots. */
static __inline__ s32 solve_time(f32 *t0, f32 *t1, f32 a, f32 b, f32 c) { return quadratic_solve(t0, t1, a * 0.5f, b, c); }

/* (x, y, 0, 0) from two float words. */
#define vec_const(x, y)                                \
    __extension__({                                    \
        vu0_q xy_ = vu0_pair_const_q(x, y);            \
        vu0_q zw_ = vu0_pair_const_q(0, 0);            \
        vu0_join(xy_, zw_);                            \
    })

/* The heading of v in the xy plane. */
static __inline__ f32 vec_angle_xy(vu0_q v) {
    return math_atan2(vec_x(v), vec_y(v));
}

/* The heading from b to a in the xy plane. */
static __inline__ f32 vec_heading(vu0_q a, vu0_q b) {
    return math_atan2(vec_x(a) - vec_x(b), vec_y(a) - vec_y(b));
}

/* The strength and damping of a joint's spring. */
static __inline__ void set_gains(Hero *p, s32 joint, f32 strength, f32 damping) {
    p->joints[joint].strength = strength;
    p->joints[joint].damping = damping;
}

/* Stops the sound in handle when it still plays on moby. */
static __inline__ void stop_sound(s32 *handle, Moby *moby) {
    Sound *sound = sound_from_handle(*handle);
    if (sound != 0 && moby == sound->f1C && sound->f10 != 0) {
        sound_stop_handle(*handle);
        *handle = -1;
    }
}

/* A rate per second squared, a speed or an acceleration, scaled to this frame. */

/* Returns rate times value times step. */
static __inline__ f32 scaled(f32 rate, f32 value, f32 step) { return rate * value * step; }
/* Returns a divided by b. */
static __inline__ f32 ratio(f32 a, f32 b) { return a / b; }

/* Returns whether the hero is in state 1 or 0x1D, or one of two flag bytes is set. */
static __inline__ s32 is_waiting(Hero *p) {
    s32 r = p->state == 1 || p->state == 0x1D || p->crouch_throwing != 0 || p->crouch_kept != 0;
    return (u8)r;
}
/* Returns whether a is greater than b. */
static __inline__ s32 more(f32 a, f32 b) { s32 r = a > b; return (u8)r; }
/* Returns whether a is less than b. */
static __inline__ s32 less(f32 a, f32 b) { s32 r = a < b; return (u8)r; }
typedef struct { u8 f; } Flag;
/* Returns whether the hero is below the rail position while the rail switch has run for at most
   0x30 frames. */
static __inline__ s32 is_below_hop(Hero *p) {
    Flag r;
    r.f = 0;
    if (vec_z(p->position.q) < vec_z(p->rail_position.q)) {
        r.f = p->rail_switch_frames < 0x31;
    }
    return r.f;
}
/* Returns whether the hero is below the rail position and less than 1 unit above the ground. */
static __inline__ s32 is_below_rail(Hero *p) {
    s32 r = 0;
    if (vec_z(p->position.q) < vu0_lane_z(p->rail_position.q) && p->height_above_ground < 1.0f) {
        r = 1;
    }
    return (u8)r;
}
/* Returns whether the hero is below its tracked lowest height. */
static __inline__ s32 is_below_start(Hero *p) { s32 r = vu0_lane_z(p->position.q) < p->lowest_height; return (u8)r; }

/* Runs the movement of the hero's current state, directly or through the state's own handler.
   Restarts the timers at 0x378 and 0x37C when the sub-state or the animation changed.
   sparkVel, direction and grip are read before they are set, as on the disc: only their w lane is left. */
void hero_move_by_state(Hero *hero) {
    Moby *moby = hero->moby;
    s32 previous_substate = hero->substate;
    f32 length;
    s32 previous_sequence = moby->anim_id;
    vu0_q to_target;
    s32 vf15;

    switch (hero->state) {
    case 0x99:
        if (hero->previous_state == 0x7E) {
            func_0052F450(hero);
            break;
        }
        hero->no_collision_timer = 2;
        if (hero->previous_state == 0x76) {
            hero->methods->f38(hero);
            break;
        }
        if (hero->previous_state == 0x7A) {
            hero->methods->f38(hero);
            break;
        }
        if (hero->previous_state == 0x7B) {
            hero->methods->f38(hero);
            break;
        }
        if (hero->previous_state == 0x68) {
            hero->methods->f38(hero);
            break;
        }
    case 0: case 1: case 3: case 4: case 0x1C: case 0x1D: case 0x1E: case 0x39:
    case 0x6F: case 0x7F: case 0x94: case 0x95: case 0x96: case 0x97:
        hero_update_standing(hero);
        break;
    case 0x7E:
        func_0052F450(hero);
        break;
    case 0x32: case 0x33: case 0x34:
        hero_swim_update(hero);
        break;
    case 0x75: {
        s32 n = 10 - hero->state_frames / 3;
        hero_spawn_particle_burst(hero, n > 8 ? 8 : n, 0, 0);
        hero->velocity = vec_set_z(vu0_const_x(0x00000000), hero->velocity);
        length = vec_length_xy(hero->velocity) * 0.92f;
        hero->velocity = vector_limit_length_xy(hero->velocity, length);
        hero_block_steep_ground(hero, 0);
        break;
    }
    case 0x74:
        hero_spawn_water_ripple(hero, 0xF, 0x1E);
        hero->velocity = vec_set_z(vu0_const_x(0x00000000), hero->velocity);
        length = vec_length_xy(hero->velocity) * 0.92f;
        hero->velocity = vector_limit_length_xy(hero->velocity, length);
        hero_block_steep_ground(hero, 0);
        hero_update_float_height(hero);
        break;
    case 0x6A: case 0x81: {
        f32 speed;
        vu0_q v;
        vu0_store_x_star(&speed, length_s(hero->f1A0));
        math_approach(&speed, 0.0f, scaled(seconds_per_frame_squared.rate, 4.0f, hero->time_scale));
        v = vu0_resize_at(&hero->f1A0, speed);
        hero->f1A0 = v;
        hero->velocity = v;
        if (timer_tick(&hero->bubble_timer) == 2) {
            vu0_q start;
            vu0_q velocity;
            vu0_q offset;
            moby_joint_world_position(hero->moby, 4, &start);
            offset = vec_const(0x3ECCCCCD, 0);
            offset = vu0_turn_self(offset, hero->moby->basis);
            start = vu0_add_xyz(start, offset);
            velocity = hero->f150.q;
            offset = vu0_resize_at(&offset, scaled(seconds_per_frame.rate, 1.5f, hero->time_scale));
            velocity = vu0_add_xyz(velocity, offset);
            velocity = vu0_add_z(velocity, vu0_float_x(scaled(seconds_per_frame.rate, 2.0f, hero->time_scale)));
            particle_spawn_over_floor(&start, &velocity, 0x88A0A0A0, 25200.0f, -1.0f);
            if (hero->state_frames < 0x28) {
                hero->bubble_timer = rand_int(2, 5) + hero->state_frames / 5;
            } else if (hero->state_frames >= 0x47) {
                hero->bubble_timer = rand_int(10, 20);
            }
        }
        hero->float_vertical_velocity = MIN(hero->float_vertical_velocity, 0.0f);
        math_approach(&hero->float_vertical_velocity, -(scaled(seconds_per_frame.rate, 1.5f, hero->time_scale)), scaled(seconds_per_frame_squared.rate, 1.5f, hero->time_scale));
        hero->velocity = vec_set_z(vu0_load_x(hero->float_vertical_velocity), hero->velocity);
        break;
    }
    case 0x35: case 0x36:
        if (hero->state == 0x36) {
            hero_spawn_water_ripple(hero, 0xF, 0x1E);
        }
        if (hero->f1B4 > scaled(seconds_per_frame.rate, 1.5f, hero->time_scale)) {
            hero_emit_gray_particles(hero, 4, 0xC);
        }
        if (hero->state == 0x35 && hero->f1B4 > seconds_per_frame.rate * hero->time_scale) {
            hero_spawn_wake_puffs(hero, 0, 1);
        }
        if (hero->water_burst_timer != 0) {
            s32 n;
            hero->water_burst_timer--;
            n = hero->water_burst_timer >> 3;
            hero_spawn_particle_burst(hero, n > 6 ? 6 : n, 0, 0);
        }
        hero->anim_speed = 0.6f;
        hero_read_stick_movement(hero, 0, scaled(seconds_per_frame.rate, 3.0f, hero->time_scale));
        if (hero->pad->f1D4 == 0) {
            hero->target_speed = MAX(hero->target_speed, scaled(seconds_per_frame.rate, 3.0f, hero->time_scale) * 0.5f);
        }
        hero_turn_to_heading(hero, 0, scaled(hero_motion_rate_scale.rate, 0.007f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.08f, hero->time_scale), scaled(seconds_per_frame.rate, 5.2359877f, hero->time_scale));
        timer_tick(&hero->float_idle_delay);
        if (hero->state == 0x35) {
            if (hero->pad->f1D4 != 0 && hero->float_idle_delay != 0) {
                hero->target_speed = scaled(seconds_per_frame.rate, 3.0f, hero->time_scale);
            }
            if (ABSF(hero->turn_angle) > 0.7853982f) {
                hero->target_speed = 0.0f;
            }
            hero_approach_speed(hero, scaled(seconds_per_frame_squared.rate, 4.0f, hero->time_scale), scaled(seconds_per_frame_squared.rate, 5.0f, hero->time_scale));
            hero->velocity = vec_set_xyz(vec_polar(hero->rotation.f[2], hero->speed * anim_blend_table_value(hero, hero_swim_anim_speeds, 0x1E) * 5.5f), hero->velocity);
        } else {
            hero->speed = 0.0f;
            qzero_r(&hero->velocity);
        }
        if (hero->state == 0x35 && hero->f64C == 0 && hero->anim_frame > 0.0f && hero->anim_frame < 10.0f) {
            hero_spawn_particle_burst(hero, 4, 1, 0);
        }
        hero_brake_ground_velocity(hero, scaled(seconds_per_frame_squared.rate, 4.2f, hero->time_scale));
        hero_block_steep_ground(hero, 0);
        hero_update_float_height(hero);
        break;
    case 2: case 0x72:
        hero_update_walking(hero);
        break;
    case 7: case 9: case 0xA: case 0xB: case 0xC: case 0xD: case 0xE: case 0xF:
    case 0x10: case 0x11: case 0x12: case 0x1B: case 0x38: case 0x67: case 0x69: case 0x70: case 0x83:
        hero_air_update(hero);
        break;
    case 0x13:
        hero_melee_attack_update(hero);
        break;
    case 0x91:
        hero_melee_attack_boosted_update(hero);
        break;
    case 0x92:
        if (hero->respawn_timer != 0) {
            f32 t;
            f32 span = 20.0f;
            if ((t = (hero->respawn_timer - 0x28) / span) >= -0.2f) {
                f32 s = MAX(MIN(t, 1.0f), 0.5f);
                hero->f2E34 = 1;
                hero->f100 = s;
                hero->f104 = s;
                hero->f108 = MAX(MIN(t, 1.0f), 0.9f);
            }
        }
        hero->velocity = *(vu0_q *)D_002212B0;
        break;
    case 0x22:
        if (game_settings.fA8[hero->player_index] != 0
            || (is_waiting(hero)
                && (hero->f2662 != 0 || hero->is_local == 0))) {
            hero->target_direction = hero->f1970;
            hero->target_yaw = hero->camera_heading;
        } else if (hero->strafe_timer != 0) {
            hero->target_direction = hero->view_camera_basis;
            hero->target_yaw = hero->view_camera_yaw;
        }
        hero_turn_to_heading(hero, 0, scaled(hero_motion_rate_scale.rate, 0.037f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.13f, hero->time_scale), scaled(seconds_per_frame.rate, 12.217304f, hero->time_scale));
        break;
    case 0x7D: { {
        vu0_q hitPos;
        vu0_q pos;
        vu0_q push;
        f32 turn;
        f32 roll;
        s32 n;
        s32 i;
        Axes axes;
        hero->dash_cooldown = 0x1E;
        hero_keep_loop_sound(hero, 4, hero->moby, 0xD);
        rumble_start_id(0x16, hero->pad);
        hero_read_stick_movement(hero, 0, 1.0f);
        hero->target_speed = scaled(hero->speed_scale * 11.5f, seconds_per_frame.rate, hero->time_scale);
        stick_axes_update(hero, &axes, &hero->smoothed_stick_axes, scaled(hero_motion_rate_scale.rate, 0.17f, hero->time_scale));
        turn = scaled(seconds_per_frame.rate, 1.2217305f, hero->time_scale) * hero->stick_amount * axes.x;
        if (D_0021EE28.v == 0 && hero->state_frames < 0x3C) {
            hero->target_speed = scaled(hero->speed_scale * 30.0f, seconds_per_frame.rate, hero->time_scale);
        }
        {
            s32 frames = 0x32;
            if (hero->state_frames < frames) {
                turn *= (f32)hero->state_frames / (f32)frames;
            }
        }
        if (hero->stick_amount > 0.2f) {
            hero_rotate(hero, 0.0f, 0.0f, turn);
        }
        hero_approach_speed(hero, scaled(hero->speed_scale * 100.0f, seconds_per_frame_squared.rate, hero->time_scale), scaled(hero->speed_scale * 15.0f, seconds_per_frame_squared.rate, hero->time_scale));
        hero_set_velocity_from_speed(hero, 99999.0f);
        hero->target_yaw = hero->strafe_move_heading = hero->rotation.f[2];
        if (D_0021EE28.v != 0) {
            pos = hero->ground_position;
            hero_apply_gravity(-0.17f, hero, &pos, &pos);
            vector_spring(&hero->position.q, &pos, &hero->position_spring_velocity, scaled(hero_motion_rate_scale.rate, 0.04f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.3f, hero->time_scale), scaled(seconds_per_frame.rate, 7.5f, hero->time_scale));
        } else {
            game_spring(&hero->position.f[2], &hero->position_spring_velocity, hero->ground_height + 0.17f, scaled(hero_motion_rate_scale.rate, 0.04f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.3f, hero->time_scale), scaled(seconds_per_frame.rate, 7.5f, hero->time_scale));
        }
        hitPos = vu0_scale_xyz(hero->f150.q, vu0_const_x(0x40400000));
        hitPos = vu0_add_xyz(hitPos, hero->fF0);
        n = coll_sphere_mobys(&hitPos, 0, hero->moby, 0.57f, 0);
        if (n != 0) {
            push = hero->f150.q;
            push = vu0_scale_xyz(push, vu0_const_x(0x40E00000));
            for (i = 0; i < n; i++) {
                if (moby_is_crate(found_mobys[i]) != 0 || moby_is_hero_rammable(found_mobys[i]) != 0
                    || found_mobys[i]->class_id == 0x1080 || found_mobys[i]->class_id == 0x10AA
                    || found_mobys[i]->class_id == 0x10AD || found_mobys[i]->class_id == 0x10AE) {
                    moby_damage_queue_hit(found_mobys[i], hero->moby, 0x800, 1.0f, hero->position.q, push);
                }
            }
        }
        if (hero->view_mode == 1) {
            hero->f3F4 = 2;
        }
        set_gains(hero, 0, scaled(hero_motion_rate_scale.rate, 0.017f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.3f, hero->time_scale));
        set_gains(hero, 2, scaled(hero_motion_rate_scale.rate, 0.025f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.3f, hero->time_scale));
        set_gains(hero, 3, scaled(hero_motion_rate_scale.rate, 0.03f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.27f, hero->time_scale));
        roll = turn * 27.0f;
        roll = CLAMP(roll, -1.7f, 1.7f);
        hero->joints[0].x = -roll;
        hero->joints[3].z = roll * 0.5f;
        hero->joints[2].z = roll * 0.5f;
        if (is_online_game.v != 1 && hero->player_index < 2) {
            hero_stats[hero->player_index].fC++;
        }
        break;
    }
    }
    case 0x27: case 0x28: case 0x29: case 0x2A: case 0x3E: case 0x3F: {
        vu0_q point;
        vu0_q point2;
        vu0_q toNext;
        s32 hasBoard;
        s32 canLean;
        s32 falling;
        s32 next;
        s32 i;
        f32 step;
        if (hero->state != 0x28 && hero->state != 0x3F && hero->state != 0x29 && hero->state != 0x3E) {
            hero_keep_loop_sound(hero, 0, hero->moby, 0);
        } else {
            stop_sound(&hero->f2D30, hero->moby);
        }
        moby_damage_sphere(hero->moby, hero->position.q, 0x400000, 0, 1.3f, 1.0f, 1.0f, 1, 0);
        if (hero->state == 0x27 || hero->state == 0x2A) {
            vu0_q sparkPos;
            vu0_q sparkVel;
            f32 angle;
            vec_copy(&sparkPos, hero->position.q);
            angle = angle_add(hero->rail_yaw, rand_range_signed(0.0f, 0.5235988f));
            vec_copy(&sparkVel, vec_set_xyz(vec_polar(angle, rand_range(scaled(seconds_per_frame.rate, 4.0f, hero->time_scale), scaled(seconds_per_frame.rate, 7.0f, hero->time_scale))), sparkVel));
            vec_copy(&sparkVel, vec_set_z(vu0_float_x(rand_range(scaled(seconds_per_frame.rate, 3.0f, hero->time_scale), scaled(seconds_per_frame.rate, 5.0f, hero->time_scale))), sparkVel));
            vec_copy(&sparkVel, vec_set_w(sparkVel, -(scaled(seconds_per_frame_squared.rate, 30.0f, hero->time_scale))));
            particle_spawn_falling_drop(&sparkPos, &sparkVel, 0, -1.0f, 0.0f);
        }
        canLean = 0;
        hasBoard = weapon_def_get(hero->weapon_id, 0)->f2E != 0;
        if (hero->weapon_id == 0xE) {
            hasBoard = 0;
        }
        if (hasBoard) {
            canLean = hero->f2658 != 0;
        }
        path_project_point(hero->rail, &hero->position.q, &hero->rail_position.q, &hero->rail_point, &hero->rail_t, hero->rail_loops, 999.0f, 2.0f, 2.5f);
        if (hero->is_switching_rail != 0) {
            path_project_point(hero->next_rail, &hero->position.q, &hero->next_rail_position, &hero->next_rail_point, &hero->next_rail_t, hero->next_rail_loops, 999.0f, 2.0f, 2.5f);
        }
        falling = 0;
        if (hero->height_above_ground > 1.0699999f && hero->state != 0x28 && hero->state != 0x3F && hero->state != 0x3E && hero->is_switching_rail == 0) {
            falling = hero->f374 >= 0x1F;
        }
        if (falling) {
            hero->rail_falling_frames += hero->time_scale;
        } else {
            hero->rail_falling_frames = 0;
        }
        if (hero->rail_off_frames != 0) {
            hero->rail_off_frames += hero->time_scale;
        }
        if (hero->rail_off_frames != 0 || falling) {
            hero->velocity = hero->f160.q;
            if (hero->state == 0x28 || hero->state == 0x29 || hero->state == 0x3F) {
                hero_update_vertical_speed(hero);
                break;
            }
            if (less(vec_length_xy(hero->velocity), scaled(seconds_per_frame.rate, 2.5f, hero->time_scale))) {
                math_approach(&hero->speed, scaled(seconds_per_frame.rate, 4.0f, hero->time_scale), scaled(seconds_per_frame_squared.rate, 40.0f, hero->time_scale));
                hero->velocity = vu0_set_xy(hero->velocity, vec_polar(hero->rail_yaw, hero->speed));
            }
            hero->velocity = vu0_sub_z(hero->velocity, vu0_float_x(scaled(seconds_per_frame_squared.rate, 22.0f, hero->time_scale)));
            break;
        }
        step = hero->rail_speed * (f32)hero->rail_direction;
        if (hero->state == 0x3E) {
            step = hero->rail_hit_speed * (f32)hero->rail_direction;
        }
        path_step_point_by_distance(hero->rail, &point, &hero->rail_point, &hero->rail_t, step, hero->rail_loops);
        if (hero->is_switching_rail != 0) {
            path_step_point_by_distance(hero->next_rail, &point2, &hero->next_rail_point, &hero->next_rail_t, step, hero->next_rail_loops);
        }
        if (hero->f374 >= 0x5B) {
            vu0_q ahead;
            vu0_q ahead2;
            s32 index;
            f32 t;
            s32 end;
            f32 distance = hero->f1B0 * 30.0f;
            ahead = hero->position.q;
            index = hero->rail_point;
            t = hero->rail_t;
            end = path_step_point_by_distance(hero->rail, &ahead, &index, &t, distance, hero->rail_loops);
            ahead2 = hero->position.q;
            index = hero->rail_point;
            t = hero->rail_t;
            end |= path_step_point_by_distance(hero->rail, &ahead2, &index, &t, distance + 0.1f, hero->rail_loops);
            if ((end == 0 || hero->rail_loops != 0) && hero->state == 0x27) {
                f32 lean = angle_sub(hero->rail_yaw, vec_heading(ahead2, ahead)) * 0.47f;
                lean = MIN(lean, 0.7853982f);
                lean = MAX(lean, -0.7853982f);
                set_gains(hero, 0, 0.03f, 0.2f);
                if (hero->f4CC != 0) {
                    hero->joints[0].y = -lean;
                } else {
                    hero->joints[0].y = lean;
                }
            }
        }
        if (hero->state != 0x28 && hero->state != 0x3F && hero->state != 0x3E && hero->state != 0x29) {
            hero->joints[0].x = math_atan2(vec_length_xy(hero->f150.q), vu0_lane_z(hero->f150.q));
        }
        if (hasBoard) {
            set_gains(hero, 3, scaled(hero_motion_rate_scale.rate, 0.017f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.3f, hero->time_scale));
            set_gains(hero, 1, scaled(hero_motion_rate_scale.rate, 0.027f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.3f, hero->time_scale));
            set_gains(hero, 2, scaled(hero_motion_rate_scale.rate, 0.027f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.3f, hero->time_scale));
            if (hero->state == 0x3F) {
                hero->joints[2].damping = hero->joints[2].strength = scaled(hero_motion_rate_scale.rate, 0.5f, hero->time_scale);
            }
            hero->joints[2].z = angle_sub(hero->view_camera->f18, hero->rotation.f[2]);
        }
        next = step_index(hero->rail, hero->rail_point, hero->rail_direction, hero->rail_loops);
        toNext = vu0_sub_xyz((next + hero->rail->points)->q, point);
        if (vec_length(toNext) < 0.001f) {
            s32 switched = 0;
            for (i = 0; i < grind_rail_count; i++) {
                if (grind_rails[i].f18 == 0) {
                    f32 distance = vec_distance_sq(grind_rails[i].path->points[0].q, (next + hero->rail->points)->q);
                    f32 height = vu0_lane_z(hero->position.q) - vu0_lane_z(grind_rails[i].path->points[0].q);
                    if (distance < 0.25f && height < 0.9f) {
                        hero->rail = grind_rails[i].path;
                        hero->methods->set_state(hero, 0x27, 1, 0, 1);
                        switched = 1;
                        break;
                    }
                }
            }
            if (!switched && hero->rail_point == next) {
                hero->rail_off_frames = 1;
                break;
            }
        } else {
            hero->rail_yaw = vec_angle_xy(toNext);
            hero->rail_pitch = math_atan2(vec_length_xy(toNext), vec_z(toNext));
        }
        hero->target_yaw = angle_add(hero->rail_yaw, hero->rail_yaw_offset);
        if (hero->state != 0x3F) {
            hero->rail_turn_direction = 0;
        }
        hero_turn_to_heading(hero, hero->rail_turn_direction, scaled(hero_motion_rate_scale.rate, 0.015f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.15f, hero->time_scale), scaled(seconds_per_frame.rate, 6.2831855f, hero->time_scale));
        if (((hero->state == 0x28 || hero->state == 0x29 || hero->state == 0x3F) && hero->jump_landed_frames == 0) || hero->state == 0x3E) {
            if (hero->rail_jump_targeted != 0) {
                f32 angle = vec_heading(hero->rail_jump_target, hero->position.q);
                if (angle_distance(hero->rotation.f[2], angle) < 1.5707964f) {
                    hero->target_yaw = angle;
                    hero_turn_to_heading(hero, 0, scaled(hero_motion_rate_scale.rate, 0.04f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.2f, hero->time_scale), scaled(seconds_per_frame.rate, 6.2831855f, hero->time_scale));
                }
            }
            if (hero->is_switching_rail != 0 && hero->rail_switch_frames < 0x31) {
                f32 t0;
                f32 t1;
                vu0_q delta;
                vu0_q before;
                vu0_q after;
                vu0_q rise;
                hero->rail_switch_frames++;
                t1 = ratio(hero->rail_switch_frames, 48.0f);
                t0 = ratio(hero->rail_switch_frames - 1, 48.0f);
                delta = vu0_sub_xyz(point, point2);
                before = vu0_scale_xyz(delta, vu0_float_x(t0));
                after = vu0_scale_xyz(delta, vu0_float_x(t1));
                rise = vu0_sub_xyz(point, hero->rail_position.q);
                hero->position.q = vu0_add_z(hero->position.q, vu0_float_x(vec_z(after) - vec_z(before)));
                delta = vu0_sub_xyz(vu0_add_xyz(point2, after), hero->position.q);
                hero->position.q = vu0_add_z(hero->position.q, vu0_float_x(vec_z(rise)));
                hero->velocity = vu0_copy_x(hero->velocity, delta);
                hero->velocity = vu0_copy_y(hero->velocity, delta);
                if (is_below_hop(hero)) {
                    hero->position.q = vu0_max_z(hero->position.q, vu0_float_x(vec_z(hero->rail_position.q)));
                }
            } else {
                vu0_q delta;
                vu0_q rise = vu0_sub_xyz(point, hero->rail_position.q);
                hero->velocity = vu0_copy_x(hero->velocity, rise);
                hero->velocity = vu0_copy_y(hero->velocity, rise);
                hero->position.q = vu0_add_z(hero->position.q, vu0_float_x(vec_z(rise)));
                delta = vec_sub(hero->rail_position.q, hero->position.q);
                delta = set_z(delta, 0);
                if (more(vec_length(delta), seconds_per_frame.rate * hero->time_scale)) {
                    delta = vu0_resize_at(&delta, seconds_per_frame.rate * hero->time_scale);
                }
                hero->position.q = vu0_add_xy(hero->position.q, delta);
            }
            if (hero->state == 0x3E) {
                hero->velocity = vu0_sub_z(hero->velocity, vu0_float_x(scaled(seconds_per_frame_squared.rate, 23.0f, hero->time_scale)));
            } else {
                hero_update_vertical_speed(hero);
            }
        } else {
            vu0_q behind;
            s32 index;
            f32 t;
            f32 slope;
            f32 target;
            f32 lean;
            f32 limit;
            f32 gap;
            vu0_q delta;
            hero->is_switching_rail = 0;
            limit = scaled(seconds_per_frame.rate, 14.0f, hero->time_scale);
            lean = 0.0f;
            if (hero->stick_amount > 0.2f && canLean) {
                hero_read_stick_movement(hero, 0, 1.0f);
                lean = angle_sub(hero->target_yaw, hero->rail_yaw);
                lean = MIN(lean, 0.7853982f);
                lean = MAX(lean, -0.7853982f);
            }
            angle_spring_step(&hero->rail_lean, lean, &hero->rail_lean_velocity, scaled(hero_motion_rate_scale.rate, 0.015f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.3f, hero->time_scale), 0.0f, 0);
            math_approach(&hero->rail_base_speed, limit, scaled(seconds_per_frame_squared.rate, 17.0f, hero->time_scale));
            index = hero->rail_point;
            t = hero->rail_t;
            behind = hero->position.q;
            path_step_point_by_distance(hero->rail, &behind, &index, &t, 0.3f, hero->rail_loops);
            slope = math_atan2(vec_length_xy(vu0_sub_xyz(hero->rail_position.q, behind)), vu0_lane_z(behind) - vu0_lane_z(hero->rail_position.q));
            target = 0.0f;
            if (slope > 0.0f) {
                f32 steep = slope * 1.9098593f;
                target = steep * scaled(seconds_per_frame.rate, -2.5f, hero->time_scale);
                if (slope > 0.2617994f) {
                    hero->rail_slope_state = 0;
                } else if (slope < 0.13962634f && hero->rail_slope_state == 0) {
                    hero->rail_slope_state = -1;
                }
            } else {
                f32 steep = -slope * 2.864789f;
                target = steep * scaled(seconds_per_frame.rate, 8.0f, hero->time_scale);
                if (slope < -0.19198622f) {
                    hero->rail_slope_state = 1;
                } else if (slope > -0.12217305f && hero->rail_slope_state == 1) {
                    hero->rail_slope_state = -1;
                }
            }
            if (hero->rail_slope_speed < target) {
                math_approach(&hero->rail_slope_speed, target, scaled(seconds_per_frame_squared.rate, 9.0f, hero->time_scale));
            } else {
                math_approach(&hero->rail_slope_speed, target, scaled(seconds_per_frame_squared.rate, 2.0f, hero->time_scale));
            }
            hero->rail_slope_speed = CLAMP(hero->rail_slope_speed, scaled(seconds_per_frame.rate, -2.5f, hero->time_scale), scaled(seconds_per_frame.rate, 14.0f, hero->time_scale));
            hero->rail_speed = MAX(hero->rail_base_speed + hero->rail_slope_speed, 0.0f);
            hero->velocity = vu0_sub_xyz(point, hero->rail_position.q);
            delta = vu0_sub_xyz(hero->rail_position.q, hero->position.q);
            {
                f32 speed = scaled(seconds_per_frame.rate, 7.0f, hero->time_scale);
                to_target = delta;
                gap = -vec_length(to_target);
                game_spring(&gap, &hero->rail_snap_step, 0.0f, scaled(hero_motion_rate_scale.rate, 0.03f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.3f, hero->time_scale), speed);
            }
            length = vec_length(to_target);
            hero->rail_snap_step = MIN(hero->rail_snap_step, length);
            if (hero->rail_snap_step < length) {
                to_target = vu0_resize_copy(vu0_from_quad(delta), hero->rail_snap_step);
            }
            hero->position.q = vu0_add_xyz(hero->position.q, to_target);
            if (is_below_rail(hero)) {
                hero->position.q = vu0_max_z(hero->position.q, vu0_float_x(vu0_lane_z(hero->rail_position.q)));
            }
        }
        if (hero->state == 0x2A && hero->state_frames < 0x14) {
            HitQuery query;
            vu0_q direction;
            vu0_q from;
            f32 angle = angle_add(hero->rail_yaw, rand_range_signed(0.34906584f, 0.61086524f));
            direction = vec_set_xyz(vec_polar(angle, 1.0f), direction);
            damage_record_init(&query, hero->moby, 0x800, direction, 1.0f);
            from = hero->position.q;
            from = vu0_add_z(from, vu0_const_x(0x3F19999A));
            coll_sphere_mobys(&from, 0x1000, hero->moby, 1.0f, &query);
        }
        break;
    }
    case 0x78:
        hero->target_yaw = hero->f2DC;
        hero->target_speed = scaled(seconds_per_frame.rate, 5.5f, hero->time_scale);
        hero_steer_velocity(hero, scaled(seconds_per_frame_squared.rate, 25.0f, hero->time_scale));
        hero_apply_gravity(scaled(seconds_per_frame_squared.rate, 18.0f, hero->time_scale), hero, &hero->velocity, &hero->f170);
        break;
    case 6: case 0x2C:
        if (hero->state == 0x2C) {{
            Vec angles;
            f32 lean = 0.0f;
            if (hero->height_above_ground > 4.0f) {
                lean = 0.43633232f;
            }
            angles.q = hero->rotation.q;
            angle_spring_step(&angles.f[1], lean, &hero->fC4, scaled(hero_motion_rate_scale.rate, 0.02f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.3f, hero->time_scale), scaled(seconds_per_frame.rate, 2.6179938f, hero->time_scale), 0);
            angle_spring_step(&angles.f[0], 0.0f, &hero->fC0, scaled(hero_motion_rate_scale.rate, 0.02f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.3f, hero->time_scale), scaled(seconds_per_frame.rate, 2.6179938f, hero->time_scale), 0);
            hero_rotate_about_center(hero, hero->fC0, hero->fC4, 0.0f);
            if (hero->height_above_ground > 1.0f) {
                hero->substate = 1;
            }
        }}
        hero_update_target_speed(hero);
        if (hero->input_lock_timer == 0) {
            hero_update_ground_movement(hero);
        }
        hero_update_joint_leans(hero);
        hero_apply_gravity(hero->fall_gravity, hero, &hero->velocity, &hero->velocity);
        if (hero_get_point_height(hero, &hero->velocity) < -(scaled(seconds_per_frame.rate, 50.0f, hero->time_scale))) {
            hero_set_point_height(hero, &hero->velocity, &hero->velocity, -(scaled(seconds_per_frame.rate, 50.0f, hero->time_scale)));
        }
        break;
    case 0x76:
        if (hero->substate != 8) {
            hero->item_switch_blocked = 1;
            math_approach(&hero->fall_spin_rate_x, hero->fall_spin_target_x, scaled(seconds_per_frame_squared.rate, 8.726646f, hero->time_scale));
            math_approach(&hero->fall_spin_rate_y, hero->fall_spin_target_y, scaled(seconds_per_frame_squared.rate, 8.726646f, hero->time_scale));
            hero_rotate_about_center(hero, hero->fall_spin_rate_x, hero->fall_spin_rate_y, 0.0f);
            length = vec_length_xy(hero->velocity) * 0.9f;
            hero->velocity = vector_limit_length_xy(hero->velocity, length);
            hero_apply_gravity(hero->fall_gravity, hero, &hero->velocity, &hero->velocity);
            if (hero_get_point_height(hero, &hero->velocity) < -(scaled(seconds_per_frame.rate, 50.0f, hero->time_scale))) {
                hero_set_point_height(hero, &hero->velocity, &hero->velocity, -(scaled(seconds_per_frame.rate, 50.0f, hero->time_scale)));
            }
        }
        break;
    case 0x16: case 0x90: {
        f32 speed = hero_get_ground_speed(hero, &hero->velocity);
        f32 drop = scaled(seconds_per_frame_squared.rate, 4.0f, hero->time_scale);
        if (hero->airborne_frames == 0 && hero->state_frames >= 0xB) {
            drop = scaled(seconds_per_frame_squared.rate, 10.0f, hero->time_scale);
        }
        speed -= drop;
        speed = MAX(speed, 0.0f);
        if (hero->f437 != 0) {
            hero_stop_before_drop(hero, 3.7f, 0.0f, 0.35f);
        }
        hero_set_ground_length(hero, &hero->velocity, &hero->velocity, speed);
        hero_apply_gravity(0.004f, hero, &hero->velocity, &hero->velocity);
        break;
    }
    case 0x8E:
        hero->velocity = 0;
        break;
    case 0x64: {
        vu0_q center;
        f32 distance;
        f32 limit;
        s32 n;
        s32 i;
        {
            vu0_q from = hero->position.q;
            to_target = vu0_sub_xyz(hero->scripted_walk_target.q, from);
        }
        hero->target_yaw = vec_angle_xy(to_target);
        if (D_0021EE28.v != 0) {
            distance = vec_length(to_target);
        } else {
            distance = vec_length_xy(to_target);
        }
        if (distance > 0.3f) {
            if (D_0021EE28.v != 0) {
                limit = hero_gait_speed_bands[0][3] * hero->speed_scale;
                hero->stick_amount = 1.0f;
                hero->target_direction = hero->scripted_walk_direction;
                hero->target_speed = distance;
                if (distance < limit) {
                    hero->target_speed = scaled(hero_gait_speed_bands[0][2] * hero->speed_scale, seconds_per_frame.rate, hero->time_scale);
                } else {
                    hero->target_speed = scaled(hero_gait_speed_bands[1][2] * hero->speed_scale, seconds_per_frame.rate, hero->time_scale);
                }
            } else {
                hero->stick_amount = 1.0f;
                hero->target_yaw = vec_angle_xy(to_target);
                limit = hero_gait_speed_bands[0][3] * hero->speed_scale;
                hero->target_speed = distance;
                if (distance < limit) {
                    hero->target_speed = scaled(hero_gait_speed_bands[0][2] * hero->speed_scale, seconds_per_frame.rate, hero->time_scale);
                } else {
                    hero->target_speed = scaled(hero_gait_speed_bands[1][2] * hero->speed_scale, seconds_per_frame.rate, hero->time_scale);
                }
            }
        } else {
            if (D_0021EE28.v != 0) {
                hero->stick_amount = 1.0f;
                hero->target_direction = hero->scripted_walk_direction;
            } else {
                hero->target_yaw = vu0_lane_w(hero->scripted_walk_target.q);
                hero->stick_amount = 1.0f;
            }
            hero->target_speed = 0.0f;
        }
        hero_turn_to_heading(hero, 0, scaled(hero_motion_rate_scale.rate, 0.03f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.3f, hero->time_scale), scaled(seconds_per_frame.rate, 7.8539815f, hero->time_scale));
        hero_update_joint_leans(hero);
        hero_approach_speed(hero, scaled(seconds_per_frame_squared.rate, 37.0f, hero->time_scale), scaled(seconds_per_frame_squared.rate, 30.0f, hero->time_scale));
        if (D_0021EE28.v != 0) {
            hero_set_velocity_in_direction(hero, &hero->target_direction);
        } else {
            hero_set_velocity_from_speed(hero, 99999.0f);
        }
        hero_block_steep_ground(hero, 0);
        if (hero->airborne_frames != 0) {
            hero_apply_gravity(scaled(seconds_per_frame_squared.rate, 25.0f, hero->time_scale), hero, &hero->velocity, &hero->f150.q);
            hero_slide_off_steep_slope(hero);
        } else {
            hero_apply_gravity(scaled(seconds_per_frame_squared.rate, 54.0f, hero->time_scale), hero, &hero->velocity, &hero->velocity);
        }
        center = hero->fF0;
        n = coll_sphere_mobys(&center, 0, hero->moby, hero->radius + 0.2f, 0);
        for (i = 0; i < n; i++) {
            Moby *hit = found_mobys[i];
            if (hit != 0 && hit->class_id == 0xCB) {
                moby_damage_queue_hit(hit, hero->moby, 0x800, 100.0f, hero->fF0, *(vu0_q *)D_002212B0);
            }
        }
        break;
    }
    case 0x65:
        {
            vu0_q pos = hero->position.q;
            if (vec_dot(vu0_sub_xyz(hero->scripted_walk_target.q, pos), hero->f1A0) < 0.0f) {
                qzero_r(&hero->f1A0);
            }
        }
        qzero_r(&hero->velocity);
        hero_brake_ground_velocity(hero, scaled(seconds_per_frame_squared.rate, 27.0f, hero->time_scale));
        hero_block_steep_ground(hero, 0);
        if (hero->airborne_frames != 0) {
            hero_apply_gravity(scaled(seconds_per_frame_squared.rate, 25.0f, hero->time_scale), hero, &hero->velocity, &hero->f150.q);
            hero_slide_off_steep_slope(hero);
        } else {
            hero_apply_gravity(scaled(seconds_per_frame_squared.rate, 54.0f, hero->time_scale), hero, &hero->velocity, &hero->velocity);
        }
        break;
    case 0x66: {
        vu0_q pos;
        vu0_q away;
        vu0_q next;
        s32 i;
        qzero_r(&hero->velocity);
        if (hero->teleport_pending == 0) {
            break;
        }
        if (hero->teleport_delay_frames > 0) {
            if (hero->state_frames == 1) {
                sound_play_class_on_moby(0, 0, hero->moby, 0x10C3);
            }
            if (is_online_game.v == 1) {
                hero->hit_immunity_timer = 2;
            }
            math_approach(&hero->f100, 0.0f, scaled(seconds_per_frame.rate, 8.0f, hero->time_scale));
            math_approach(&hero->f104, 0.0f, scaled(seconds_per_frame.rate, 8.0f, hero->time_scale));
            math_approach(&hero->f108, 2.0f, scaled(seconds_per_frame.rate, 8.0f, hero->time_scale));
            hero->f2E34 = 1;
            hero->teleport_delay_frames--;
        }
        if (hero->teleport_pending == 0) {
            break;
        }
        if (hero->teleport_delay_frames != 0) {
            break;
        }
        hero->f100 = 0.0f;
        hero->f104 = 0.0f;
        pos = vu0_sub_xyz(hero->scripted_walk_target.q, hero->moby->position);
        vec_copy(&pos, vec_set_z(vu0_const_x(0x00000000), pos));
        next = vu0_resize_copy(pos, 0.3f);
        away = next;
        pos = vu0_add_xyz(pos, hero->teleport_destination->position);
        pos = vu0_add_z(pos, vu0_const_x(0x3E4CCCCD));
        if (coll_sphere_mobys(&pos, 1, hero->teleport_destination, 0.5f, 0) != 0) {
            for (i = 0; i < 8; i++) {
                next = vu0_add_xyz(pos, away);
                pos = next;
                if (coll_sphere_mobys(&pos, 1, hero->teleport_destination, 0.5f, 0) == 0) {
                    break;
                }
            }
        }
        hero->teleport_pending = 0;
        hero_teleport(hero, &pos, &hero->teleport_destination->fF0, 0, 1, 1, 0, 1);
        sound_play_class_on_moby(1, 0, hero->moby, 0x10C3);
        if (is_online_game.v == 1) {
            hero->hit_immunity_timer = 0x3C;
        }
        break;
    }
    case 0x8C: case 0x8D:
        hero_stop_before_drop(hero, 3.7f, 0.0f, 0.35f);
        hero->target_speed = 0.0f;
        hero_approach_speed(hero, scaled(seconds_per_frame_squared.rate, 17.7f, hero->time_scale), scaled(seconds_per_frame_squared.rate, 17.7f, hero->time_scale));
        qzero_r(&hero->velocity);
        hero_brake_ground_velocity(hero, scaled(seconds_per_frame_squared.rate, 17.7f, hero->time_scale));
        if (hero->airborne_frames != 0) {
            hero_apply_gravity(scaled(seconds_per_frame_squared.rate, 22.0f, hero->time_scale), hero, &hero->velocity, &hero->f160.q);
            hero_slide_off_steep_slope(hero);
        } else {
            hero_apply_gravity(scaled(seconds_per_frame_squared.rate, 54.0f, hero->time_scale), hero, &hero->velocity, &hero->velocity);
        }
        if (hero->gadget_target != 0) {
            hero->target_yaw = vec_heading(hero->gadget_target->position, moby->position);
            hero_turn_to_heading(hero, 0, scaled(hero_motion_rate_scale.rate, 0.02f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.15f, hero->time_scale), scaled(seconds_per_frame.rate, 6.2831855f, hero->time_scale));
        }
        break;
    case 0x23:
        hero_stop_before_drop(hero, 3.7f, 0.0f, 0.35f);
        hero->target_speed = 0.0f;
        hero_approach_speed(hero, scaled(seconds_per_frame_squared.rate, 17.7f, hero->time_scale), scaled(seconds_per_frame_squared.rate, 17.7f, hero->time_scale));
        qzero_r(&hero->velocity);
        hero_brake_ground_velocity(hero, scaled(seconds_per_frame_squared.rate, 17.7f, hero->time_scale));
        if (hero->airborne_frames != 0) {
            hero_apply_gravity(scaled(seconds_per_frame_squared.rate, 22.0f, hero->time_scale), hero, &hero->velocity, &hero->f160.q);
            hero_slide_off_steep_slope(hero);
        } else {
            hero_apply_gravity(scaled(seconds_per_frame_squared.rate, 54.0f, hero->time_scale), hero, &hero->velocity, &hero->velocity);
        }
        if (hero->grapple_target != 0) {
            hero->target_yaw = vec_heading(hero->grapple_target->position, moby->position);
            hero_turn_to_heading(hero, 0, scaled(hero_motion_rate_scale.rate, 0.02f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.15f, hero->time_scale), scaled(seconds_per_frame.rate, 6.2831855f, hero->time_scale));
        }
        break;
    case 0x24: {
        vu0_q target;
        vu0_q grip;
        f32 t0;
        f32 t1;
        f32 angle;
        f32 gap;
        f32 reach;
        target = hero->grapple_target->position;
        hero->grapple_distance = vec_length(vu0_sub_xyz(hero->position.q, target));
        hero->grapple_arrive_frames = 60.0f;
        if (hero->grapple_pull_speed > 0.0f) {
            hero->grapple_arrive_frames = hero->grapple_distance / hero->f1B0;
        }
        if (hero->substate == 0) {
            math_approach(&hero->grapple_pull_speed, scaled(seconds_per_frame.rate, 27.0f, hero->time_scale), scaled(seconds_per_frame_squared.rate, 80.0f, hero->time_scale));
            angle = vec_heading(hero->grapple_target->position, moby->position);
            if (hero->f360 != 0 && angle_distance(hero->rotation.f[2], angle) > 1.5707964f) {
                angle = angle_add(angle, 3.1415927f);
            }
            hero->target_yaw = angle;
            hero_turn_to_heading(hero, 0, scaled(hero_motion_rate_scale.rate, 0.03f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.15f, hero->time_scale), scaled(seconds_per_frame.rate, 7.330383f, hero->time_scale));
        } else if (hero->substate == 1) {
            math_approach(&hero->grapple_pull_speed, 0.0f, scaled(seconds_per_frame_squared.rate, 42.0f, hero->time_scale));
        }
        reach = hero->grapple_distance;
        gap = reach - 1.9f;
        reach = hero->grapple_pull_speed;
        if (solve_time(&t0, &t1, -(scaled(seconds_per_frame_squared.rate, 42.0f, hero->time_scale)), reach, -gap) > 0 && t0 > 0.0f) {
            hero->grapple_arrive_frames = t0;
            hero->substate = 1;
        }
        hero->platform_turn_block_timer = 3;
        if (hero->grapple_arrive_frames < 20.0f) {
            hero->grapple_arriving = 1;
        }
        if (hero->grapple_arriving != 0) {
            angle_approach_directed(0.0f, scaled(seconds_per_frame.rate, 3.8397243f, hero->time_scale), &hero->rotation.f[1], 0);
        } else {
            angle_approach_directed(angle_add(-math_atan2(vec_length_xy(vu0_sub_xyz(hero->position.q, target)), vu0_lane_z(target) - vu0_lane_z(hero->position.q)), 1.5707964f),
                          scaled(seconds_per_frame.rate, 6.4577184f, hero->time_scale), &hero->rotation.f[1], 0);
        }
        angle = angle_add(hero->rotation.f[2], -1.5707964f);
        grip = vec_set_xyz(vec_polar(angle, -0.57f), grip);
        grip = vu0_add_xyz(grip, hero->position.q);
        hero->velocity = vu0_resize_copy(vu0_sub_xyz(hero->grapple_target->position, grip), hero->grapple_pull_speed);
        if (hero->grapple_arrive_frames < 30.0f) {
            hero->velocity = vu0_sub_z(hero->velocity, vu0_float_x(scaled(seconds_per_frame_squared.rate, 29.0f, hero->time_scale) * (30.0f - hero->grapple_arrive_frames)));
        }
        break;
    }
    case 0x25: {
        vu0_q target;
        vu0_q delta;
        math_approach(&hero->pull_rope_length, hero->pull_rope_target_length, scaled(seconds_per_frame.rate, 10.0f, hero->time_scale));
        vec_copy(&hero->velocity, hero->f150.q);
        hero->velocity = vu0_scale_xyz(hero->velocity, vu0_const_x(0x3F666666));
        hero->velocity = vu0_sub_z(hero->velocity, vu0_float_x(scaled(seconds_per_frame_squared.rate, 15.0f, hero->time_scale)));
        target = hero->grapple_target->position;
        vu0_store_x_star(&hero->grapple_distance, distance_q(&hero->position.q, &target));
        delta = vu0_add_xyz(hero->position.q, hero->velocity);
        delta = vu0_sub_xyz(delta, target);
        delta = vu0_resize_at(&delta, hero->pull_rope_length);
        hero->velocity = vu0_sub_xyz(vu0_add_xyz(target, delta), hero->position.q);
        break;
    }
    case 0x2B:
        hero_swing_update(hero);
        break;
    case 0x14:
        hero_jump_attack_update(hero);
        break;
    case 0x15: case 0x85: {
        s32 hit;
        hero->target_speed = 0.0f;
        if (hero->f64C != 0 || hero->anim_frame < (f32)hero_attack_timings[hero->attack_index].end_frame) {
            hero->f2309 = 2;
        }
        hit = 0;
        if ((hero->previous_state == 1 && hero->previous_state_frames >= 0x15) || hero->crouch_throwing != 0) {
            hit = 1;
        }
        if (!hit) {
            if (hero->has_input != 0 || hero->f1834 != 0) {
                f32 turn;
                f32 turnBack;
                s32 near = 0;
                if (hero->gravity_mode != 0) {
                    turn = hero_local_heading(hero, &hero->input_direction, 0);
                    turnBack = hero_local_heading(hero, &hero->input_direction, 1);
                } else {
                    turn = angle_sub(hero->input_yaw, hero->rotation.f[2]);
                    turnBack = angle_sub_directed(hero->input_yaw, hero->rotation.f[2], 1);
                }
                if (turnBack < 4.363323f) {
                    near = 1;
                }
                if (turn > 0.0f) {
                    hero->anim_speed = 1.0f / (turnBack + 1.0f);
                }
                hero->target_yaw = hero->input_yaw;
                hero->target_direction = hero->input_direction;
                if (near) {
                    hero_turn_to_heading(hero, 1, scaled(hero_motion_rate_scale.rate, 0.057f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.2f, hero->time_scale), scaled(seconds_per_frame.rate, 16.929693f, hero->time_scale));
                } else {
                    hero_turn_to_heading(hero, 0, scaled(hero_motion_rate_scale.rate, 0.057f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.2f, hero->time_scale), scaled(seconds_per_frame.rate, 16.929693f, hero->time_scale));
                }
            } else {
                s32 aim = 1;
                if (hero->state == 0x85 && hero->state_frames >= 0xC) {
                    aim = 0;
                } else if (hero->f64C == 0 && hero->anim_frame > 6.0f) {
                    aim = 0;
                }
                if (aim && hero->state == 0x15) {
                    hero_pick_lock_on_target(hero, 14.0f, 0.5235988f, 0.7853982f);
                }
            }
        }
        if ((hero->f64C == 0 || hero->crouch_throwing != 0) && hero->moby->anim_id == 0x2D) {
            f32 frame = 33.0f;
            if (hero->crouch_throwing != 0) {
                frame = 32.0f;
            }
            if (hero_anim_passed_frame(hero, frame) != 0 && hero->state == 0x15) {
                hero_throw_held_item(hero);
            }
        }
        hero_approach_speed(hero, scaled(seconds_per_frame_squared.rate, 37.0f, hero->time_scale), scaled(seconds_per_frame_squared.rate, 28.0f, hero->time_scale));
        hero_set_velocity_from_speed(hero, 99999.0f);
        if (hero->airborne_frames != 0) {
            hero_apply_gravity(scaled(seconds_per_frame_squared.rate, 25.0f, hero->time_scale), hero, &hero->velocity, &hero->f170);
        } else {
            hero_apply_gravity(scaled(seconds_per_frame_squared.rate, 54.0f, hero->time_scale), hero, &hero->velocity, &hero->velocity);
        }
        break;
    }
    case 0x17: case 0x18:
        hero->target_direction = vu0_sub_xyz(hero->ledge_edge, hero->f1DA0);
        hero->target_yaw = vec_angle_xy(hero->target_direction);
        hero_turn_to_heading(hero, 0, scaled(hero_motion_rate_scale.rate, 0.04f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.2f, hero->time_scale), scaled(seconds_per_frame.rate, 6.2831855f, hero->time_scale));
        if (hero->gravity_mode != 2) {
            angle_approach_directed(0.0f, scaled(seconds_per_frame.rate, 4.712389f, hero->time_scale), &hero->rotation.f[1], 0);
        }
        hero->velocity = sub_from(hero->position.q, hero->f1DA0);
        hero->velocity = vector_limit_length(hero->velocity, scaled(seconds_per_frame.rate, 4.0f, hero->time_scale));
        math_approach(&hero->ledge_start_height, vu0_lane_z(hero->position.q), scaled(seconds_per_frame.rate, 3.0f, hero->time_scale));
        break;
    case 0x19: case 0x1A: { {
        vu0_q side;
        vu0_q pos;
        vu0_q along;
        LedgeHit hit;
        vu0_q way;
        hero->target_direction = vu0_sub_xyz(hero->ledge_edge, hero->f1DA0);
        hero->target_yaw = vec_angle_xy(hero->target_direction);
        hero_turn_to_heading(hero, 0, scaled(hero_motion_rate_scale.rate, 0.02f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.2f, hero->time_scale), scaled(seconds_per_frame.rate, 4.712389f, hero->time_scale));
        way = sub_from(hero->f1DA0, hero->ledge_edge);
        along = vu0_copy(way);
        qzero_r(&hero->velocity);
        if (hero->state == 0x19) {
            side = vu0_cross_xyz(hero->down, along, hero->down);
        } else {
            side = vu0_cross_xyz(way, hero->down, way);
        }
        side = vu0_resize_line(side, 0.2f);
        pos = vu0_add_xyz(hero->position.q, side);
        if (hero_find_ledge(hero, &hero->position.q, &hero->rotation.q, 0) == 0) {
            break;
        }
        if (hero_find_ledge(hero, &pos, &hero->rotation.q, &hit) == 0) {
            break;
        }
        hero->velocity = sub_from(hero->position.q, hit.f0);
        hero->velocity = vu0_resize_at(&hero->velocity, D_003D4270[(s32)hero->anim_frame] * 1.5f);
        break;
    }
    }
    case 0x79:
        math_approach(&hero->speed, 0.0f, scaled(seconds_per_frame_squared.rate, 24.0f, hero->time_scale));
        if (D_0021EE28.v != 0) {
            hero->velocity = vu0_resize_at(&hero->push_back_direction, hero->speed);
            if (hero->height_above_ground > 0.0f) {
                hero_apply_gravity(scaled(seconds_per_frame_squared.rate, 25.0f, hero->time_scale), hero, &hero->velocity, &hero->f170);
            } else {
                hero_set_point_height(hero, &hero->velocity, &hero->velocity, 0.0f);
            }
            hero->target_direction = vu0_scale_xyz(hero->push_back_direction, vu0_const_x(0xBF800000));
        } else {
            hero->velocity = vu0_set_xy(hero->velocity, vec_polar(hero->push_back_yaw, hero->speed));
            if (hero->height_above_ground > 0.0f) {
                hero->velocity = vec_set_z(vu0_float_x(vu0_lane_z(hero->f160.q) - scaled(seconds_per_frame_squared.rate, 25.0f, hero->time_scale)), hero->velocity);
            } else {
                hero->velocity = vec_set_z(vu0_const_x(0x00000000), hero->velocity);
            }
            hero->target_yaw = angle_add(hero->push_back_yaw, 3.1415927f);
        }
        hero_turn_to_heading(hero, 0, scaled(hero_motion_rate_scale.rate, 0.05f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.2f, hero->time_scale), scaled(seconds_per_frame.rate, 16.929693f, hero->time_scale));
        break;
    case 0x8F: {
        f32 heading;
        f32 lean;
        hero_read_stick_movement(hero, 0, scaled(seconds_per_frame.rate, 8.0f, hero->time_scale));
        heading = hero->target_yaw;
        hero->target_yaw = D_00229C98[0];
        hero_turn_to_heading(hero, 0, scaled(hero_motion_rate_scale.rate, 0.008f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.3f, hero->time_scale), scaled(seconds_per_frame.rate, 4.363323f, hero->time_scale));
        hero->target_yaw = heading;
        hero_steer_velocity(hero, scaled(seconds_per_frame_squared.rate, 15.0f, hero->time_scale));
        lean = hero->turn_angle * 0.7f;
        lean = MIN(lean, 1.2f);
        lean = MAX(lean, -1.2f);
        set_gains(hero, 0, 0.017f, 0.33f);
        set_gains(hero, 1, 0.015f, 0.25f);
        set_gains(hero, 2, 0.015f, 0.25f);
        set_gains(hero, 3, 0.008f, 0.25f);
        hero->joints[0].x = CLAMP(-lean * 0.52f, -0.28f, 0.28f);
        hero->joints[1].z = lean * 0.58f;
        hero->joints[2].x = lean * -0.28f;
        hero->joints[3].z = CLAMP(lean * 1.2f, -0.6f, 0.6f);
        hero->joints[3].x = ABSF(lean) * 0.16f;
        hero->joints[0].y = angle_add(hero->joints[0].y, -0.12217305f);
        if (hero->stick_amount > 0.1f) {
            f32 angle = angle_sub(hero->target_yaw, hero->rotation.f[2]);
            f32 amount = hero->stick_amount * 0.61086524f;
            hero->joints[0].x = -math_sin(angle) * amount;
            hero->joints[0].y = angle_add(hero->joints[0].y, math_cos(angle) * amount);
            hero->joints[0].x = CLAMP(hero->joints[0].x, -0.47123888f, 0.47123888f);
            hero->joints[0].y = CLAMP(hero->joints[0].y, -0.47123888f, 0.47123888f);
        }
        hero_apply_gravity(scaled(seconds_per_frame_squared.rate, 70.0f, hero->time_scale), hero, &hero->velocity, &hero->velocity);
        if (hero_get_point_height(hero, &hero->velocity) < -(scaled(seconds_per_frame.rate, 11.0f, hero->time_scale))) {
            hero_set_point_height(hero, &hero->velocity, &hero->velocity, -(scaled(seconds_per_frame.rate, 11.0f, hero->time_scale)));
        }
        break;
    }
    case 8: {
        f32 rise;
        f32 speed;
        f32 scale;
        stop_sound(&hero->f2D3C, hero->moby);
        hero_keep_loop_sound(hero, 4, hero->moby, 0xD);
        scale = 0.72f;
        speed = scaled(seconds_per_frame.rate, 5.0f, hero->time_scale);
        if (hero->f2E1C != 0.0f) {
            scale = hero->f2E1C;
        }
        rise = hero_get_point_height(hero, &hero->velocity);
        hero_read_stick_movement(hero, 0, speed);
        hero_turn_to_heading(hero, 0, scaled(hero_motion_rate_scale.rate, 0.025f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.3f, hero->time_scale), scaled(seconds_per_frame.rate, 12.566371f, hero->time_scale));
        hero_approach_speed(hero, scaled(seconds_per_frame_squared.rate, 15.0f, hero->time_scale), scaled(seconds_per_frame_squared.rate, 7.0f, hero->time_scale));
        hero_set_velocity_from_speed(hero, 99999.0f);
        hero_update_joint_leans(hero);
        hero_project_to_ground_plane(hero, &hero->velocity, &hero->velocity);
        game_spring(&rise, &hero->glide_spring_velocity, -speed * scale, scaled(hero_motion_rate_scale.rate, 0.025f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.3f, hero->time_scale), scaled(seconds_per_frame.rate, 17.0f, hero->time_scale));
        hero_apply_gravity(-rise, hero, &hero->velocity, &hero->velocity);
        if (is_below_start(hero)) {
            math_approach(&hero->lowest_height, vu0_lane_z(hero->position.q), scaled(seconds_per_frame.rate, 4.0f, hero->time_scale));
        }
        break;
    }
    case 0x68:
        qzero_r(&hero->velocity);
        if (hero->f2E4 - vu0_lane_z(hero->position.q) > (f32)hero->f1F70 * 0.5f) {
            hero_project_to_ground_plane(hero, &hero->velocity, &hero->velocity);
            hero_apply_gravity(scaled(seconds_per_frame.rate, 0.25f, hero->time_scale), hero, &hero->velocity, &hero->velocity);
            hero->velocity = vec_set_z(vu0_float_x(-(scaled(seconds_per_frame.rate, 0.25f, hero->time_scale))), hero->velocity);
        } else {
            hero_project_to_ground_plane(hero, &hero->velocity, &hero->velocity);
            hero_apply_gravity(seconds_per_frame.rate * hero->time_scale, hero, &hero->velocity, &hero->velocity);
            hero->velocity = vec_set_z(vu0_float_x(-(seconds_per_frame.rate * hero->time_scale)), hero->velocity);
        }
        break;
    case 0x7A:
        qzero_r(&hero->velocity);
        hero_project_to_ground_plane(hero, &hero->velocity, &hero->velocity);
        hero_apply_gravity(seconds_per_frame.rate * hero->time_scale, hero, &hero->velocity, &hero->velocity);
        break;
    case 0x7B:
        hero_spawn_rising_particles(hero);
        qzero_r(&hero->velocity);
        hero_project_to_ground_plane(hero, &hero->velocity, &hero->velocity);
        hero_apply_gravity(seconds_per_frame.rate * hero->time_scale, hero, &hero->velocity, &hero->velocity);
        break;
    case 0x31:
        if (func_005271C0(hero) != 0 && (hero->anim_flags & 2) != 0) {
            hero_set_anim(hero, 0x24, 0, 10.0f, 0);
        }
        break;
    case 0x37:
        if (hero->moby->anim_id == 0x1B) {
            hero_turn_to_heading(hero, 0, scaled(hero_motion_rate_scale.rate, 0.137f, hero->time_scale), scaled(hero_motion_rate_scale.rate, 0.25f, hero->time_scale), scaled(seconds_per_frame.rate, 12.217304f, hero->time_scale));
        } else {
            hero_turn_to_heading(hero, 0, hero_motion_rate_scale.rate * hero->time_scale, scaled(hero_motion_rate_scale.rate, 0.1f, hero->time_scale), scaled(seconds_per_frame.rate, 24.434608f, hero->time_scale));
        }
        break;
    case 0x62: case 0x63:
        qzero_r(&hero->velocity);
        break;
    }
    if (previous_substate != hero->substate) {
        hero->f378 = 0;
    }
    if (previous_sequence != moby->anim_id) {
        hero->f37C = 0;
    }
}
