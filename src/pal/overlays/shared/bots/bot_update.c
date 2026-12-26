/* cflags: @divpad -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x10A];
    u8 point;
    u8 last;
    s32 *path;
} Follow;

typedef struct {
    u8 pad000[0x50];
    s32 f50;
} Body;

typedef struct {
    s32 (*f0)(Moby *, Moby *);
    void (*f4)(void);
    void (*f8)(Moby *, Moby *);
    void (*fC)(Moby *, Moby *);
    void (*f10)(Moby *, Moby *);
} Hook;

typedef struct {
    u8 pad000[0x50];
    Follow follow;
    u8 pad160[0x280 - 0x50 - sizeof(Follow)];
    u8 sub280[0x90];
    vu0_q target;
    Moby *enemy;
    u8 pad324[8];
    u16 flags32C;
    u8 pad32E[6];
    s32 f334;
    u8 pad338[0x3A0 - 0x338];
    u8 sub3A0[0x3C];
    u16 f3DC;
    u8 pad3DE[0x410 - 0x3DE];
    s32 f410;
    u8 pad414[0x45C - 0x414];
    s32 patrol_path;
    u8 pad460[8];
    s32 f468;
    u8 pad46C[0x485 - 0x46C];
    u8 f485;
    u8 pad486[0x590 - 0x486];
    vu0_q home;
    vu0_q goal;
    vu0_q aim;
    vu0_q aimGoal;
    vu0_q lastTarget;
    u8 pad5E0[0x10];
    Body *body;
    u8 pad5F4[4];
    s32 *route;
    Moby *carried;
    s32 target_cuboid;
    u8 pad604[4];
    s16 timer;
    s16 timer60A;
    s16 f60C;
    s16 f60E;
    s16 attack_type;
    s16 route_point;
    u8 f614;
    u8 pad615[3];
    u8 f618;
    u8 pad619;
    u8 f61A;
    u8 pad61B;
    u8 f61C;
    u8 f61D;
    u8 f61E;
    u8 f61F;
    s32 f620;
    u8 pad624;
    u8 lead_percent;
} Vars;

/* 0x83 of the variables is inside the follow data. */
struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x10];
    u8 f31;
    u8 pad32[0x35];
    u8 f67;
    u8 previous_state;
    u8 mode;
    u8 pad6A[0x42];
    Vars *vars;
    u8 padB0[0xE];
    u8 entered;
    u8 padBF;
    vu0_q fC0;
    vu0_q fD0;
    vu0_q up_direction;
    u8 padF0[8];
    f32 yaw;
};

typedef struct {
    u8 pad00[4];
    s32 flags;
} Anim;

