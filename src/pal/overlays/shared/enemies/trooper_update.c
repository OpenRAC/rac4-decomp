/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[8];
    f32 f8;
} Reach;

typedef struct {
    u8 pad00[0x324];
    Reach *vehicle_class;
} Vehicle;

typedef struct {
    u32 id;
    u8 pad04[0x2EF4 - 0x4];
    Vehicle *vehicle;
} Player;

typedef struct {
    u8 pad00[4];
    s32 f4;
    u8 pad08[0xD8 - 0x8];
    f32 fD8;
    f32 fDC;
} MotionVars;

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec;

typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x60];
    Moby *target;
    u8 pad064[0x123 - 0x64];
    u8 f123;
    u8 pad124[0x140 - 0x124];
    Moby *f140;
    u8 pad144[0x1C0 - 0x144];
    f32 f1C0;
    u8 pad1C4[0x320 - 0x1C4];
    u8 *encounter;
    u8 pad324[0x35C - 0x324];
    f32 center_height;
    u8 pad360[0x38F - 0x360];
    u8 f38F;
    u8 pad390[0x3E0 - 0x390];
    u8 nav_target[0x3C];
    u16 nav_link_id;
    u8 pad41E[0x470 - 0x41E];
    s32 spline_index;
    u8 pad474[0x490 - 0x474];
    f32 roam_radius;
    f32 circle_turn_rate;
    f32 walk_speed;
    s32 f49C;
    s16 walk_timer;
    s16 f4A2;
    s16 wait_timer;
    s32 f4A8;
    u8 pad4AC[4];
    s32 f4B0;
    u8 pad4B4[4];
    f32 f4B8;
    u8 pad4BC[2];
    u8 attack_flags;
    u8 f4BF;
    u8 pad4C0[8];
    s32 f4C8;
    s32 f4CC;
    u8 pad4D0[4];
    s32 f4D4;
    u8 pad4D8[8];
    vu0_q home_position;
    vu0_q goal_position;
    vu0_q target_position;
    u8 pad510[8];
    f32 f518;
} TrooperVars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 mode_flags;
    u8 pad36[0x68 - 0x36];
    u8 previous_state;
    u8 pad69[0xAC - 0x69];
    TrooperVars *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 fBE;
    u8 padBF;
    vu0_q fC0;
    u8 padD0[0x20];
    Vec fF0;
};

typedef struct {
    u8 pad000[0x5C];
    u8 *f5C;
    u8 pad060[0x88 - 0x60];
    u8 *f88;
    u8 pad08C[0x1A4 - 0x8C];
    u8 *f1A4;
} ParticleTextureLists;

typedef struct {
    f32 f0, f4, f8, fC;
    u8 f10[16];
    f32 f20[5];
    s32 f34;
    s32 f38;
    u8 f3C[4];
    s16 f40[4];
    u8 f48;
    u8 f49;
} __attribute__((aligned(16))) Light;

/* Converts a frame count from 60 to 50 Hz. */
#define FRAMES(n) (((n) * 5 + 2) / 6)

extern u32 guber_uid_type_mask;
extern s32 guber_uid_type_shift;
extern u8 D_221280[8];
extern Moby *moby_array;
extern vu0_q cameras[];
extern ParticleTextureLists particle_texture_table;

