/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x10A];
    u8 point;
    u8 last;
    s32 *path;
} Follow;

typedef struct {
    s32 f0;
    void (*f4)(void);
} Hook;

typedef struct {
    u8 pad00[4];
    s32 flags;
} Anim;

typedef struct {
    u8 pad000[0x50];
    Follow follow;
    u8 pad160[0x310 - 0x50 - sizeof(Follow)];
    vu0_q target;
    void *enemy;
    u8 pad324[0x334 - 0x324];
    s32 f334;
    u8 pad338[0x3A0 - 0x338];
    u8 sub3A0[0x3C];
    u16 f3DC;
    u8 pad3DE[6];
    f32 f3E4;
    u8 pad3E8[0x45C - 0x3E8];
    s32 intro_path;
    u8 pad460[8];
    s32 move_path;
    s32 f46C;
    u8 pad470[0x485 - 0x470];
    u8 f485;
    u8 pad486[0x610 - 0x486];
    vu0_q home;
    vu0_q goal;
    vu0_q lastTarget;
    u8 pad640[0x670 - 0x640];
    s32 *route;
    u8 pad674[4];
    s16 timer;
    s16 mode_timer;
    u8 pad67C[2];
    s16 attack_kind;
    s16 route_point;
    u8 f682;
    u8 pad683;
    u8 f684;
    u8 pad685[3];
    u8 f688;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x69 - 0x21];
    u8 mode;
    u8 pad6A[0xAC - 0x6A];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 entered;
    u8 padBF[0xF8 - 0xBF];
    f32 yaw;
} Moby;

extern s32 *level_splines[];
extern s32 D_002239D0;
extern s32 D_00222B50[2];

extern s32 timer_tick_short(s16 *);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 moby_compute_anim_time(void *);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern Hook *class_vtable_get(s32, s32, s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern Anim *moby_get_motion_vars(void *);
extern void moby_walk_to(Moby *, vu0_q, f32);
extern s32 moby_start_action(Moby *, s32, void (*)(void), s32, s32, s32, f32);
extern u8 moby_get_action(void *);
extern u8 moby_get_jump_state(void *);
extern s32 nav_link_get_spline_index(u16);
extern vu0_q vector_level_from_angle(void *, f32, f32);
extern void ui_player_set_lock_owner_default_mp_menu(Moby *, vu0_q, f32, f32);
extern void route_trooper_init(Moby *);
extern void route_trooper_update_damage(Moby *);
extern void route_trooper_reset_if_destroyed(Moby *, s32);
extern void route_trooper_post_update(Moby *);
extern void route_trooper_die(Moby *, s32);
extern void route_trooper_turn_toward_target(Moby *, s32, s32);
extern void route_trooper_run_to(Moby *, vu0_q, s32);
extern void route_trooper_choose_next_state(Moby *);
extern void route_trooper_start_attack(Moby *, s32);
extern vu0_q func_L01_004B3898(Moby *);
extern void route_trooper_blade_attack(Moby *);
extern void route_trooper_start_fidget(Moby *);
extern void route_trooper_launch_callback(void);
extern void route_trooper_attack_action_callback(void);
extern void route_trooper_lob_anim_callback(void);
extern void route_trooper_shot_anim_callback(void);
extern void func_L01_004B4290(vu0_q *, vu0_q *, f32);
extern s32 func_L01_005A2F40(void *, void *);
extern vu0_q moby_group_find_second_best_spot(Moby *, s32);
extern vu0_q vector_random_offset_near_target(Moby *, vu0_q, f32);
extern s32 moby_follow_spline_by_index(Moby *, s32, f32);
extern void moby_motion_launch(Moby *, vu0_q);
extern u8 func_L01_005B4F70(Moby *, s32);
extern void path_find_best_segment(void *, void *, void *, void *, f32, s32);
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

static inline s32 enterState(Moby *moby) {
    s32 first = (moby->entered ^ 1) & 1;

    if (first != 0) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

/* The horizontal direction at a right angle to the vector. */
static inline vu0_q sideways(Vars *vars) {
    vu0_q up[1];
    vu0_q along;
    vu0_q *node;

    up[0] = vu0_rotated_axis();
    node = (vu0_q *)(vars->route_point * 16 + (s32)vars->route);
    along = vu0_sub_xyz(node[2], node[1]);
    return vu0_cross_xyz(along, up[0], along);
}

static inline f32 lengthSquaredXY(vu0_q v) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(v));
    return vu0_read_x(sum[0]);
}