extern s32 *D_00297780__pal[];
extern u8 *D_00222EA0__pal;
extern f32 D_003A6BEC[];
extern f32 D_003A6C0C[];
extern f32 D_003A6C1C[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 timer_tick_short(s16 *);
extern f32 math_atan2_pal(f32, f32);
extern void moby_delete_pal(void *);
extern f32 moby_compute_anim_time(void *);
extern Hook *class_vtable_get_pal(s32, s32, s32);
extern s32 cuboid_contains_point(void *, s32, s32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void func_00474368(void *, s32, s32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern Anim *moby_get_motion_vars_pal(void *);
extern void moby_walk_to_pal(Moby *, vu0_q, f32);
extern s32 moby_start_action_pal(Moby *, s32, s32 (*)(s32, s32), s32, s32, s32, f32);
extern void moby_stop_action(void *, s32, s32);
extern u8 moby_get_action_pal(void *);
extern u8 moby_get_jump_state_pal(void *);
extern f32 moby_get_time_scale(void *);
extern s32 nav_link_get_spline_index(u16);
extern void sound_stop_by_index(s32, void *);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern void moby_get_aim_point(void *, void *, void *);
extern void ui_player_set_lock_owner_default_mp_menu(Moby *, vu0_q, f32, f32);
extern void bot_init(Moby *);
extern void bot_update_common(Moby *);
extern void bot_respawn_if_dead(Moby *, s32);
extern void bot_update_visuals(Moby *);
extern void bot_die_pal(Moby *, s32);
extern void bot_update_attack_position(Moby *);
extern void bot_start_idle_action(Moby *);
extern void bot_choose_next_state(void *);
extern void bot_start_attack(Moby *, u32);
extern void turret_fire_spread_shot(Moby *);
extern void turret_fire_triple_shot(Moby *);
extern void bot_turn_to_yaw(Moby *, f32);
extern void bot_move_to_point(Moby *, vu0_q, f32);
extern vu0_q turret_get_aim_position(Moby *);
extern s32 turret_choose_attack(void *);
extern void turret_update_joint_aim(void *);
extern void turret_update_joint_aim_offset(Moby *);
extern void turret_queue_aim_line(Moby *);
extern void bot_apply_weapon_joint_damage(Moby *);
extern s32 bot_keep_or_claim_nearby_object(Moby *);
extern void bot_begin_next_state(Moby *);
extern s32 func_L01_0045D318(Moby *);
extern s32 bot_lead_shot_action(s32, s32);
extern s32 bot_throw_projectile_action(s32, s32);
extern s32 func_L01_0045D348(Moby *);
extern s32 bot_jump_action(s32, s32);
extern s32 turret_burst_fire_action(s32, s32);
extern void func_L01_0045D738(Moby *);
extern s32 encounter_request_reinforcement(s32, void *, s32);
extern s32 encounter_refund_reinforcement(Moby *);
extern void moby_set_far_drawing(Moby *, f32, f32, f32);
extern s32 func_L01_005A72B8(void *, void *);
extern vu0_q vector_random_offset_near_target(Moby *, vu0_q, f32);
extern void moby_mover_turn_to_yaw(Moby *, f32);
extern s32 moby_follow_spline_by_index(Moby *, s32, f32);
extern void moby_motion_launch(Moby *, vu0_q);
extern u8 func_L01_005B3880(void *);
extern s32 func_L01_005B93B8(void *, s32);
extern u8 func_L01_005B9478(Moby *, s32);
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

static inline void setVector(vu0_q *v, vu0_q value) {
    *v = value;
}

static inline vu0_q clearZW(vu0_q v) {
    return vu0_set_zw(v, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0, 0)));
}

/* The cross product a x b in xyz, written over old. */
static __inline__ vu0_q cross_over(vu0_q old, vu0_q a, vu0_q b) {
    s32 acc;

    return vu0_cross_acc(old, a, b, acc);
}

/* The cross product of two vectors in memory. */
static inline void crossAt(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q x = *a;
    vu0_q y = *b;

    *out = cross_over(y, x, y);
}

/* The horizontal direction at a right angle to the vector. */
static inline vu0_q sideways(Vars *vars) {
    vu0_q up[1];
    vu0_q along;
    vu0_q *node;

    up[0] = vu0_rotated_axis();
    node = (vu0_q *)(vars->route_point * 16 + (s32)vars->route);
    along = vu0_sub_xyz(node[2], node[1]);
    return cross_over(along, up[0], along);
}

static inline f32 lengthSquaredXY(vu0_q v) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(v));
    return vu0_read_x(sum[0]);
}

static inline f32 dotXY(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_mul(a, b));
    return vu0_read_x(sum[0]);
}

static inline f32 dotXYZ(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_dot_xyz(a, b);
    return vu0_read_x(sum[0]);
}

/* Whether the object is within the range of the point on the ground, and free to act. */
static inline s32 isFree(Moby *moby) {
    return moby_get_jump_state_pal(moby) == 0;
}

typedef struct { u8 f; } Flag;

static inline s64 isAt(Moby *moby, vu0_q point, f32 squaredRange) {
    Flag there;

    there.f = 0;
    if (lengthSquaredXY(vu0_sub_xyz(moby->position, point)) < squaredRange) {
        there.f = isFree(moby);
    }
    return there.f;
}

/* Steers the aim at the enemy, at its position or leading it by an offset. */
static inline void track(Moby *moby, Vars *vars, f32 speed) {
    f32 rate = (f32)vars->lead_percent / 100.0f;
    f32 step = difficulty_scale_value(speed);
    vu0_q aim = projectile_lead_target(moby, vars->enemy, vu0_pack(vu0_xy_zero(), vu0_zw_const(0)), step, rate);

    vars->target = aim;
    vars->lastTarget = aim;
}

