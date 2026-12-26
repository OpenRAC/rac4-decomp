/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x10A];
    u8 point;
    u8 last;
    s32 *path;
} Follow;

typedef struct {
    void (*f0)(Moby *);
    void (*f4)();
} Hook;

typedef struct {
    u8 pad000[0x50];
    Follow follow;
    u8 pad160[0x310 - 0x50 - sizeof(Follow)];
    vu0_q target;
    Moby *enemy;
    u8 pad324[0x10];
    s32 f334;
    u8 pad338[0x3A0 - 0x338];
    vu0_q jump_target;
    u8 pad3B0[0x2C];
    u16 jump_route_id;
    u8 pad3DE[0x45C - 0x3DE];
    s32 patrol_path;
    u8 pad460[8];
    s32 entry_path;
    u8 pad46C[0x485 - 0x46C];
    u8 entry_path_done;
    u8 pad486[0xA];
    vu0_q home;
    vu0_q goal;
    u8 pad4B0[0x40];
    s32 *route;
    s16 f4F4;
    s16 timer;
    s16 lost_target_timer;
    u8 pad4FA[8];
    u8 f502;
    u8 f503;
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
    u8 entered_flags;
    u8 padBF;
    vu0_q fC0;
    vu0_q fD0;
    u8 padE0[0x18];
    f32 yaw;
};

typedef struct {
    u8 pad00[4];
    s32 flags;
} Anim;

extern s32 *level_splines[];

extern s32 timer_tick_short(s16 *);
extern f32 math_atan2(f32, f32);
extern f32 moby_compute_anim_time(void *);
extern Hook *class_vtable_get(s32, s32, s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern Anim *moby_get_motion_vars(void *);
extern s32 moby_mover_hold_position(void *);
extern s32 moby_start_action(Moby *, s32, void (*)(s32, s32), s32, s32, s32, f32);
extern s32 moby_stop_action(Moby *, s32, s32);
extern s32 moby_get_action(void *);
extern s32 moby_get_jump_state(void *);
extern f32 moby_get_time_scale(void *);
extern s32 nav_link_get_spline_index(u16);
extern void func_L00_005663B0(Moby *, f32);
extern void ui_player_set_lock_owner_default_mp_menu(Moby *, vu0_q, f32, f32);
extern void jumping_bot_init(Moby *);
extern void jumping_bot_update_common(Moby *);
extern void jumping_bot_respawn_if_dead(Moby *, s32);
extern void jumping_bot_fade_out(Moby *);
extern void jumping_bot_die(Moby *, s32);
extern void jumping_bot_walk_toward(Moby *, vu0_q, f32);
extern void jumping_bot_start_attack(Moby *);
extern void jumping_bot_next_attack(Moby *);
extern vu0_q jumping_bot_get_target_position(Moby *);
extern void jumping_bot_fire_attack(Moby *);
extern void jumping_bot_hit_between_joints(Moby *);
extern void jumping_bot_play_random_idle(Moby *);
extern void jumping_bot_spawn_2605_action(s32, s32);
extern void jumping_bot_attack_end_action(s32, s32);
extern void jumping_bot_jump_action_callback(s32, s32);
extern void jumping_bot_chain_first_attack_action(s32, s32);
extern s32 func_L01_005A2F40(void *, void *);
extern vu0_q vector_random_offset_near_target(Moby *, vu0_q, f32);
extern s32 moby_follow_spline_by_index(Moby *, s32, f32);
extern void moby_motion_move(Moby *, vu0_q, f32);
extern void moby_motion_launch(Moby *, vu0_q);
extern void moby_jump_to(Moby *, vu0_q, f32);
extern u8 func_L01_005AF470(void *);
extern void func_L01_005B4F70(Moby *, s32);
extern void path_find_best_segment(void *, void *, void *, void *, f32, s32);
extern u8 path_find_nearest_point(vu0_q, s32 *, s32);

/* Returns 1 the first time it is called for the current mode, and marks it. */
static inline s32 enterMode(Moby *moby) {
    if (!(moby->entered_flags & 2)) {
        moby->entered_flags |= 2;
        return 1;
    }
    return 0;
}

/* Returns 1 the first time it is called for the current state, and marks it. */
static inline s32 enterState(Moby *moby) {
    s32 first = (moby->entered_flags ^ 1) & 1;

    if (first != 0) {
        moby->entered_flags |= 1;
        return 1;
    }
    return 0;
}

/* Clears z and w of a vector. */
static inline vu0_q clearZW(vu0_q v) {
    vu0_q zero = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0, 0));

    __asm__("vmove.zw %0, %1" : "+j"(v) : "j"(zero));
    return v;
}