static inline f32 dotXYZ(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_dot_xyz(a, b);
    return vu0_read_x(sum[0]);
}

/* A vector that is handed on by address. */
typedef struct {
    vu0_q q;
} Vector;

/* The way from one point to another. */
static inline vu0_q way(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

/* Steers the aim at the enemy. */
static inline void track(Moby *moby, Vars *vars, f32 speed) {
    f32 step = difficulty_scale_value(speed);
    vu0_q aim = projectile_lead_target(moby, vars->enemy, vu0_pack(vu0_xy_zero(), vu0_zw_const(0)), step, 0.0f);

    vars->target = aim;
    vars->lastTarget = aim;
}

/* Goes on to state 18 when it has arrived, or when something stopped it on the way. */
static inline void checkArrival(Moby *moby, Vars *vars) {
    vu0_q at = func_L01_004B3898(moby);

    if (lengthSquaredXY(vu0_sub_xyz(moby->position, at)) < 36.0f) {
        vars->attack_kind = 0;
        moby_set_state(moby, 18, -1);
    } else if ((moby_get_motion_vars(moby)->flags & 4) || (moby_get_motion_vars(moby)->flags & 0x200)) {
        moby_set_state(moby, 18, -1);
    }
}

/* Runs a trooper: its mode, then its state, then what all states share. */
void route_trooper_update(Moby *moby) {
    Vars *vars;

    if (moby->mode == 0 && moby->state == 0) {
        route_trooper_init(moby);
    }
    route_trooper_update_damage(moby);
    vars = moby->vars;
    switch (moby->mode) {
    case 1:
    case 2:
        break;
    case 3:
        if (enterMode(moby)) {
            func_L01_005B4F70(moby, 0);
            if (vars->intro_path != -1 && vars->f485 == 0) {
                moby_set_state(moby, 7, -1);
            }
        }
        if (func_L01_005A2F40(moby, &vars->target) != 0) {
            if (vars->move_path != -1 && vars->f485 == 0) {
                moby_set_state(moby, 10, 5);
            } else {
                route_trooper_choose_next_state(moby);
            }
        } else if (vars->f334 >= 0) {
            moby_set_state(moby, 9, 4);
        }
        break;
    case 4:
        if (enterMode(moby)) {
            func_L01_005B4F70(moby, 1);
            vars->mode_timer = rand_int(120, 240);
        }
        if (func_L01_005A2F40(moby, &vars->target) != 0) {
            route_trooper_choose_next_state(moby);
        } else if (timer_tick_short(&vars->mode_timer) != 0) {
            moby_set_state(moby, 3, 3);
        }
        break;
    case 5:
        if (func_L01_005A2F40(moby, &vars->target) == 0 || vars->enemy == 0) {
            moby_set_state(moby, 3, 4);
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    }
    switch (moby->state) {
    case 3:
        if (enterState(moby)) {
            vars->timer = rand_int(120, 300);
        }
        route_trooper_turn_toward_target(moby, 0, 0);
        if (timer_tick_short(&vars->timer) != 0) {
            if (vars->f682 != 0 && rand_below(10) != 0) {
                moby_set_state(moby, 4, -1);
            } else {
                route_trooper_start_fidget(moby);
            }
        }
        break;
    case 4: {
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
                moby_set_state(moby, 3, -1);
            } else {
                route_trooper_start_fidget(moby);
            }
        }
        break;
    }
    case 5:
        if (enterState(moby)) {
            moby_start_action(moby, 1, 0, 0, 0, 0, 0.0f);
        }
        route_trooper_turn_toward_target(moby, 0, 0);
        if (moby_get_action(moby) != 1) {
            moby_set_state(moby, 3, 3);
        }
        break;
    case 6:
        if (enterState(moby)) {
            moby_start_action(moby, 2, 0, 0, 0, 0, 0.0f);
        }
        route_trooper_turn_toward_target(moby, 0, 0);
        if (moby_get_action(moby) != 2) {
            moby_set_state(moby, 3, 3);
        }
        break;
    case 7:
        if (enterState(moby)) {
            Follow *follow = &vars->follow;
            s32 *path = level_splines[vars->intro_path];

            follow->path = path;
            follow->point = path_find_nearest_point(moby->position, path, 1);
            if (follow->point >= (path[0] >> 1)) {
                follow->last = 0;
            } else {
                follow->last = path[0] - 1;
            }
        }
        if (moby_follow_spline_by_index(moby, vars->intro_path, 0.050000004f) != 0) {
            if (rand_below(4) == 0) {
                route_trooper_start_fidget(moby);
            } else {
                moby_set_state(moby, 7, -1);
            }
        }
        break;
    case 8:
        route_trooper_turn_toward_target(moby, 0, 0);
        break;
    case 9:
        route_trooper_run_to(moby, func_L01_004B3898(moby), 1);
        break;
    case 10:
        if (enterState(moby)) {
            if (vars->move_path >= 0) {
                Follow *follow = &vars->follow;
                s32 *path = level_splines[vars->move_path];

                follow->path = path;
                follow->point = path_find_nearest_point(moby->position, path, 1);
                follow->last = path[0] - 1;
            }
        }
        if (moby_follow_spline_by_index(moby, vars->move_path, 0.10000001f) != 0) {
            vars->f485 = 1;
            route_trooper_choose_next_state(moby);
        }
        break;
    case 11:
        moby_walk_to(moby, vars->goal, 0.10000001f);
        if (lengthSquaredXY(vu0_sub_xyz(moby->position, vars->goal)) < 4.0f) {
            vars->f485 = 1;
            route_trooper_choose_next_state(moby);
        }
        break;
    case 12:
        if (enterState(moby)) {
            s32 index = nav_link_get_spline_index(vars->f3DC);
            s32 *route = level_splines[index];

            vars->route = route;
            path_find_best_segment(&vars->goal, &moby->position, vars->sub3A0, route, (f32)vars->route_point, 0);
        }
        route_trooper_run_to(moby, vars->goal, 0);
        if ((moby_get_motion_vars(moby)->flags & 4)
            || lengthSquaredXY(vu0_sub_xyz(moby->position, vars->goal)) < 0.040000003f) {
            moby_set_state(moby, 13, -1);
        } else if (moby_get_motion_vars(moby)->flags & 0x200) {
            moby_set_state(moby, 3, 3);
        }
        break;
    case 13:
        if (enterState(moby)) {
            vu0_q side = sideways(vars);
            vu0_q to = vu0_sub_xyz(func_L01_004B3898(moby), moby->position);

            if (dotXYZ(side, to) < 0.0f) {
                side = vu0_scale_xyz(side, vu0_const_x(0xBF800000));
            }
            side = vu0_resize_xy(&side, 0.083333336f);
            moby_motion_launch(moby, vu0_set_z(side, vu0_const_x(0x3E088889)));
            moby_start_action(moby, 3, route_trooper_launch_callback, 0, 0, 0, 0.0f);
        }
        break;
    case 14:
        if (enterState(moby)) {
            Vector spot;
            s32 index = nav_link_get_spline_index(vars->f3DC);
            s32 *route = level_splines[index];
            vu0_q dir;

            vars->route = route;
            path_find_best_segment(&spot.q, &moby->position, vars->sub3A0, route, 0.0f, 0);
            dir = vu0_resize_copy_xy(way(spot.q, moby->position), vars->f3E4);
            vars->goal = vu0_add_xyz(spot.q, dir);
        }
        route_trooper_run_to(moby, vars->goal, 0);
        if (moby_get_motion_vars(moby)->flags & 4) {
            moby_set_state(moby, 15, -1);
        }
        break;
    case 15:
        if (enterState(moby)) {
            vu0_q point;

            path_find_best_segment(&point, &moby->position, vars->sub3A0, vars->route, 0.0f, 0);
            point = vu0_sub_xyz(point, moby->position);
            point = vu0_resize_copy(point, 0.16666667f);
            point = vu0_set_z(point, vu0_const_x(0x3E800000));
            moby_motion_launch(moby, point);
            moby_start_action(moby, 3, route_trooper_launch_callback, 0, 0, 0, 0.0f);
        }
        break;
    case 16:
        if (enterState(moby)) {
            vu0_q centre = func_L01_004B3898(moby);
            f32 reach = rand_range(8.0f, 30.0f);
            vu0_q position = moby->position;
            f32 yaw = math_atan2(vec_x(position) - vec_x(centre), vec_y(position) - vec_y(centre));

            yaw = angle_add(yaw, rand_range(-0.2617994f, 0.2617994f));
            centre = vu0_add_xyz(centre, vector_level_from_angle(&D_002239D0, reach, yaw));
            vars->goal = centre;
        }
        route_trooper_run_to(moby, vars->goal, 1);
        checkArrival(moby, vars);
        break;
    case 17:
        if (enterState(moby)) {
            vars->goal = moby_group_find_second_best_spot(moby, vars->f46C);
        }
        route_trooper_run_to(moby, vars->goal, 0);
        checkArrival(moby, vars);
        break;
    case 18: {
        vu0_q aim;
        vu0_q position;

        route_trooper_turn_toward_target(moby, 1, 1);
        aim = func_L01_004B3898(moby);
        position = moby->position;
        if (angle_distance(moby->yaw, math_atan2(vec_x(aim) - vec_x(position), vec_y(aim) - vec_y(position)))
            < 0.2617994f) {
            route_trooper_start_attack(moby, vars->attack_kind);
        }
        break;
    }
    case 19: {
        f32 time;

        if (enterState(moby)) {
            vars->f684 = 0;
            moby_start_action(moby, 4, route_trooper_attack_action_callback, 0, 0, 0, 0.0f);
        }
        time = moby_compute_anim_time(moby);
        if (time > 19.0f && time < 25.0f) {
            route_trooper_blade_attack(moby);
        }
        route_trooper_turn_toward_target(moby, 1, 0);
        break;
    }
    case 20:
        if (vars->enemy != 0) {
            track(moby, vars, 0.33333334f);
        }
        if (enterState(moby)) {
            moby_start_action(moby, 5, route_trooper_lob_anim_callback, 0, 0, 0, 0.0f);
        }
        route_trooper_turn_toward_target(moby, 1, 0);
        break;
    case 21:
        if (enterState(moby)) {
            moby_start_action(moby, 6, route_trooper_shot_anim_callback, 0, 0, 0, 0.0f);
            vars->f688 = 1;
        }
        if (vars->enemy != 0) {
            track(moby, vars, 0.9166667f);
        }
        if (vars->f688 != 0) {
            vu0_q m[4];
            vu0_q place;

            moby_joint_world_matrix(moby, 6, m);
            place = vu0_scale_xyz(m[0], vu0_const_x(0x3F666666));
            place = vu0_add_xyz(place, m[3]);
            func_L01_004B4290(&place, (vu0_q *)D_00222B50, 1.5f);
        }
        route_trooper_turn_toward_target(moby, 1, 0);
        break;
    case 24:
        if (enterState(moby)) {
            Hook *hook = class_vtable_get(0x20ED, 0x12, 8);

            if (hook != 0) {
                hook->f4();
            }
        }
        route_trooper_die(moby, 0);
        break;
    case 25:
        if (moby_get_jump_state(moby) == 0) {
            route_trooper_choose_next_state(moby);
        }
        break;
    case 1:
    case 2:
    case 22:
    case 23:
    case 26:
        break;
    }
    route_trooper_reset_if_destroyed(moby, 1);
    route_trooper_post_update(moby);
}