static inline void trackAhead(Moby *moby, Vars *vars, vu0_q *offset, f32 speed) {
    f32 rate = (f32)vars->lead_percent / 100.0f;
    f32 step = difficulty_scale_value(speed);
    vu0_q aim = projectile_lead_target(moby, vars->enemy, *offset, step, rate);

    vars->target = aim;
    vars->lastTarget = aim;
}

/* Runs the player-like bot: its mode, then its state, then the shared bookkeeping. */
void bot_update(Moby *moby) {
    Vars *vars;

    if (moby->mode == 0 && moby->state == 0) {
        bot_init(moby);
    }
    vars = moby->vars;
    if (vars->body == 0) {
        moby_delete_pal(moby);
        return;
    }
    if (moby->mode == 2 && moby->f31 == 0) {
        if (vars->f614 != 0) {
            return;
        }
        if (*(s32 *)((u8 *)vars + 0x140) != 0) {
            return;
        }
    }
    if ((u32)(moby->state - 0x15) >= 2 && vars->f620 != -1) {
        sound_stop_by_index(0xB, moby);
        vars->f620 = -1;
    }
    bot_update_common(moby);
    switch (moby->mode) {
    case 1:
        break;
    case 2:
        if (enterMode(moby)) {
            func_L01_005B9478(moby, 0);
            if (vars->patrol_path != -1 && vars->f485 == 0) {
                func_00474368(moby, 6, -1);
            }
        }
        if ((u8)(vars->f61F - 1) >= 0xFE && !(moby_get_time_scale(moby) <= 0.0f)) {
            if (func_L01_005A72B8(moby, &vars->target) != 0) {
                if (vars->f468 != -1 && vars->f485 == 0) {
                    func_00474368(moby, 9, 4);
                } else {
                    bot_choose_next_state(moby);
                }
            } else if (vars->f334 >= 0) {
                if (vars->f468 != -1 && vars->f485 == 0) {
                    func_00474368(moby, 9, 3);
                } else if (func_L01_0045D318(moby) != 0) {
                    s32 cuboid = vars->target_cuboid;

                    if (vars->enemy != 0 && cuboid_contains_point(&vars->target, cuboid, 0) != 0
                        && encounter_request_reinforcement(vars->f410, moby, 0) != 0) {
                        func_00474368(moby, 0x16, 4);
                    } else {
                        func_00474368(moby, 0x15, 4);
                    }
                } else {
                    func_00474368(moby, 8, 3);
                }
            }
        }
        break;
    case 3:
        if (enterMode(moby)) {
            func_L01_005B9478(moby, 1);
            vars->timer60A = rand_int_pal(0x64, 0xC8);
        }
        if (moby->state != 9) {
            if (func_L01_005A72B8(moby, &vars->target) != 0) {
                bot_choose_next_state(moby);
            } else if (timer_tick_short(&vars->timer60A) != 0) {
                func_00474368(moby, 2, 2);
            }
        }
        break;
    case 4:
        if (enterMode(moby)) {
            if (vars->attack_type == -1) {
                vars->attack_type = turret_choose_attack(moby);
            }
        }
        if (func_L01_005A72B8(moby, &vars->target) == 0 || vars->enemy == 0) {
            moby_stop_action(moby, *(u8 *)((u8 *)vars + 0x83), 1);
            func_00474368(moby, 2, 3);
        }
        break;
    case 8:
        break;
    }
    switch (moby->state) {
    case 2:
        if (enterState(moby)) {
            vars->timer = rand_int_pal(0x64, 0xFA);
        }
        bot_turn_to_yaw(moby, moby->yaw);
        if (timer_tick_short(&vars->timer) != 0) {
            if (vars->f614 == 0 && vars->f61A != 0 && rand_below_pal(0xA) != 0) {
                func_00474368(moby, 3, -1);
            } else {
                bot_start_idle_action(moby);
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
        ui_player_set_lock_owner_default_mp_menu(moby, goal, 0.060000002f,
                          math_atan2_pal(vec_x(goal) - vec_x(position), vec_y(goal) - vec_y(position)));
        if ((moby_get_motion_vars_pal(moby)->flags & 4) || (moby_get_motion_vars_pal(moby)->flags & 0x200)
            || (moby_get_motion_vars_pal(moby)->flags & 0x400)) {
            if (rand_below_pal(4) != 0) {
                func_00474368(moby, 2, -1);
            } else {
                bot_start_idle_action(moby);
            }
        }
        break;
    }
    case 4:
        if (enterState(moby)) {
            moby_start_action_pal(moby, 1, 0, 0, 0, 0, 0.0f);
        }
        bot_turn_to_yaw(moby, moby->yaw);
        if (moby_get_action_pal(moby) != 1) {
            func_00474368(moby, 2, 2);
        }
        break;
    case 5:
        if (enterState(moby)) {
            moby_start_action_pal(moby, 2, 0, 0, 0, 0, 0.0f);
        }
        bot_turn_to_yaw(moby, moby->yaw);
        if (moby_get_action_pal(moby) != 2) {
            func_00474368(moby, 2, 2);
        }
        break;
    case 6:
        if (enterState(moby)) {
            Follow *follow = &vars->follow;
            s32 *path = D_00297780__pal[vars->patrol_path];

            follow->path = path;
            follow->point = path_find_nearest_point(moby->position, path, 1);
            if (follow->point >= (path[0] >> 1)) {
                follow->last = 0;
            } else {
                follow->last = path[0] - 1;
            }
        }
        if (moby_follow_spline_by_index(moby, vars->patrol_path, 0.060000002f) != 0) {
            if (rand_below_pal(4) == 0) {
                bot_start_idle_action(moby);
            } else {
                func_00474368(moby, 6, -1);
            }
        }
        break;
    case 7:
        bot_update_attack_position(moby);
        if (moby->f67 == 5) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 8: {
        vu0_q spot = turret_get_aim_position(moby);
        f32 dx = vec_x(turret_get_aim_position(moby)) - vu0_lane_x(moby->position);
        f32 dy = vec_y(turret_get_aim_position(moby)) - vu0_lane_y(moby->position);

        bot_move_to_point(moby, spot, math_atan2_pal(dx, dy));
        break;
    }
    case 9:
        if (enterState(moby)) {
            if (vars->f468 >= 0) {
                Follow *follow = &vars->follow;
                s32 *path = D_00297780__pal[vars->f468];

                follow->path = path;
                follow->point = path_find_nearest_point(moby->position, path, 1);
                follow->last = path[0] - 1;
            }
        }
        if (moby_follow_spline_by_index(moby, vars->f468, 0.14000002f) != 0) {
            vars->f485 = 1;
            bot_choose_next_state(moby);
        }
        break;
    case 10: {
        Flag near;

        if (moby->mode == 5) {
            vu0_q facing;
            vu0_q offset;
            f32 dot;

            setVector(&facing, vars->carried->fC0);
            setVector(&offset, vu0_sub_xyz(moby->position, vars->carried->position));
            vu0_unit_xy(&facing);
            facing = clearZW(facing);
            vu0_unit_xy(&offset);
            offset = clearZW(offset);
            dot = dotXY(facing, offset);
            vars->goal = vars->carried->position;
            if (dot > 0.342f) {
                vu0_q side;
                vu0_q cross;

                setVector(&side, vars->carried->fD0);
                crossAt(&cross, &facing, &offset);
                vu0_unit_xy(&side);
                side = clearZW(side);
                if (vec_z(cross) < 0.0f) {
                    side = vu0_neg_xyz(side);
                }
                vars->goal = vu0_add_xyz(vars->carried->position, vu0_scale_xyz(side, vu0_const_x(0x40400000)));
            } else if (dot > -0.9f) {
                vars->goal = vu0_sub_xyz(vars->carried->position, vu0_scale_xyz(facing, vu0_const_x(0x3F800000)));
            } else {
                vu0_q behind = vu0_pack(vu0_pair_const(0xBE800000, 0), vu0_pair_const(0x3FACCCCD, 0));

                behind = vu0_turn_xyz(behind, &vars->carried->fC0);
                vars->goal = vu0_add_xyz(vars->carried->position, behind);
            }
        }
        moby_walk_to_pal(moby, vars->goal, 0.14000002f);
        if (moby->mode == 5) {
            Hook *hook = class_vtable_get_pal(0x263E, 0, 0x18);

            if (hook != 0) {
                if (hook->f0(vars->carried, moby) == 0) {
                    vars->carried = 0;
                    func_L01_005B93B8(moby, 0);
                    func_00474368(moby, 0xF, 4);
                } else {
                    hook->f8(vars->carried, moby);
                }
            }
            near.f = isAt(moby, vars->goal, 0.25f);
        } else {
            near.f = isAt(moby, vars->goal, 4.0f);
        }
        if (near.f) {
            vars->f485 = 1;
            bot_choose_next_state(moby);
        }
        break;
    }
    case 11: {
        vu0_q position;
        vu0_q goal;

        if (enterState(moby)) {
            s32 index = nav_link_get_spline_index(vars->f3DC);
            s32 *route = D_00297780__pal[index];

            vars->route = route;
            path_find_best_segment(&vars->goal, &moby->position, vars->sub3A0, route, (f32)vars->route_point, 0);
        }
        position = moby->position;
        goal = vars->goal;
        bot_move_to_point(moby, goal,
                          math_atan2_pal(vec_x(goal) - vec_x(position), vec_y(goal) - vec_y(position)));
        if ((moby_get_motion_vars_pal(moby)->flags & 4)
            || lengthSquaredXY(vu0_sub_xyz(moby->position, vars->goal)) < 0.040000003f) {
            func_00474368(moby, 0xC, -1);
        } else if (moby_get_motion_vars_pal(moby)->flags & 0x200) {
            func_00474368(moby, 2, 2);
        }
        break;
    }
    case 12:
        if (enterState(moby)) {
            vu0_q side = sideways(vars);
            vu0_q to = vu0_sub_xyz(turret_get_aim_position(moby), moby->position);

            if (dotXYZ(side, to) < 0.0f) {
                side = vu0_scale_xyz(side, vu0_const_x(0xBF800000));
            }
            side = vu0_resize_xy(&side, 0.10000001f);
            moby_motion_launch(moby, vu0_set_z(side, vu0_const_x(0x3E23D70B)));
            moby_start_action_pal(moby, 9, bot_jump_action, 1, 0, 0, 0.0f);
        }
        break;
    case 13: {
        vu0_q position = moby->position;
        vu0_q goal = vars->goal;

        bot_move_to_point(moby, goal,
                          math_atan2_pal(vec_x(goal) - vec_x(position), vec_y(goal) - vec_y(position)));
        if (moby_get_motion_vars_pal(moby)->flags & 4) {
            func_00474368(moby, 0xE, -1);
        }
        break;
    }
    case 14:
        if (enterState(moby)) {
            vu0_q point;

            path_find_best_segment(&point, &moby->position, vars->sub3A0, vars->route, 0.0f, 0);
            point = vu0_sub_xyz(point, moby->position);
            point = vu0_resize_copy(point, 0.20000002f);
            point = vu0_set_z(point, vu0_const_x(0x3E99999A));
            moby_motion_launch(moby, point);
            moby_start_action_pal(moby, 9, bot_jump_action, 1, 0, 0, 0.0f);
        }
        break;
    case 15:
        if (enterState(moby)) {
            vars->f61D = 0;
        }
        if (vars->f618 == 1 && vars->target_cuboid != -1) {
            bot_turn_to_yaw(moby, moby->yaw);
        } else if (func_L01_0045D348(moby) != 0 && bot_keep_or_claim_nearby_object(moby) != 0) {
            func_00474368(moby, 0xA, 5);
        } else {
            bot_update_attack_position(moby);
            if (vars->f60E == 0) {
                if (vars->f614 == 0
                    && lengthSquaredXY(vu0_sub_xyz(turret_get_aim_position(moby), moby->position)) < 9.0f) {
                    bot_start_attack(moby, 4);
                    vars->f61E = 1;
                } else if (moby->f67 == 5 || moby->f67 == 2 || vars->f61D != 0) {
                    vu0_q from;
                    vu0_q to;

                    moby_get_aim_point(moby, &from, vars->sub280);
                    moby_get_aim_point(vars->enemy, &to, 0);
                    if (coll_test_line(&from, &to, 0, moby, 0) != 0
                        && encounter_request_reinforcement(vars->f410, moby, 0) != 0) {
                        vars->f61E = 1;
                        bot_start_attack(moby, vars->attack_type);
                    }
                }
            }
        }
        break;
    case 16:
        if (enterState(moby)) {
            func_L01_005B9478(moby, 2);
            vars->f60C = 0;
            vars->timer = 0x19;
        }
        if (vars->enemy != 0) {
            track(moby, vars, D_003A6BEC[0] * 0.020000001f);
        }
        if (vars->body->f50 == 0 && moby_get_jump_state_pal(moby) == 0) {
            turret_update_joint_aim_offset(moby);
        }
        bot_update_attack_position(moby);
        if (timer_tick_short(&vars->timer) != 0) {
            func_00474368(moby, 0x11, -1);
            moby_start_action_pal(moby, 0xC, turret_burst_fire_action, 0, 0, 0, 0.0f);
        }
        break;
    case 17:
        enterState(moby);
        if (vars->enemy != 0) {
            track(moby, vars, D_003A6BEC[0] * 0.020000001f);
        }
        if (moby_get_jump_state_pal(moby) == 0) {
            turret_update_joint_aim_offset(moby);
        } else {
            func_00474368(moby, 0x10, -1);
        }
        bot_update_attack_position(moby);
        break;
    case 18:
        if (enterState(moby)) {
            func_L01_005B9478(moby, 0);
        }
        bot_update_attack_position(moby);
        if (moby_get_action_pal(moby) != 3) {
            bot_begin_next_state(moby);
        }
        break;
    case 19:
        if (vars->enemy != 0) {
            track(moby, vars, 0.40000004f);
        }
        if (enterState(moby)) {
            moby_start_action_pal(moby, 6, bot_lead_shot_action, 1, 0, 0, 0.0f);
        }
        bot_update_attack_position(moby);
        if (moby_get_action_pal(moby) != 6) {
            bot_begin_next_state(moby);
        }
        break;
    case 20:
        if (enterState(moby)) {
            moby_start_action_pal(moby, 6, bot_throw_projectile_action, 1, 0, 0, 0.0f);
        }
        bot_update_attack_position(moby);
        if (moby_get_action_pal(moby) != 6) {
            bot_begin_next_state(moby);
        }
        break;
    case 21: {
        vu0_q *matrix = (vu0_q *)(D_00222EA0__pal + (vars->target_cuboid << 7));

        if (enterState(moby)) {

            moby_start_action_pal(moby, 4, 0, 0, 0, 0, 0.0f);
            if (vars->f61C == 0) {
                f32 x = rand_range_pal(-1.0f, 1.0f);
                f32 y = rand_range_pal(-1.0f, 1.0f);

                vu0_q point = vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0x3F800000));

                point = vu0_turn_xyz(point, matrix);
                vars->aim = vu0_add_xyz(matrix[3], point);
                vars->f61C = 1;
            }
            {
                f32 x = rand_range_pal(-1.0f, 1.0f);
                f32 y = rand_range_pal(-1.0f, 1.0f);

                vu0_q point = vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0x3F800000));

                point = vu0_turn_xyz(point, matrix);
                vars->aimGoal = vu0_add_xyz(matrix[3], point);
            }
            vars->timer = 0;
        }
        if (func_L01_005B3880(moby) == 4 && moby_get_jump_state_pal(moby) == 0) {
            turret_queue_aim_line(moby);
        }
        bot_update_attack_position(moby);
        if (vars->enemy != 0 && cuboid_contains_point(&vars->target, vars->target_cuboid, 0) != 0
            && encounter_request_reinforcement(vars->f410, moby, 0) != 0) {
            func_00474368(moby, 0x16, -1);
        } else if (vars->timer != 0) {
            if (++vars->timer > 0x32) {
                func_00474368(moby, 0x15, -1);
            }
        } else {
            vu0_q aim = vector_lerp(vars->aimGoal, vars->aim, 0.98800004f);
            vu0_q left;

            left = vu0_sub_xyz(vars->aimGoal, aim);
            vars->aim = aim;
            if (dotXYZ(left, left) < 0.010000001f) {
                vars->timer++;
            }
        }
        break;
    }
    case 22:
        if (vars->enemy != 0) {
            vu0_q ahead = moby->fC0;

            ahead = vu0_scale_xyz(ahead, vu0_const_x(0x40200000));
            trackAhead(moby, vars, &ahead, (D_003A6C0C[0] + 10.0f) * 0.020000001f);
        }
        if (enterState(moby)) {
            moby_start_action_pal(moby, 4, 0, 0, 0, 0, 0.0f);
            vars->timer = 0x32;
            sound_play_moby_pal(0xA, 0, moby);
        }
        if (func_L01_005B3880(vars->body) == 4 && moby_get_jump_state_pal(moby) == 0) {
            turret_queue_aim_line(moby);
        }
        bot_update_attack_position(moby);
        if (timer_tick_short(&vars->timer) != 0) {
            func_00474368(moby, 0x17, -1);
        }
        break;
    case 23:
        if (vars->enemy != 0) {
            vu0_q ahead = moby->fC0;

            ahead = vu0_scale_xyz(ahead, vu0_const_x(0x40200000));
            trackAhead(moby, vars, &ahead, (D_003A6C0C[0] + 10.0f) * 0.020000001f);
        }
        if (enterState(moby)) {
            turret_fire_spread_shot(moby);
            moby_start_action_pal(moby, 5, 0, 0, 0, 0, 0.0f);
        }
        bot_update_attack_position(moby);
        if (moby_get_action_pal(vars->body) != 5) {
            bot_begin_next_state(moby);
        }
        break;
    case 24:
        if (vars->enemy != 0) {
            track(moby, vars, D_003A6C1C[0] * 0.020000001f);
        }
        if (enterState(moby)) {
            func_L01_005B9478(moby, 2);
            vars->timer = 0x64;
        }
        turret_update_joint_aim(moby);
        func_L01_0045D738(moby);
        bot_update_attack_position(moby);
        if (timer_tick_short(&vars->timer) != 0) {
            turret_fire_triple_shot(moby);
            func_L01_005B9478(moby, 0);
            bot_begin_next_state(moby);
        }
        break;
    case 25: {
        f32 dx, dy;

        if (enterState(moby)) {
            moby_start_action_pal(moby, 0xA, 0, 0, 0, 0, 0.0f);
        }
        dx = vec_x(turret_get_aim_position(moby)) - vu0_lane_x(moby->position);
        dy = vec_y(turret_get_aim_position(moby)) - vu0_lane_y(moby->position);
        bot_turn_to_yaw(moby, math_atan2_pal(dx, dy));
        if (func_L01_005B3880(vars->body) == 0xA) {
            f32 time = moby_compute_anim_time(vars->body);

            if (time > 9.0f && time < 15.0f) {
                bot_apply_weapon_joint_damage(moby);
            }
        }
        if (moby_get_action_pal(moby) != 0xA) {
            bot_begin_next_state(moby);
        }
        break;
    }
    case 26: {
        Hook *hook = class_vtable_get_pal(0x263E, 0, 0x18);
        s32 state;

        if (enterState(moby)) {
            vars->flags32C |= 0x800;
            if (hook != 0) {
                hook->fC(vars->carried, moby);
            }
        }
        state = moby_get_jump_state_pal(moby);
        if (state != 0) {
            if (state >= 3) {
                if (hook != 0) {
                    hook->f10(vars->carried, moby);
                }
                vars->carried = 0;
                func_L01_005B93B8(moby, 0);
                encounter_refund_reinforcement(moby);
                vars->flags32C &= ~0x800;
                func_00474368(moby, 0xF, 4);
            }
        } else if (vars->carried->mode == 3) {
            if (moby_get_action_pal(moby) != 0xD) {
                moby_start_action_pal(moby, 0xD, 0, 0, 0, 0, 0.0f);
            }
        } else {
            if (moby_get_action_pal(moby) != 0xB) {
                moby_start_action_pal(moby, 0xB, 0, 0, 0, 0, 0.0f);
            }
        }
        moby_mover_turn_to_yaw(moby, moby->yaw);
        break;
    }
    case 28:
        if (enterState(moby)) {
            Hook *hook = class_vtable_get_pal(0x20ED, 0x12, 8);

            if (hook != 0) {
                hook->f4();
            }
            bot_die_pal(moby, 0);
            return;
        }
        break;
    case 1:
    case 27:
        break;
    }
    bot_respawn_if_dead(moby, 1);
    bot_update_visuals(moby);
    moby_set_far_drawing(moby, 32.0f, -1.0f, 0.0f);
}