extern s32 timer_tick_short(s16 *);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern void func_00474368(void *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, void *, f32, f32);
extern MotionVars *moby_get_motion_vars_pal(void *);
extern void moby_walk_to_pal(void *, vu0_q, f32);
extern s32 moby_mover_hold_position(void *);
extern s32 moby_start_action_pal(void *, s32, void *, s32, s32, s32, f32);
extern u8 moby_get_jump_state_pal(void *);
extern u8 func_00489290(void *, s32);
extern s32 func_L01_005C1050(u16);
extern s32 func_00511D80(void *);
extern Player *moby_get_guber(void *);
extern void moby_get_bangle_mask(void *, s32 *, s32 *);
extern Moby *moby_spawn_debris(void *, s32, s32, s32, vu0_q, void *, vu0_q, s32, f32, f32, s32, s32, s32, s32);
extern u8 *explosion_light_spawn(void *, vu0_q *, s32, vu0_q *);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 trooper_init(Moby *);
extern s32 trooper_die(Moby *);
extern void trooper_randomize_look(Moby *);
extern s32 trooper_pre_update(Moby *);
extern void trooper_update_visuals(Moby *);
extern void func_L01_004C2F30(Moby *, u8);
extern s32 func_L01_004C2FD0(Moby *);
extern s32 func_L01_004C3088(Moby *, s32);
extern void trooper_handle_break_event(void);
extern void trooper_no_collision_action(void);
extern void trooper_fuse_action(void);
extern void trooper_hop_action(void);
extern void trooper_jump_action(void);
extern void trooper_draw_weapon_action(void);
extern void trooper_throw_action(void);
extern void trooper_leap_action(void);
extern void trooper_strike_action(void);
extern s32 spawn_effect_class_dispatch(void *, void *, void *, void *, s32, s32, s32);
extern void *func_L01_0055DD70(void *, void *, void *, u32, u32, u32, u32, u32, u32, u32);
extern s32 encounter_request_reinforcement(u8 *, void *, s32);
extern void moby_try_circle_point(void *, vu0_q, f32, f32);
extern s32 moby_follow_spline_by_index(void *, s32, f32);
extern s32 func_L01_005B93B8(void *, void *);
extern s32 moby_set_anim_mask_bit(void *, s32, s32);
extern u8 *particle_spawn_fading_sprite(vu0_q *, s32, s32, f32, f32, s32);
extern f32 path_find_best_point_by_id(void *, void *, void *, s32, f32, s32);

/* Marks the state as begun; true the first time. */
static __inline__ s32 set_once(Moby *moby)
{
    s32 flags = moby->fBE;

    if ((flags ^ 1) & 1) {
        moby->fBE = flags | 1;
        return 1;
    }
    return 0;
}

static __inline__ void set_x(vu0_q *v, f32 x)
{
    *v = vu0_set_x(*v, vu0_float_x(x));
}

static __inline__ void set_y(vu0_q *v, f32 y)
{
    *v = vu0_set_y(*v, vu0_float_x(y));
}

static __inline__ void set_z(vu0_q *v, f32 z)
{
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/* The offset of an angle and a length on the ground. */
static __inline__ vu0_q at_angle(f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0));
}

/* Points a vector along an angle on the ground, w kept. */
static __inline__ void set_polar(vu0_q *out, f32 angle, f32 length) {
    vu0_q level = at_angle(angle, length);

    *out = vu0_set_xyz(*out, level);
}

static __inline__ f32 distance_xy(vu0_q b, vu0_q a) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