/* Squared length of a vector's x and y. */
static inline f32 lengthSquaredXY(vu0_q v) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(v));
    return vu0_read_x(sum[0]);
}

/* Squared ground distance from a moby to a point. */
static inline f32 distanceSquaredXY(Moby *moby, vu0_q point) {
    return lengthSquaredXY(vu0_sub_xyz(moby->position, point));
}

/* Walks the moby toward a point, heading at it. */
static inline void face(Moby *moby, vu0_q goal) {
    vu0_q position = moby->position;

    jumping_bot_walk_toward(moby, goal,
                      math_atan2(vec_x(goal) - vec_x(position), vec_y(goal) - vec_y(position)));
}

/* Runs the bot: its mode, then its state, then the shared bookkeeping. */
void jumping_bot_update(Moby *moby) {
    Vars *vars;

    if (moby->mode == 0 && moby->state == 0) {
        jumping_bot_init(moby);
    }
    jumping_bot_update_common(moby);
    vars = moby->vars;
    switch (moby->mode) {
    case 1:
        break;
    case 2:
        if (enterMode(moby)) {
            func_L01_005B4F70(moby, 0);
            if (vars->patrol_path != -1 && vars->entry_path_done == 0) {
                moby_set_state(moby, 6, -1);
            }
        }
        if (func_L01_005A2F40(moby, &vars->target) != 0) {
            if (vars->entry_path != -1 && vars->entry_path_done == 0) {
                moby_set_state(moby, 9, 4);
            } else {
                jumping_bot_start_attack(moby);
            }
        } else if (vars->f334 >= 0) {
            if (vars->entry_path != -1 && vars->entry_path_done == 0) {
                moby_set_state(moby, 9, 3);
            } else {
                moby_set_state(moby, 8, 3);
            }
        }
        break;
    case 3:
        if (enterMode(moby)) {
            func_L01_005B4F70(moby, 1);
            vars->lost_target_timer = rand_int(0x78, 0xF0);
        }
        if (moby->state != 9) {
            if (func_L01_005A2F40(moby, &vars->target) != 0) {
                jumping_bot_start_attack(moby);
            } else if (timer_tick_short(&vars->lost_target_timer) != 0) {
                moby_set_state(moby, 2, 2);
            }
        }
        break;
    case 4:
        if (enterMode(moby)) {
            func_L01_005B4F70(moby, 1);
        }
        if (func_L01_005A2F40(moby, &vars->target) == 0 || vars->enemy == 0) {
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
        func_L00_005663B0(moby, moby->yaw);
        if (timer_tick_short(&vars->timer) != 0) {
            if (vars->f503 != 0 && rand_below(0xA) != 0) {
                moby_set_state(moby, 3, -1);
            } else {
                jumping_bot_play_random_idle(moby);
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
        ui_player_set_lock_owner_default_mp_menu(moby, goal, 0.16666667f,
                          math_atan2(vec_x(goal) - vec_x(position), vec_y(goal) - vec_y(position)));
        if ((moby_get_motion_vars(moby)->flags & 4) || (moby_get_motion_vars(moby)->flags & 0x200)
            || (moby_get_motion_vars(moby)->flags & 0x400)) {
            if (rand_below(4) != 0) {
                moby_set_state(moby, 2, -1);
            } else {
                jumping_bot_play_random_idle(moby);
            }
        }
        break;
    }
    case 4:
        if (enterState(moby)) {
            moby_start_action(moby, 1, 0, 0, 0, 0, 0.0f);
        }
        func_L00_005663B0(moby, moby->yaw);
        if (moby_get_action(moby) != 1) {
            moby_set_state(moby, 2, 2);
        }
        break;
    case 5:
        if (enterState(moby)) {
            moby_start_action(moby, 2, 0, 0, 0, 0, 0.0f);
        }
        func_L00_005663B0(moby, moby->yaw);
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
            if (!(follow->point < (path[0] >> 1))) {
                follow->last = 0;
            } else {
                follow->last = path[0] - 1;
            }
        }
        if (moby_follow_spline_by_index(moby, vars->patrol_path, 0.16666667f) != 0) {
            if (rand_below(4) == 0) {
                jumping_bot_play_random_idle(moby);
            } else {
                moby_set_state(moby, 6, -1);
            }
        }
        break;
    case 7:
        func_L00_005663B0(moby, moby->yaw);
        break;
    case 8: {
        vu0_q spot = jumping_bot_get_target_position(moby);
        f32 dx = vec_x(jumping_bot_get_target_position(moby)) - vu0_lane_x(moby->position);
        f32 ty = vec_y(jumping_bot_get_target_position(moby));

        jumping_bot_walk_toward(moby, spot, math_atan2(dx, ty - vu0_lane_y(moby->position)));
        break;
    }
    case 9:
        if (enterState(moby)) {
            if (vars->entry_path >= 0) {
                Follow *follow = &vars->follow;
                s32 *path = level_splines[vars->entry_path];

                follow->path = path;
                follow->point = path_find_nearest_point(moby->position, path, 1);
                follow->last = path[0] - 1;
            }
        }
        if (moby_follow_spline_by_index(moby, vars->entry_path, 0.16666667f) != 0) {
            vars->entry_path_done = 1;
            jumping_bot_start_attack(moby);
        }
        break;
    case 10:
        face(moby, vars->goal);
        if (distanceSquaredXY(moby, vars->goal) < 4.0f) {
            vars->entry_path_done = 1;
            jumping_bot_start_attack(moby);
        }
        break;
    case 11: {
        if (enterState(moby)) {
            s32 index = nav_link_get_spline_index(vars->jump_route_id);
            s32 *route = level_splines[index];

            vars->route = route;
            path_find_best_segment(&vars->goal, &moby->position, &vars->jump_target, route, (f32)vars->f4F4, 0);
        }
        face(moby, vars->goal);
        if ((moby_get_motion_vars(moby)->flags & 4)
            || distanceSquaredXY(moby, vars->goal) < 4.0f) {
            moby_set_state(moby, 0xC, -1);
        } else if (moby_get_motion_vars(moby)->flags & 0x200) {
            moby_set_state(moby, 2, 2);
        }
        break;
    }
    case 12:
        if (enterState(moby)) {
            vu0_q to = vu0_sub_xyz(vars->goal, moby->position);

            to = vu0_resize_xy(&to, 0.083333336f);
            to = vu0_set_z(to, vu0_const_x(0x3E088889));
            moby_motion_launch(moby, to);
            moby_start_action(moby, 0xD, jumping_bot_jump_action_callback, 0, 0, 0, 0.0f);
        }
        break;
    case 13:
        face(moby, vars->goal);
        if (moby_get_motion_vars(moby)->flags & 4) {
            moby_set_state(moby, 0xE, -1);
        }
        break;
    case 14:
        if (enterState(moby)) {
            vu0_q point;
            vu0_q dir;
            f32 height;
            f32 z;
            vu0_q position;

            position = moby->position;
            dir = clearZW(vu0_sub_xyz(vars->jump_target, position));
            path_find_best_segment(&point, &moby->position, &vars->jump_target, vars->route, 0.0f, 0);
            height = (vu0_lane_z(point) + 1.0f) - vu0_load_f((f32 *)&moby->position + 2);
            {
                vu0_q push = vu0_resize_xy(&dir, 1.7f);
                point = vu0_add_xyz(point, push);
            }
            z = collision_ground_height(point, 0, 0, 1.0f, 32.0f);
            point = vu0_set_z(point, vu0_float_x(z));
            vars->goal = point;
            moby_jump_to(moby, point, height);
            moby_start_action(moby, 0xD, jumping_bot_jump_action_callback, 0, 0, 0, 0.0f);
        }
        break;
    case 15: {
        vu0_q target = jumping_bot_get_target_position(moby);
        vu0_q position = moby->position;

        jumping_bot_walk_toward(moby, target,
                          math_atan2(vec_x(target) - vec_x(position), vec_y(target) - vec_y(position)));
        if (distanceSquaredXY(moby, target) < 4.0f) {
            moby_start_action(moby, 0xA, jumping_bot_chain_first_attack_action, 0, 0, 1, 0.0f);
            moby_set_state(moby, 0x10, -1);
        }
        break;
    }
    case 16:
        if (enterState(moby)) {
            vars->f502 = 0;
        }
        func_L00_005663B0(moby, moby->yaw);
        if (func_L01_005AF470(moby) == 0xA) {
            f32 d = moby_compute_anim_time(moby);

            if (d >= 7.0f && d <= 10.0f) {
                jumping_bot_fire_attack(moby);
            }
        }
        break;
    case 17:
        if (enterState(moby)) {
            vars->f502 = 0;
        }
        func_L00_005663B0(moby, moby->yaw);
        if (func_L01_005AF470(moby) == 6) {
            f32 d = moby_compute_anim_time(moby);

            if ((d >= 9.0f && d <= 11.0f) || (d >= 20.0f && d <= 22.0f)) {
                jumping_bot_fire_attack(moby);
            }
        }
        break;
    case 18: {
        s32 fired;

        if (enterState(moby)) {
            vars->f502 = 0;
        }
        fired = 0;
        if (func_L01_005AF470(moby) == 9) {
            f32 d = moby_compute_anim_time(moby);

            if (d >= 16.0f && d <= 20.0f) {
                jumping_bot_hit_between_joints(moby);
            }
            if (d >= 13.0f && d <= 21.0f) {
                vu0_q v;

                fired = 1;
                v = moby->fC0;
                moby_motion_move(moby, vu0_scale_xyz(v, vu0_float_x(moby_get_time_scale(moby) * 0.16666667f)), moby->yaw);
            } else {
                moby_mover_hold_position(moby);
            }
        }
        if (!fired) {
            func_L00_005663B0(moby, moby->yaw);
        }
        break;
    }
    case 19:
        if (enterState(moby)) {
            moby_start_action(moby, 7, jumping_bot_spawn_2605_action, 0, 0, 0, 0.0f);
        }
        {
            f32 dx = vec_x(jumping_bot_get_target_position(moby)) - vu0_lane_x(moby->position);
            f32 ty = vec_y(jumping_bot_get_target_position(moby));

            func_L00_005663B0(moby, math_atan2(dx, ty - vu0_lane_y(moby->position)));
        }
        break;
    case 20:
        if (enterState(moby)) {
            vars->timer = 0x3C;
        }
        func_L00_005663B0(moby, moby->yaw);
        if (timer_tick_short(&vars->timer) != 0) {
            moby_stop_action(moby, 8, 0);
            jumping_bot_next_attack(moby);
        }
        break;
    case 21:
        if (enterState(moby)) {
            moby_start_action(moby, 4, jumping_bot_attack_end_action, 0, 0, 0, 0.0f);
        }
        if (func_L01_005AF470(moby) == 4) {
            f32 d = moby_compute_anim_time(moby);

            if (d >= 6.5f && d <= 18.0f) {
                moby_motion_move(moby, vu0_resize_xy(&moby->fD0, moby_get_time_scale(moby) * 0.083333336f), moby->yaw);
            } else {
                moby_mover_hold_position(moby);
            }
        }
        break;
    case 22:
        if (enterState(moby)) {
            moby_start_action(moby, 3, jumping_bot_attack_end_action, 0, 0, 0, 0.0f);
        }
        if (func_L01_005AF470(moby) == 3) {
            f32 d = moby_compute_anim_time(moby);

            if (d >= 6.5f && d <= 20.5f) {
                moby_motion_move(moby, vu0_resize_xy(&moby->fD0, moby_get_time_scale(moby) * -0.083333336f), moby->yaw);
            } else {
                moby_mover_hold_position(moby);
            }
        }
        break;
    case 23:
        if (enterState(moby)) {
            moby_start_action(moby, 5, jumping_bot_attack_end_action, 0, 0, 0, 0.0f);
        }
        if (func_L01_005AF470(moby) == 5) {
            f32 d = moby_compute_anim_time(moby);

            if (d >= 7.0f && d <= 20.0f) {
                moby_motion_move(moby, vu0_resize_xy(&moby->fC0, moby_get_time_scale(moby) * -0.083333336f), moby->yaw);
            } else {
                moby_mover_hold_position(moby);
            }
        }
        break;
    case 24:
        func_L00_005663B0(moby, moby->yaw);
        if (moby_get_action(moby) != 0xB) {
            jumping_bot_next_attack(moby);
        }
        break;
    case 25:
        if (moby_get_jump_state(moby) == 0) {
            jumping_bot_start_attack(moby);
        }
        break;
    case 26:
        if (enterState(moby)) {
            Hook *hook = class_vtable_get(0x20ED, 0x12, 8);

            if (hook != 0) {
                hook->f4();
            }
            jumping_bot_die(moby, 0);
            return;
        }
        break;
    case 1:
    case 27:
        break;
    }
    jumping_bot_respawn_if_dead(moby, 1);
    jumping_bot_fade_out(moby);
}
