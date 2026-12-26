/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    s32 count;
    u8 pad4[0xC];
    vu0_q points[1];
} Path;

typedef struct {
    u8 pad000[0x33];
    u8 node;
    u8 pad034[0x10A - 0x34];
    u8 point;
    u8 last;
    Path *path;
} Follow;

typedef struct {
    u8 pad000[0x50];
    Follow follow;
    u8 pad160[0x310 - 0x50 - sizeof(Follow)];
    vu0_q target;
    Moby *enemy;
    u8 pad324[0x10];
    s32 f334;
    u8 pad338[0x3A0 - 0x338];
    u8 course[0x3C];
    u16 route;
    u8 pad3DE[6];
    f32 step;
    u8 pad3E8[0x45C - 0x3E8];
    s32 intro_path;
    u8 pad460[8];
    s32 move_path;
    s32 f46C;
    u8 pad470[0x15];
    u8 f485;
    u8 pad486[0x610 - 0x486];
    vu0_q home;
    vu0_q goal;
    vu0_q aim;
    u8 pad640[0x30];
    Path *path;
    u8 pad674[4];
    s16 timer;
    s16 mode_timer;
    u8 pad67C[2];
    s16 attack_kind;
    s16 point;
    u8 f682;
    u8 pad683;
    u8 f684;
    u8 pad685[3];
    u8 f688;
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

typedef struct {
    u8 pad00[4];
    void (*run)(void);
} Hook;

extern s32 D_00222C50[2];
extern s32 D_00223220;
extern Path *level_splines[];

extern s32 timer_tick_short(s16 *);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 moby_compute_anim_time(void *);
extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern Hook *class_vtable_get_pal(s32, s32, s32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void func_00474368(void *, s32, s32);
extern Anim *moby_get_motion_vars_pal(void *);
extern void moby_walk_to_pal(Moby *, vu0_q, f32);
extern s32 moby_start_action_pal(Moby *, s32, void *, s32, s32, s32, f32);
extern u8 moby_get_action_pal(void *);
extern u8 moby_get_jump_state_pal(void *);
extern vu0_q vector_level_from_angle(void *, f32, f32);
extern void func_L00_00621580__pal(Moby *, vu0_q, f32, f32);
extern void route_trooper_init(Moby *);
extern void route_trooper_update_damage(Moby *);
extern void route_trooper_reset_if_destroyed(Moby *, s32);
extern void route_trooper_post_update(Moby *);
extern void route_trooper_die(Moby *, s32);
extern void route_trooper_turn_toward_target(Moby *, s32, s32);
extern void route_trooper_run_to(Moby *, vu0_q, s32);
extern void route_trooper_choose_next_state(Moby *);
extern void route_trooper_start_attack(Moby *, s32);
extern vu0_q func_L01_004B53C8(Moby *);
extern void route_trooper_blade_attack(Moby *);
extern void route_trooper_start_fidget(Moby *);
extern s32 route_trooper_launch_callback(void *, s32);
extern s32 route_trooper_attack_action_callback(void *, s32);
extern s32 route_trooper_lob_anim_callback(void *, s32);
extern s32 route_trooper_shot_anim_callback(void *, s32);
extern void func_L01_004B5DC0(vu0_q *, void *, f32);
extern s32 func_L01_005A72B8(void *, void *);
extern vu0_q moby_group_find_second_best_spot(Moby *, s32);
extern vu0_q vector_random_offset_near_target(Moby *, vu0_q, f32);
extern s32 moby_follow_spline_by_index(Moby *, s32, f32);
extern void moby_motion_launch(Moby *, vu0_q);
extern u8 func_L01_005B9478(Moby *, s32);
extern s32 func_L01_005C1050(u16);
extern f32 path_find_best_segment(vu0_q *, vu0_q *, void *, void *, f32, s32 *);
extern u8 path_find_nearest_point(vu0_q, void *, s32);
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

static inline f32 lengthSquaredXY(vu0_q v) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(v));
    return vu0_read_x(sum[0]);
}

