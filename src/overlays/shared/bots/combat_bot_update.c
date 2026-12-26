/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x33];
    u8 node;
    u8 pad034[0x38];
    s32 f6C;
    u8 pad070[0x9A];
    u8 point;
    u8 last;
    s32 *path;
} Follow;

typedef struct {
    u8 pad000[0x50];
    Follow follow;
    u8 pad160[0x310 - 0x50 - sizeof(Follow)];
    vu0_q target;
    Moby *enemy;
    u8 pad324[0x10];
    s32 f334;
    u8 pad338[0x45C - 0x338];
    s32 patrol_path;
    u8 pad460[8];
    s32 escape_path;
    u8 pad46C[0x485 - 0x46C];
    u8 f485;
    u8 pad486[0xA];
    vu0_q home;
    vu0_q goal;
    u8 pad4B0[0x20];
    s16 timer;
    s16 timer4D2;
    s16 f4D4;
    s16 f4D6;
    u8 f4D8;
    u8 pad4D9;
    u8 f4DA;
    u8 pad4DB;
    f32 aimSpeed;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x48];
    u8 mode;
    u8 pad6A[0x42];
    Vars *vars;
    u8 padB0[0xE];
    u8 entered;
    u8 padBF[0x39];
    f32 yaw;
};

typedef struct {
    u8 pad00[4];
    s32 flags;
} Anim;

extern s32 *level_splines[];

extern s32 timer_tick_short(s16 *);
extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 moby_compute_anim_time(void *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern Anim *moby_get_motion_vars(void *);
extern void moby_walk_to(Moby *, vu0_q, f32);
extern s32 moby_mover_hold_position(void *);
extern s32 moby_start_action(Moby *, s32, s32 (*)(s32, s32), s32, s32, s32, f32);
extern void moby_stop_action(void *, s32, s32);
extern u8 moby_get_action(void *);
extern u8 moby_get_jump_state(void *);
extern void ui_player_set_lock_owner_default_mp_menu(Moby *, vu0_q, f32, f32);
extern void combat_bot_init(Moby *);
extern void combat_bot_update_damage(void *);
extern void combat_bot_check_respawn(Moby *, s32);
extern void combat_bot_update_visuals(Moby *);
extern void combat_bot_die(void *, s32);
extern void combat_bot_continue_attack(void *);
extern void combat_bot_start_attack(void *, s64);
extern s32 combat_bot_target_in_attack_range(Moby *, s32);
extern void combat_bot_next_attack(Moby *);
extern vu0_q combat_bot_get_target_position(Moby *);
extern void combat_bot_spawn_ground_strike(Moby *, s32);
extern void combat_bot_apply_joint_damage(void *);
extern void combat_bot_fire_shot(void *);
extern void combat_bot_play_random_idle(void *);
extern s32 combat_bot_attack_action(s32, s32);
extern s32 func_L01_00495970(s32, s32);
extern void moby_set_far_drawing(Moby *, f32, f32, f32);
extern s32 func_L01_005A2F40(void *, void *);
extern vu0_q vector_random_offset_near_target(Moby *, vu0_q, f32);
extern s32 moby_follow_spline_by_index(Moby *, s32, f32);
extern u8 func_L01_005AF470(void *);
extern u8 func_L01_005B4F70(Moby *, s32);
extern u8 path_find_nearest_point(vu0_q, s32 *, s32);
extern f32 difficulty_scale_value(f32);
extern vu0_q projectile_lead_target(Moby *, void *, vu0_q, f32, f32);

/* Whether this is the first run of the current mode, and of the current state. */
static inline s32 enterMode(Moby *moby) {
    if (!(moby->entered & 2)) {
        moby->entered |= 2;
        return 1;
    }
    return 0;
}

/* Returns 1 on the first run of the current state and marks it. */
static inline s32 enterState(Moby *moby) {
    s32 first = (moby->entered ^ 1) & 1;

    if (first != 0) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

/* The squared length of a vector on the ground. */
static inline f32 lengthSquaredXY(vu0_q v) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(v));
    return vu0_read_x(sum[0]);
}

/* Whether the object is within the range of the point on the ground, and turned to it. */
static inline s64 isAt(Moby *moby, vu0_q point, f32 squaredRange, f32 angle, f32 tolerance) {
    u8 there = 0;
    if (lengthSquaredXY(vu0_sub_xyz(moby->position, point)) < squaredRange
        && angle_distance(moby->yaw, angle) < tolerance) {
        there = 1;
    }
    return there;
}