static __inline__ f32 angle_xy(vu0_q to, vu0_q from)
{
    return math_atan2_pal(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

static __inline__ Player *get_player(void *moby)
{
    Player *player = moby_get_guber(moby);

    if (player == 0) {
        return 0;
    }
    return ((player->id & guber_uid_type_mask) >> guber_uid_type_shift) ? 0 : player;
}

static __inline__ void pick_wander(Moby *moby, TrooperVars *vars)
{
    vector_random_speed_pal(&vars->goal_position, -vars->roam_radius, vars->roam_radius);
    vars->goal_position = vu0_add_xyz(vars->goal_position, vars->home_position);
    set_z(&vars->goal_position, collision_ground_height(vars->goal_position, 0, moby, 0.5f, 32.0f));
}

static __inline__ void pick_flank(TrooperVars *vars)
{
    f32 radius = rand_range_pal(8.0f, 13.0f);
    f32 angle = angle_add_pal(vars->f518, rand_range_signed_pal(0.0f, 60.0f) * 0.017453292f);

    set_polar(&vars->goal_position, angle, radius);
    vars->goal_position = vu0_add_xyz(vars->goal_position, vars->target_position);
}

static __inline__ s32 in_reach(Moby *moby, TrooperVars *vars)
{
    return distance_xy(vars->target_position, moby->position) < get_player(vars->target)->vehicle->vehicle_class->f8;
}

static __inline__ s32 can_leap(Moby *moby, TrooperVars *vars)
{
    return (vars->attack_flags & 8) && distance_xy(vars->target_position, moby->position) < 15.0f &&
           angle_distance(angle_xy(vars->target_position, moby->position), vars->f1C0) < 0.08726646f;
}

static __inline__ s32 near_goal(Moby *moby, TrooperVars *vars)
{
    vu0_q scratch[1];

    scratch[0] = vu0_sum_xy(vu0_square(vu0_sub_xyz(moby->position, vars->goal_position)));
    return vu0_read_x(scratch[0]) < vars->f4B8 * vars->f4B8;
}

static __inline__ void flash(Moby *moby)
{
    Light light = {
        0.0f, 0.0f, 1.0f, 0.0f,
        {0, 0, 0xFF, 0, 0x80, 9, 0, 0xFF, 0, 0x80, 0xC, 0, 0x64, 0, 0xD8, 0},
        {20.0f, 20.0f, 20.0f, 0.01f, 0.01f},
        0x46, 0x80000,
        {0xFF, 0, 0, 0},
        {0, 0, 0, 0},
        0, 3
    };

    explosion_light_spawn(&light, &moby->position, 0, 0);
}

/* Runs one of the trooper's states: wander, flank, charge, attack, follow a path, drop in or blow up. */
void trooper_update(Moby *moby)
{
    TrooperVars *pvars = moby->pvars;
    s32 active;
    u8 ready;

    if (trooper_init(moby)) {
        return;
    }
    if (trooper_pre_update(moby)) {
        return;
    }
    active = 1;
    switch (moby->state) {
    case 1:
    case 15:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        if (set_once(moby)) {
            pvars->wait_timer = FRAMES(rand_int_pal(15, 60));
            pvars->walk_timer = rand_int_pal(100, 300);
            pick_wander(moby, pvars);
        }
        if (moby->state == 1 && func_L01_004C3088(moby, 1)) {
            break;
        }
        if (pvars->f123 == 0) {
            moby_walk_to_pal(moby, pvars->goal_position, pvars->walk_speed * 0.020000001f);
            if (((moby_get_motion_vars_pal(moby)->f4 & 4) && moby_get_motion_vars_pal(moby)->fDC == 0.0f && moby_get_motion_vars_pal(moby)->fD8 == 0.0f) || pvars->walk_timer == 0) {
                pick_wander(moby, pvars);
            }
        } else if (pvars->f123 != 2) {
            moby_mover_hold_position(moby);
        }
        timer_tick_short(&pvars->wait_timer);
        timer_tick_short(&pvars->walk_timer);
        break;
    case 2:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        if (set_once(moby)) {
            pvars->wait_timer = FRAMES(rand_int_pal(0, 30));
            pvars->f4A2 = FRAMES(rand_int_pal(100, 400));
            pvars->walk_timer = rand_int_pal(4, 7) * 50.0f;
        }
        if (pvars->f123 == 0 && pvars->walk_timer == 0) {
            moby_start_action_pal(moby, 1, 0, 0, 0, 0, 0.0f);
            pvars->walk_timer = rand_int_pal(2, 5) * 50.0f;
        }
        if (pvars->f123 == 0 && pvars->f4A2 == 0) {
            func_00474368(moby, 1, -1);
        }
        if (pvars->f123 != 2) {
            moby_mover_hold_position(moby);
        }
        timer_tick_short(&pvars->wait_timer);
        timer_tick_short(&pvars->f4A2);
        timer_tick_short(&pvars->walk_timer);
        func_L01_004C3088(moby, 1);
        break;
    case 3:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        active = 0;
        if (set_once(moby)) {
            pvars->f4A2 = FRAMES(rand_int_pal(100, 400));
            pick_flank(pvars);
        }
        if (!func_L01_004C3088(moby, 0)) {
            pvars->f4A2 = FRAMES(rand_int_pal(100, 400));
        }
        moby_walk_to_pal(moby, pvars->goal_position, pvars->walk_speed * 0.020000001f);
        if ((moby_get_motion_vars_pal(moby)->f4 & 4) || (moby_get_motion_vars_pal(moby)->f4 & 0x200) ||
            angle_distance(pvars->f518, angle_xy(pvars->goal_position, pvars->target_position)) > 1.0471976f) {
            pick_flank(pvars);
        }
        if (angle_distance(pvars->f518, angle_xy(moby->position, pvars->target_position)) < 1.0471976f &&
            encounter_request_reinforcement(pvars->encounter, moby, 0)) {
            if (distance_xy(pvars->target_position, moby->position) < 14.0f) {
                func_00474368(moby, 5, -1);
            } else {
                func_00474368(moby, 4, -1);
            }
        }
        break;
    case 4:
        if (moby_get_jump_state_pal(moby)) {
            func_00474368(moby, 5, -1);
            break;
        }
        active = 0;
        if (set_once(moby)) {
            pvars->f4A2 = FRAMES(rand_int_pal(100, 400));
            pvars->f4D4 = FRAMES(rand_int_pal(140, 320));
            pvars->walk_speed = rand_range_pal(8.7f, 9.3f);
            moby_set_anim_mask_bit(moby, 3, 1);
            if ((pvars->attack_flags & 4) && pvars->f4BF == 0 && (pvars->f49C & 0x1F)) {
                moby_start_action_pal(moby, 6, trooper_draw_weapon_action, 1, 1, 0, 0.0f);
            }
        }
        if (pvars->f123 == 0) {
            if (!func_L01_004C3088(moby, 0)) {
                pvars->f4A2 = FRAMES(rand_int_pal(100, 400));
            }
            if (pvars->target) {
                func_L01_005B93B8(moby, pvars->target);
            }
            if (distance_xy(pvars->target_position, moby->position) < 8.0f) {
                moby_try_circle_point(moby, pvars->target_position, pvars->circle_turn_rate * 0.017453292f, pvars->walk_speed * 0.020000001f);
            } else {
                moby_walk_to_pal(moby, pvars->target_position, pvars->walk_speed * 0.020000001f);
            }
            if (pvars->target && fabs_asm(vec_z(pvars->target_position) - vec_z(moby->position)) < 2.0f) {
                if ((pvars->attack_flags & 1) && (pvars->f140 == pvars->target || distance_xy(pvars->target_position, moby->position) < 2.5f)) {
                    moby_start_action_pal(moby, 0xB, trooper_strike_action, 0, 0, 0, 0.0f);
                } else if ((pvars->attack_flags & 2) && (pvars->f140 == pvars->target || distance_xy(pvars->target_position, moby->position) < 2.5f)) {
                    moby_start_action_pal(moby, 3, trooper_fuse_action, 0, 0, 0, 0.0f);
                } else if ((pvars->attack_flags & 2) && func_00511D80(pvars->target) && get_player(pvars->target)->vehicle &&
                           get_player(pvars->target)->vehicle->vehicle_class && (u8)in_reach(moby, pvars)) {
                    moby_start_action_pal(moby, 3, trooper_fuse_action, 0, 0, 0, 0.0f);
                } else if ((u8)can_leap(moby, pvars)) {
                    moby_start_action_pal(moby, 0xA, trooper_leap_action, 0, 0, 0, 0.0f);
                } else if ((ready = (pvars->attack_flags & 4) && distance_xy(pvars->target_position, moby->position) < 12.0f && pvars->f4C8 != 0)) {
                    moby_start_action_pal(moby, 7, trooper_throw_action, 1, 0, 0, 0.0f);
                }
            }
        } else if (pvars->f123 != 2 && pvars->f123 != 0xA && pvars->f123 != 0xB) {
            moby_mover_hold_position(moby);
        }
        break;
    case 5:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        active = 0;
        if (set_once(moby)) {
            pvars->f4A2 = FRAMES(rand_int_pal(100, 400));
            pvars->f4D4 = FRAMES(rand_int_pal(140, 320));
            moby_set_anim_mask_bit(moby, 3, 0);
            pvars->walk_speed = rand_range_pal(1.7f, 1.7f);
        }
        if (pvars->f123 == 0) {
            if (!func_L01_004C3088(moby, 0)) {
                pvars->f4A2 = FRAMES(rand_int_pal(100, 400));
            }
            if (pvars->target) {
                func_L01_005B93B8(moby, pvars->target);
            }
            if (distance_xy(pvars->target_position, moby->position) < 8.0f) {
                moby_try_circle_point(moby, pvars->target_position, pvars->circle_turn_rate * 0.017453292f, pvars->walk_speed * 0.020000001f);
            } else {
                moby_walk_to_pal(moby, pvars->target_position, pvars->walk_speed * 0.020000001f);
            }
            if (pvars->target && fabs_asm(vec_z(pvars->target_position) - vec_z(moby->position)) < 2.0f &&
                (pvars->f140 == pvars->target || distance_xy(pvars->target_position, moby->position) < 2.5f)) {
                moby_start_action_pal(moby, 0xB, trooper_strike_action, 0, 0, 0, 0.0f);
            }
        } else if (pvars->f123 != 2 && pvars->f123 != 0xB) {
            moby_mover_hold_position(moby);
        }
        break;
    case 6:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        active = 0;
        if (set_once(moby)) {
            path_find_best_point_by_id(&pvars->goal_position, &moby->position, pvars->nav_target, func_L01_005C1050(pvars->nav_link_id), 0.0f, 0);
        }
        if (pvars->f123 != 2) {
            moby_walk_to_pal(moby, pvars->goal_position, pvars->walk_speed * 0.020000001f);
            if ((moby_get_motion_vars_pal(moby)->f4 & 4) || (moby_get_motion_vars_pal(moby)->f4 & 0x200)) {
                moby_start_action_pal(moby, 2, trooper_hop_action, 0, 0, 0, 0.0f);
            }
        }
        break;
    case 7:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        active = 0;
        if (pvars->f123 != 2) {
            path_find_best_point_by_id(&pvars->goal_position, &moby->position, pvars->nav_target, func_L01_005C1050(pvars->nav_link_id), 0.0f, 0);
            moby_start_action_pal(moby, 2, trooper_jump_action, 0, 0, 0, 0.0f);
        }
        break;
    case 8:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        active = 0;
        if (moby_follow_spline_by_index(moby, pvars->spline_index, pvars->walk_speed * 0.020000001f)) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 9:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        active = 0;
        moby_walk_to_pal(moby, pvars->goal_position, pvars->walk_speed * 0.020000001f);
        if ((u8)near_goal(moby, pvars)) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 10:
        if (set_once(moby)) {
            pvars->walk_timer = FRAMES(rand_int_pal(0, 90));
        }
        active = 0;
        if (timer_tick_short(&pvars->walk_timer)) {
            trooper_randomize_look(moby);
            spawn_effect_class_dispatch(D_221280, moby, &moby->position, &moby->fF0, 0, 0, 0);
            pvars->f4B0 = 0x75;
            pvars->f38F = 1;
            func_00474368(moby, 1, -1);
        }
        break;
    case 11:
        if (set_once(moby)) {
            pvars->walk_timer = FRAMES(rand_int_pal(30, 60));
        }
        moby_mover_hold_position(moby);
        if (timer_tick_short(&pvars->walk_timer)) {
            func_L01_0055DD70(moby, &moby->position, &moby->fF0, 1, 2, 3, 37, 37, 0xFF8040, 0x8F1010);
        }
        break;
    case 12:
        if (set_once(moby)) {
            pvars->walk_timer = FRAMES(rand_int_pal(0, 90));
            if (pvars->f4CC == 0) {
                trooper_randomize_look(moby);
                moby_start_action_pal(moby, 9, trooper_no_collision_action, 0, 0, 0, 0.0f);
                moby->position = vu0_add_z(moby->position, vu0_const_x(0x3DCCCCCD));
            }
        }
        moby->mode_flags &= ~0x1000;
        active = 0;
        if (pvars->walk_timer >= 0 && timer_tick_short(&pvars->walk_timer)) {
            pvars->f4B0 = 0x75;
            moby_start_action_pal(moby, 5, trooper_handle_break_event, 0, 0, 0, 0.0f);
            pvars->walk_timer = -1;
        }
        break;
    case 13:
        if (set_once(moby)) {
            {
                Moby *spawned[15];
                s32 first, second;
                vu0_q p2, d2, p3, d3, d4, p4, p5, velocity;
                vu0_q center;
                s32 count;
                s32 i, j, k, m, n;
                f32 angle;
                f32 x;

                center = vu0_add_z(moby->position, vu0_load_x(pvars->center_height));
                count = 0;
                for (i = 0; i < 15; i++) {
                    if (rand_below_pal(2) == 0) {
                        Moby *piece;
                        s32 delay = 0xB4;

                        moby_get_bangle_mask(moby, &first, &second);
                        {
                            f32 heading = rand_angle_pal();
                            set_polar(&velocity, heading, rand_range_pal(3.0f, 6.0f) * 0.020000001f);
                        }
                        set_z(&velocity, rand_range_pal(3.0f, 6.0f) * 0.020000001f);
                        {
                            Vec rotation;
                            f32 life = rand_range_pal(10.0f, 20.0f);
                            rotation = moby->fF0;
                            piece = moby_spawn_debris(moby, 2, moby->class_id, i, center, &rotation, velocity, 0xFF, 0.0f, life, delay, 0, 0x80, 0);
                        }
                        spawned[count] = piece;
                        if (piece) {
                            count++;
                        }
                    }
                }
                angle = angle_xy(cameras[0], moby->position);
                x = vec_x_once(center);
                for (j = 19; j >= 0; j--) {
                    s32 spin = rand_range_signed_pal(2.0f, 5.0f);
                    f32 size, speed;
                    u8 *part;

                    set_x(&p2, x + rand_range_signed_pal(0.0f, 0.1f));
                    set_y(&p2, vec_y(center) + rand_range_signed_pal(0.0f, 0.1f));
                    set_z(&p2, vec_z(center) + rand_range_signed_pal(0.0f, 0.1f));
                    size = rand_range_pal(0.7f, 1.4f);
                    speed = rand_range_pal(3.5f, 5.0f);
                    set_polar(&d2, angle_add_pal(angle, rand_range_signed_pal(0.0f, 1.3962634f)), speed * 0.020000001f);
                    set_z(&d2, rand_range_pal(0.0f, 8.0f) * 0.020000001f);
                    part = func_L00_0061AB40(&p2, &d2, FRAMES(rand_int_pal(30, 50)), 0x6C182, spin, 0x30, 0x30, 0, size * 210000.0f, size * 0.1f * 210000.0f, 0.0064000003f);
                    if (part) {
                        part[2] = *particle_texture_table.f1A4;
                    }
                }
                x = vec_x_once(center);
                for (k = 19; k >= 0; k--) {
                    s32 spin = rand_range_signed_pal(2.0f, 5.0f);
                    f32 size, speed;
                    u8 *part;

                    set_x(&p3, x + rand_range_signed_pal(0.0f, 0.1f));
                    set_y(&p3, vec_y(center) + rand_range_signed_pal(0.0f, 0.1f));
                    set_z(&p3, vec_z(center) + rand_range_signed_pal(0.0f, 0.1f));
                    size = rand_range_pal(0.35f, 0.7f);
                    speed = rand_range_pal(3.5f, 5.0f);
                    set_polar(&d3, angle_add_pal(angle, rand_range_signed_pal(0.0f, 1.3962634f)), speed * 0.020000001f);
                    set_z(&d3, rand_range_pal(0.0f, 8.0f) * 0.020000001f);
                    part = func_L00_0061AB40(&p3, &d3, FRAMES(rand_int_pal(30, 50)), 0x6C182, spin, 0x30, 0x30, 0, size * 210000.0f, size * 0.05f * 210000.0f, 0.0064000003f);
                    if (part) {
                        part[2] = *particle_texture_table.f88;
                    }
                }
                x = vec_x_once(center);
                for (m = 9; m >= 0; m--) {
                    u8 *part;

                    vector_random_speed_pal(&d4, 0.08f, 0.14f);
                    p4 = center;
                    set_x(&p4, x + rand_range_pal(-0.7f, 0.7f));
                    set_y(&p4, vec_y(center) + rand_range_pal(-0.45f, 0.7f));
                    set_z(&p4, vec_z(center) + rand_range_pal(0.0f, 0.7f));
                    {
                        s32 divisor = 6;
                        s32 life = (rand_int_pal(10, 30) * 5 + 2) / divisor;
                        part = func_L00_0061AB40(&p4, &d4, life, 0x5A182, rand_int_pal(-1, -3), 0x20, 0, 0, 210000.0f, 315000.0f, 0.00040000002f);
                    }
                    if (part) {
                        part[3] = rand_below_pal(2) ? 0x48 : 0x44;
                        part[2] = *particle_texture_table.f5C;
                    }
                }
                for (n = 6; n >= 0; n--) {
                    f32 heading = rand_angle_pal();
                    f32 length = rand_range_pal(0.0f, 3.0f);
                    f32 size = rand_range_pal(0.0f, 1.5f);
                    f32 end = rand_range_pal(3.0f, 5.0f);
                    s32 life = rand_int_pal(100, 160);
                    u8 *part;

                    set_polar(&p5, heading, length);
                    p5 = vu0_add_xyz(p5, moby->position);
                    part = particle_spawn_fading_sprite(&p5, 0x5005D152, 0x0005D152, size, end, life);
                    if (part) {
                        part[3] = rand_below_pal(3) ? 0x48 : 0x44;
                    }
                }
            }
            flash(moby);
            func_00474368(moby, 0x13, -1);
        }
        break;
    case 19:
        if (set_once(moby)) {
            trooper_die(moby);
        }
        return;
    case 14:
        if (set_once(moby) && pvars->f4CC != 0) {
            trooper_randomize_look(moby);
            moby_start_action_pal(moby, 9, trooper_no_collision_action, 0, 0, 0, 0.0f);
            moby->position = vu0_add_z(moby->position, vu0_const_x(0x3DCCCCCD));
        }
        moby->mode_flags &= ~0x1000;
        break;
    case 18:
        if (set_once(moby)) {
            func_00489290(moby, 1);
            pvars->goal_position = vu0_add_xyz(moby->position, vu0_scale_xyz(moby->fC0, vu0_const_x(0x40C00000)));
            set_z(&pvars->goal_position, collision_ground_height(pvars->goal_position, 0, 0, 0.5f, 32.0f));
            moby->previous_state = 2;
            if (pvars->f4A8 >= 0) {
                moby_array[pvars->f4A8].fBE |= 4;
            }
            moby_start_action_pal(moby, 2, trooper_hop_action, 1, 0, 0, 0.0f);
        }
        break;
    }
    func_L01_004C2FD0(moby);
    func_L01_004C2F30(moby, active);
    trooper_update_visuals(moby);
}