/* The heading from one point to another. */
static inline f32 heading(vu0_q from, vu0_q to) {
    return math_atan2_pal(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

static inline f32 distanceSquaredTo(Moby *moby, vu0_q spot) {
    return lengthSquaredXY(vu0_sub_xyz(moby->position, spot));
}

/* The upward axis. */
static inline vu0_q upward(void) {
    vu0_q axis[1];

    axis[0] = vu0_rotated_axis();
    return axis[0];
}

static inline f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* Runs the creature: its mode, then its state, then the shared bookkeeping. */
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
            func_L01_005B9478(moby, 0);
            if (vars->intro_path != -1 && vars->f485 == 0) {
                func_00474368(moby, 7, -1);
            }
        }
        if (func_L01_005A72B8(moby, &vars->target) != 0) {
            if (vars->move_path != -1 && vars->f485 == 0) {
                func_00474368(moby, 10, 5);
            } else {
                route_trooper_choose_next_state(moby);
            }
        } else if (vars->f334 >= 0) {
            func_00474368(moby, 9, 4);
        }
        break;
    case 4:
        if (enterMode(moby)) {
            func_L01_005B9478(moby, 1);
            vars->mode_timer = rand_int_pal(0x64, 0xC8);
        }
        if (func_L01_005A72B8(moby, &vars->target) != 0) {
            route_trooper_choose_next_state(moby);
        } else if (timer_tick_short(&vars->mode_timer) != 0) {
            func_00474368(moby, 3, 3);
        }
        break;
    case 5:
        if (func_L01_005A72B8(moby, &vars->target) == 0 || vars->enemy == 0) {
            func_00474368(moby, 3, 4);
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    }
    switch (moby->state) {
    case 1:
    case 2:
        break;
    case 3:
        if (enterState(moby)) {
            vars->timer = rand_int_pal(0x64, 0xFA);
        }
        route_trooper_turn_toward_target(moby, 0, 0);
        if (timer_tick_short(&vars->timer) != 0) {
            if (vars->f682 != 0 && rand_below_pal(0xA) != 0) {
                func_00474368(moby, 4, -1);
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
        func_L00_00621580__pal(moby, goal, 0.060000002f,
                          math_atan2_pal(vec_x(goal) - vec_x(position), vec_y(goal) - vec_y(position)));
        if ((moby_get_motion_vars_pal(moby)->flags & 4) || (moby_get_motion_vars_pal(moby)->flags & 0x200)
            || (moby_get_motion_vars_pal(moby)->flags & 0x400)) {
            if (rand_below_pal(4) != 0) {
                func_00474368(moby, 3, -1);
            } else {
                route_trooper_start_fidget(moby);
            }
        }
        break;
    }
    case 5:
        if (enterState(moby)) {
            moby_start_action_pal(moby, 1, 0, 0, 0, 0, 0.0f);
        }
        route_trooper_turn_toward_target(moby, 0, 0);
        if (moby_get_action_pal(moby) != 1) {
            func_00474368(moby, 3, 3);
        }
        break;
    case 6:
        if (enterState(moby)) {
            moby_start_action_pal(moby, 2, 0, 0, 0, 0, 0.0f);
        }
        route_trooper_turn_toward_target(moby, 0, 0);
        if (moby_get_action_pal(moby) != 2) {
            func_00474368(moby, 3, 3);
        }
        break;
    case 7:
        if (enterState(moby)) {
            Follow *follow = &vars->follow;
            s32 *path = (s32 *)level_splines[vars->intro_path];

            follow->path = (Path *)path;
            follow->point = path_find_nearest_point(moby->position, path, 1);
            if (follow->point >= (path[0] >> 1)) {
                follow->last = 0;
            } else {
                follow->last = path[0] - 1;
            }
        }
        if (moby_follow_spline_by_index(moby, vars->intro_path, 0.060000002f) != 0) {
            if (rand_below_pal(4) == 0) {
                route_trooper_start_fidget(moby);
            } else {
                func_00474368(moby, 7, -1);
            }
        }
        break;
    case 8:
        route_trooper_turn_toward_target(moby, 0, 0);
        break;
    case 9:
        route_trooper_run_to(moby, func_L01_004B53C8(moby), 1);
        break;
    case 10:
        if (enterState(moby)) {
            if (vars->move_path >= 0) {
                Follow *follow = &vars->follow;
                s32 *path = (s32 *)level_splines[vars->move_path];

                follow->path = (Path *)path;
                follow->point = path_find_nearest_point(moby->position, path, 1);
                follow->last = path[0] - 1;
            }
        }
        if (moby_follow_spline_by_index(moby, vars->move_path, 0.120000005f) != 0) {
            vars->f485 = 1;
            route_trooper_choose_next_state(moby);
        }
        break;
    case 11:
        moby_walk_to_pal(moby, vars->goal, 0.120000005f);
        if (lengthSquaredXY(vu0_sub_xyz(moby->position, vars->goal)) < 4.0f) {
            vars->f485 = 1;
            route_trooper_choose_next_state(moby);
        }
        break;
    case 12:
        if (enterState(moby)) {
            vars->path = level_splines[func_L01_005C1050(vars->route)];
            path_find_best_segment(&vars->goal, &moby->position, vars->course, vars->path, (f32)vars->point, 0);
        }
        route_trooper_run_to(moby, vars->goal, 0);
        if ((moby_get_motion_vars_pal(moby)->flags & 4)
            || lengthSquaredXY(vu0_sub_xyz(moby->position, vars->goal)) < 0.040000003f) {
            func_00474368(moby, 0xD, -1);
        } else if (moby_get_motion_vars_pal(moby)->flags & 0x200) {
            func_00474368(moby, 3, 3);
        }
        break;
    case 13:
        if (enterState(moby)) {
            vu0_q *row;
            vu0_q up = upward();
            vu0_q along, side;

            row = (vu0_q *)(vars->point * sizeof(vu0_q) + (s32)vars->path);
            along = vu0_sub_xyz(row[2], row[1]);
            side = vu0_cross_xyz(along, up, along);
            if (dot(side, vu0_sub_xyz(func_L01_004B53C8(moby), moby->position)) < 0.0f) {
                side = vu0_scale_xyz(side, vu0_const_x(0xBF800000));
            }
            side = vu0_resize_xy(&side, 0.10000001f);
            side = vu0_set_z(side, vu0_const_x(0x3E23D70B));
            moby_motion_launch(moby, side);
            moby_start_action_pal(moby, 3, route_trooper_launch_callback, 0, 0, 0, 0.0f);
        }
        break;
    case 14:
        if (enterState(moby)) {
            vu0_q spot;
            vu0_q away;

            vars->path = level_splines[func_L01_005C1050(vars->route)];
            path_find_best_segment(&spot, &moby->position, vars->course, vars->path, 0.0f, 0);
            {
                vu0_q from = spot;

                away = vu0_resize_copy_xy(vu0_sub_xyz(moby->position, from), vars->step);
            }
            vars->goal = vu0_add_xyz(spot, away);
        }
        route_trooper_run_to(moby, vars->goal, 0);
        if (moby_get_motion_vars_pal(moby)->flags & 4) {
            func_00474368(moby, 0xF, -1);
        }
        break;
    case 15:
        if (enterState(moby)) {
            vu0_q leap;

            path_find_best_segment(&leap, &moby->position, vars->course, vars->path, 0.0f, 0);
            leap = vu0_sub_xyz(leap, moby->position);
            leap = vu0_resize_copy(leap, 0.20000002f);
            leap = vu0_set_z(leap, vu0_const_x(0x3E99999A));
            moby_motion_launch(moby, leap);
            moby_start_action_pal(moby, 3, route_trooper_launch_callback, 0, 0, 0, 0.0f);
        }
        break;
    case 16:
        if (enterState(moby)) {
            vu0_q spot = func_L01_004B53C8(moby);
            f32 distance = rand_range_pal(8.0f, 30.0f);
            f32 angle = heading(spot, moby->position);

            vars->goal = vu0_add_xyz(spot, vector_level_from_angle(&D_00223220, distance,
                                                         angle_add_pal(angle, rand_range_pal(-0.2617994f, 0.2617994f))));
        }
        route_trooper_run_to(moby, vars->goal, 1);
        if (distanceSquaredTo(moby, func_L01_004B53C8(moby)) < 36.0f) {
            vars->attack_kind = 0;
            func_00474368(moby, 0x12, -1);
        } else if ((moby_get_motion_vars_pal(moby)->flags & 4) || (moby_get_motion_vars_pal(moby)->flags & 0x200)) {
            func_00474368(moby, 0x12, -1);
        }
        break;
    case 17:
        if (enterState(moby)) {
            vars->goal = moby_group_find_second_best_spot(moby, vars->f46C);
        }
        route_trooper_run_to(moby, vars->goal, 0);
        if (distanceSquaredTo(moby, func_L01_004B53C8(moby)) < 36.0f) {
            vars->attack_kind = 0;
            func_00474368(moby, 0x12, -1);
        } else if ((moby_get_motion_vars_pal(moby)->flags & 4) || (moby_get_motion_vars_pal(moby)->flags & 0x200)) {
            func_00474368(moby, 0x12, -1);
        }
        break;
    case 18:
        route_trooper_turn_toward_target(moby, 1, 1);
        if (angle_distance(moby->yaw, heading(moby->position, func_L01_004B53C8(moby))) < 0.2617994f) {
            route_trooper_start_attack(moby, vars->attack_kind);
        }
        break;
    case 19: {
        f32 time;

        if (enterState(moby)) {
            vars->f684 = 0;
            moby_start_action_pal(moby, 4, route_trooper_attack_action_callback, 0, 0, 0, 0.0f);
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
            f32 speed = difficulty_scale_value(0.40000004f);

            vars->aim = vars->target = projectile_lead_target(moby, vars->enemy, vu0_pack(vu0_xy_zero(), vu0_zw_const(0)),
                                                         speed, 0.0f);
        }
        if (enterState(moby)) {
            moby_start_action_pal(moby, 5, route_trooper_lob_anim_callback, 0, 0, 0, 0.0f);
        }
        route_trooper_turn_toward_target(moby, 1, 0);
        break;
    case 21:
        if (enterState(moby)) {
            moby_start_action_pal(moby, 6, route_trooper_shot_anim_callback, 0, 0, 0, 0.0f);
            vars->f688 = 1;
        }
        if (vars->enemy != 0) {
            f32 speed = difficulty_scale_value(1.1f);

            vars->aim = vars->target = projectile_lead_target(moby, vars->enemy, vu0_pack(vu0_xy_zero(), vu0_zw_const(0)),
                                                         speed, 0.0f);
        }
        if (vars->f688 != 0) {
            vu0_q m[4];
            vu0_q muzzle;

            moby_joint_world_matrix_pal(moby, 6, m);
            muzzle = vu0_scale_xyz(m[0], vu0_const_x(0x3F666666));
            muzzle = vu0_add_xyz(muzzle, m[3]);
            func_L01_004B5DC0(&muzzle, D_00222C50, 1.5f);
        }
        route_trooper_turn_toward_target(moby, 1, 0);
        break;
    case 24:
        if (enterState(moby)) {
            Hook *hook = class_vtable_get_pal(0x20ED, 0x12, 8);

            if (hook != 0) {
                hook->run();
            }
        }
        route_trooper_die(moby, 0);
        break;
    case 25:
        if (moby_get_jump_state_pal(moby) == 0) {
            route_trooper_choose_next_state(moby);
        }
        break;
    case 22:
    case 23:
    case 26:
        break;
    }
    route_trooper_reset_if_destroyed(moby, 1);
    route_trooper_post_update(moby);
}