/* The heading from one point to another. */
static inline f32 heading(vu0_q from, vu0_q to) {
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* Runs the bot: its mode, then its state, then the shared bookkeeping. */
void combat_bot_update(Moby *moby) {
    Vars *vars;

    if (moby->mode == 0 && moby->state == 0) {
        combat_bot_init(moby);
    }
    combat_bot_update_damage(moby);
    vars = moby->vars;
    switch (moby->mode) {
    case 2:
        if (enterMode(moby)) {
            func_L01_005B4F70(moby, 0);
            if (vars->patrol_path != -1 && vars->f485 == 0) {
                moby_set_state(moby, 6, -1);
            }
        }
        if (func_L01_005A2F40(moby, &vars->target) != 0) {
            if (vars->escape_path != -1 && vars->f485 == 0) {
                moby_set_state(moby, 9, 4);
            } else {
                combat_bot_continue_attack(moby);
            }
        } else if (vars->f334 >= 0) {
            moby_set_state(moby, 8, 3);
        }
        break;
    case 3:
        if (enterMode(moby)) {
            func_L01_005B4F70(moby, 1);
            vars->timer4D2 = rand_int(0x78, 0xF0);
        }
        if (func_L01_005A2F40(moby, &vars->target) != 0) {
            combat_bot_continue_attack(moby);
        } else if (timer_tick_short(&vars->timer4D2) != 0) {
            moby_set_state(moby, 2, 2);
        }
        break;
    case 4:
        if (func_L01_005A2F40(moby, &vars->target) == 0 || vars->enemy == 0) {
            if (vars->follow.node != 0) {
                vars->follow.f6C = 0;
                moby_stop_action(moby, vars->follow.node, 0);
            }
            moby_set_state(moby, 2, 3);
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        break;
    }
    switch (moby->state) {
    case 2:
        if (enterState(moby)) {
            vars->timer = rand_int(0x78, 0x12C);
        }
        moby_mover_hold_position(moby);
        if (timer_tick_short(&vars->timer) != 0) {
            if (vars->f4D8 != 0 && rand_below(0xA) != 0) {
                moby_set_state(moby, 3, -1);
            } else {
                combat_bot_play_random_idle(moby);
            }
        }
        break;
    case 3: {
        vu0_q position;
        vu0_q goal;

        if (enterState(moby)) {
            vars->goal = vector_random_offset_near_target(moby, vars->home, 8.0f);
        }
        position = moby->position;
        goal = vars->goal;
        ui_player_set_lock_owner_default_mp_menu(moby, goal, 0.050000004f,
                          math_atan2(vec_x(goal) - vec_x(position), vec_y(goal) - vec_y(position)));
        if ((moby_get_motion_vars(moby)->flags & 4) || (moby_get_motion_vars(moby)->flags & 0x200)
            || (moby_get_motion_vars(moby)->flags & 0x400)) {
            if (rand_below(4) != 0) {
                moby_set_state(moby, 2, -1);
            } else {
                combat_bot_play_random_idle(moby);
            }
        }
        break;
    }
    case 4:
        if (enterState(moby)) {
            moby_start_action(moby, 1, 0, 0, 0, 0, 0.0f);
        }
        moby_mover_hold_position(moby);
        if (moby_get_action(moby) != 1) {
            moby_set_state(moby, 2, 2);
        }
        break;
    case 5:
        if (enterState(moby)) {
            moby_start_action(moby, 2, 0, 0, 0, 0, 0.0f);
        }
        moby_mover_hold_position(moby);
        if (moby_get_action(moby) != 2) {
            moby_set_state(moby, 2, 2);
        }
        break;
    case 6:
        if (enterState(moby)) {
            Follow *follow = &vars->follow;
            s32 *path = level_splines[vars->patrol_path];

            follow->path = path;
            follow->point = path_find_nearest_point(moby->position, path, 1);
            if (follow->point >= (path[0] >> 1)) {
                follow->last = 0;
            } else {
                follow->last = path[0] - 1;
            }
        }
        if (moby_follow_spline_by_index(moby, vars->patrol_path, 0.050000004f) != 0) {
            if (rand_below(4) == 0) {
                combat_bot_play_random_idle(moby);
            } else {
                moby_set_state(moby, 6, -1);
            }
        }
        break;
    case 7:
        moby_mover_hold_position(moby);
        break;
    case 8: {
        vu0_q spot = combat_bot_get_target_position(moby);
        f32 dx = vec_x(combat_bot_get_target_position(moby)) - vu0_lane_x(moby->position);
        f32 dy = vec_y(combat_bot_get_target_position(moby)) - vu0_lane_y(moby->position);

        moby_walk_to(moby, spot, math_atan2(dx, dy));
        break;
    }
    case 9:
        if (enterState(moby)) {
            if (vars->escape_path >= 0) {
                Follow *follow = &vars->follow;
                s32 *path = level_splines[vars->escape_path];

                follow->path = path;
                follow->point = path_find_nearest_point(moby->position, path, 1);
                follow->last = path[0] - 1;
            }
        }
        moby_follow_spline_by_index(moby, vars->escape_path, 0.10000001f);
        vars->f485 = 1;
        combat_bot_continue_attack(moby);
        break;
    case 10:
        if (vars->enemy != 0) {
            vars->target = projectile_lead_target(moby, vars->enemy, vu0_pack(vu0_xy_zero(), vu0_zw_const(0)), 0.6666667f, 0.0f);
        }
        if (enterState(moby)) {
            moby_start_action(moby, 5, func_L01_00495970, 0, 0, 0, 0.0f);
        }
        moby_mover_hold_position(moby);
        break;
    case 11:
        if (vars->enemy != 0) {
            vars->target = projectile_lead_target(moby, vars->enemy, vu0_pack(vu0_xy_zero(), vu0_zw_const(0)), 0.6666667f, 0.0f);
        }
        if (enterState(moby)) {
            vars->timer = 0xB4;
            vars->f4DA = 0xFF;
        }
        if (func_L01_005AF470(moby) == 6 && rand_below(4) == 0) {
            combat_bot_spawn_ground_strike(moby, rand_below(0xF));
        }
        moby_mover_hold_position(moby);
        if (timer_tick_short(&vars->timer) != 0) {
            moby_set_state(moby, 0xC, -1);
        }
        break;
    case 12:
        if (enterState(moby)) {
            moby_start_action(moby, 7, combat_bot_attack_action, 0, 0, 0, 0.0f);
        }
        moby_mover_hold_position(moby);
        break;
    case 13: {
        vu0_q spot;
        f32 angle;

        if (enterState(moby)) {
            vars->timer = 0x12C;
        }
        spot = combat_bot_get_target_position(moby);
        angle = heading(moby->position, spot);
        ui_player_set_lock_owner_default_mp_menu(moby, spot, 0.10000001f, angle);
        if (timer_tick_short(&vars->timer) != 0 || isAt(moby, spot, 49.0f, angle, 0.17453292f)) {
            vars->aimSpeed = difficulty_scale_value(rand_range(0.13333334f, 0.23333335f));
            moby_set_state(moby, 0xE, -1);
        } else if (combat_bot_target_in_attack_range(moby, 1) == 0) {
            combat_bot_next_attack(moby);
            vars->f4D4 = 0;
        }
        break;
    }
    case 14:
        if (vars->enemy != 0) {
            vars->target = projectile_lead_target(moby, vars->enemy, vu0_pack(vu0_xy_zero(), vu0_zw_const(0)), vars->aimSpeed, 0.0f);
        }
        if (enterState(moby)) {
            moby_start_action(moby, 8, combat_bot_attack_action, 0, 0, 0, 0.0f);
        }
        if (func_L01_005AF470(moby) == 8) {
            f32 time = moby_compute_anim_time(moby);

            if (time >= 13.0f && time <= 16.0f && rand_below(3) != 0) {
                combat_bot_fire_shot(moby);
            }
        }
        moby_mover_hold_position(moby);
        break;
    case 15: {
        vu0_q spot;
        f32 angle;

        if (enterState(moby)) {
            vars->timer = 0x12C;
        }
        spot = combat_bot_get_target_position(moby);
        angle = heading(moby->position, spot);
        ui_player_set_lock_owner_default_mp_menu(moby, spot, 0.10000001f, angle);
        if (isAt(moby, spot, 4.0f, angle, 0.34906584f)) {
            moby_set_state(moby, 0x10, -1);
        } else if (timer_tick_short(&vars->timer) != 0) {
            vars->f4D6 = 0;
            combat_bot_start_attack(moby, 0);
        } else if (combat_bot_target_in_attack_range(moby, 2) == 0) {
            combat_bot_next_attack(moby);
            vars->f4D4 = 0;
        }
        break;
    }
    case 16:
        if (enterState(moby)) {
            moby_start_action(moby, 9, combat_bot_attack_action, 0, 0, 0, 0.0f);
        }
        if (func_L01_005AF470(moby) == 9) {
            f32 time = moby_compute_anim_time(moby);

            if (time >= 10.0f && time <= 18.0f) {
                combat_bot_apply_joint_damage(moby);
            }
        }
        moby_mover_hold_position(moby);
        break;
    case 17:
        if (enterState(moby)) {
            moby_start_action(moby, 0xA, combat_bot_attack_action, 0, 0, 0, 0.0f);
        }
        moby_mover_hold_position(moby);
        break;
    case 18:
        if (enterState(moby)) {
            moby_start_action(moby, 0xB, combat_bot_attack_action, 0, 0, 0, 0.0f);
        }
        moby_mover_hold_position(moby);
        break;
    case 19:
        if (moby_get_jump_state(moby) == 0) {
            combat_bot_continue_attack(moby);
        }
        break;
    case 20:
        if (enterState(moby)) {
            combat_bot_die(moby, 0);
        }
        break;
    case 21:
        break;
    }
    combat_bot_check_respawn(moby, 1);
    combat_bot_update_visuals(moby);
    moby_set_far_drawing(moby, 32.0f, -1.0f, 0.0f);
}
