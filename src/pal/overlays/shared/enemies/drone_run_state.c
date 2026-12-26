/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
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
    Follow follow;
    u8 pad160[0x310 - 0x50 - sizeof(Follow)];
    vu0_q target;
    Moby *enemy;
    u8 pad324[4];
    s16 f328;
    u8 pad32A[0x334 - 0x32A];
    s32 f334;
    u8 pad338[0x3C0 - 0x338];
    void *f3C0;
    u8 pad3C4[0x40C - 0x3C4];
    s32 f40C;
    u8 pad410[0x418 - 0x410];
    s32 f418;
    s32 f41C;
    u8 pad420[0x540 - 0x420];
    vu0_q home;
    vu0_q goal;
    vu0_q aim;
    u8 pad570[4];
    Moby *aimed;
    u8 pad578[4];
    s16 timer;
    u8 pad57E[0x592 - 0x57E];
    u8 f592;
    u8 f593;
    u8 pad594[0x8AC - 0x594];
    s32 sound;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x49];
    u16 charge;
    u8 pad6C[0x40];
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
extern u8 D_L01_00223AD0;

extern s32 timer_tick_short(s16 *);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void func_00474368(void *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern Anim *moby_get_motion_vars_pal(void *);
extern s32 moby_start_action_pal(Moby *, s32, void *, s32, s32, s32, f32);
extern s32 moby_get_action_pal(void *);
extern s32 moby_get_jump_state_pal(void *);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern vu0_q vector_level_from_angle(u8 *, f32, f32);
extern void drone_fire_barrels(Moby *);
extern void drone_lead_target(Moby *);
extern void drone_draw_charge_glow(Moby *, f32);
extern s32 encounter_request_reinforcement(void *, Moby *, s32);
extern s32 encounter_refund_reinforcement(Moby *);
extern vu0_q moby_group_find_second_best_spot(Moby *, s32);
extern void moby_move_toward_point(Moby *, vu0_q, f32);
extern s32 moby_move_to_point_facing(Moby *, vu0_q, vu0_q, f32);
extern void moby_mover_hover_to_yaw(Moby *, f32);
extern s32 moby_turn_toward_point(Moby *, vu0_q);
extern s32 moby_follow_spline_by_index(Moby *, s32, f32);
extern void func_L01_005B9478(Moby *, s32);
extern u8 path_find_nearest_point(vu0_q, s32 *, s32);

/* Whether this is the first run of the current state. */
static inline s32 enterState(Moby *moby) {
    s32 first = (moby->entered ^ 1) & 1;

    if (first != 0) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

static inline s32 near(vu0_q a, vu0_q b, f32 squaredRange) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones());
    return vu0_read_x(sum[0]) < squaredRange;
}

static inline s32 isBelow(vu0_q v, f32 height) {
    return vec_z(v) - 3.8f < height;
}

static inline f32 part(f32 value, f32 whole) {
    return value / whole;
}

static inline f32 rest(f32 value, f32 whole) {
    return 1.0f - value / whole;
}

static inline f32 smaller(f32 a, f32 b) {
    return b < a ? b : a;
}

/* Runs the state of the moby. */
void drone_run_state(Moby *moby) {
    Vars *vars = moby->vars;

    switch (moby->state) {
    case 0:
        break;
    case 1:
        if (enterState(moby)) {
            vars->timer = rand_int_pal(0xD0, 0x21E);
            func_L01_005B9478(moby, 0);
        }
        moby_mover_hover_to_yaw(moby, moby->yaw);
        if (moby_get_action_pal(moby) == 0 && timer_tick_short(&vars->timer) != 0) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        if (enterState(moby)) {
            f32 range = rand_range_pal(0.0f, 10.0f);
            vu0_q offset = vector_level_from_angle(&D_L01_00223AD0, range, rand_range_pal(-3.1415927f, 3.1415927f));

            vars->goal = vu0_add_xyz(vars->home, offset);
        }
        moby_move_toward_point(moby, vars->goal, 0.120000005f);
        if ((moby_get_motion_vars_pal(moby)->flags & 4) || (moby_get_motion_vars_pal(moby)->flags & 0x200)
            || (moby_get_motion_vars_pal(moby)->flags & 0x400)) {
            if (rand_below_pal(5) == 0) {
                moby_start_action_pal(moby, 1, 0, 0, 0, 0, 0.0f);
            }
            func_00474368(moby, 1, -1);
        }
        break;
    case 3:
        if (enterState(moby)) {
            vars->timer = 0xFA;
        }
        moby_mover_hover_to_yaw(moby, moby->yaw);
        if (timer_tick_short(&vars->timer) != 0) {
            func_00474368(moby, 1, 0);
        }
        break;
    case 4:
        if (enterState(moby)) {
            Follow *follow = &vars->follow;
            s32 *path = level_splines[vars->f40C];

            follow->path = path;
            follow->point = path_find_nearest_point(moby->position, path, 1);
            if (follow->point >= (path[0] >> 1)) {
                follow->last = 0;
            } else {
                follow->last = path[0] - 1;
            }
        }
        if (moby_follow_spline_by_index(moby, vars->f40C, 0.120000005f) != 0 || (moby_get_motion_vars_pal(moby)->flags & 0x200)
            || (moby_get_motion_vars_pal(moby)->flags & 0x400)) {
            if (rand_below_pal(3) == 0) {
                moby_start_action_pal(moby, 1, 0, 0, 0, 0, 0.0f);
            }
            func_00474368(moby, 5, -1);
        }
        break;
    case 5:
        if (enterState(moby)) {
            vars->timer = rand_int_pal(0x64, 0xA7);
        }
        moby_mover_hover_to_yaw(moby, moby->yaw);
        if (timer_tick_short(&vars->timer) != 0) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 6:
        if (enterState(moby)) {
            if (vars->f418 >= 0) {
                Follow *follow = &vars->follow;
                s32 *path = level_splines[vars->f418];

                follow->path = path;
                follow->point = path_find_nearest_point(moby->position, path, 1);
                follow->last = path[0] - 1;
            }
        }
        if (moby_follow_spline_by_index(moby, vars->f418, 0.22000001f) != 0 || (moby_get_motion_vars_pal(moby)->flags & 0x200)
            || (moby_get_motion_vars_pal(moby)->flags & 0x400)) {
            vars->home = moby->position;
            vars->goal = moby->position;
            vars->f592 = 1;
            func_00474368(moby, 7, 3);
        }
        break;
    case 7: {
        s32 there;

        if (enterState(moby)) {
            if (vars->f41C >= 0) {
                vars->goal = moby_group_find_second_best_spot(moby, vars->f41C);
            } else {
                f32 range = lerp_float_pal(15.0f, 25.0f, rand_range_pal(0.0f, 1.0f));
                f32 angle = math_atan2_pal(vec_x(moby->position) - vec_x(vars->target), vec_y(moby->position) - vec_y(vars->target));
                vu0_q offset = vector_level_from_angle(&D_L01_00223AD0, range, angle_add_pal(angle, rand_range_pal(-0.5235988f, 0.5235988f)));
                f32 height = collision_ground_height(offset, 0, 0, 0.5f, 32.0f);

                u8 below = isBelow(offset, height);

                if (below) {
                    offset = vu0_set_zf(offset, height + 3.8f);
                }
                vars->goal = vu0_add_xyz(vars->target, offset);
            }
        }
        there = near(vars->goal, moby->position, 4.0f);
        moby_move_to_point_facing(moby, vars->goal, vars->target, 0.22000001f);
        if ((moby_get_motion_vars_pal(moby)->flags & 0x200) || (moby_get_motion_vars_pal(moby)->flags & 0x400) || there) {
            if (encounter_request_reinforcement(vars->f3C0, moby, 0) != 0) {
                func_L01_005B9478(moby, 2);
                moby_start_action_pal(moby, 2, 0, 0, 0, 0, 0.0f);
                func_00474368(moby, 9, -1);
            }
        }
        break;
    }
    case 8:
        if (enterState(moby) || moby_get_jump_state_pal(moby) != 0) {
            vars->timer = 0x25;
        }
        moby_turn_toward_point(moby, vars->target);
        if (timer_tick_short(&vars->timer) != 0) {
            func_L01_005B9478(moby, 2);
            moby_start_action_pal(moby, 2, 0, 0, 0, 0, 0.0f);
            func_00474368(moby, 9, -1);
        }
        break;
    case 9:
        if (enterState(moby) || moby_get_jump_state_pal(moby) != 0) {
            vars->sound = sound_play_moby_pal(0xD, 4, moby);
            vars->timer = 0x64;
        }
        drone_lead_target(moby);
        moby_move_to_point_facing(moby, vars->goal, vars->target, 0.22000001f);
        if (vars->f328 == 0 && vars->f334 >= 0) {
            vars->timer = 0x64;
        }
        if (vars->timer < 0x4B || moby_get_action_pal(moby) == 0) {
            drone_draw_charge_glow(moby, smaller(part(moby->charge, 100.0f), 1.0f));
        }
        if (timer_tick_short(&vars->timer) != 0 && moby_get_action_pal(moby) == 0) {
            if (vars->sound != -1) {
                sound_stop_handle(vars->sound);
            }
            moby_start_action_pal(moby, 7, 0, 0, 0, 0, 0.0f);
            func_L01_005B9478(moby, 3);
            func_00474368(moby, 0xA, -1);
            vars->aimed = vars->enemy;
            vars->aim = vars->target;
        }
        break;
    case 10:
        if (vars->aimed == vars->enemy) {
            drone_lead_target(moby);
            vars->aim = vars->target;
        } else {
            vars->target = vars->aim;
        }
        moby_turn_toward_point(moby, vars->target);
        drone_draw_charge_glow(moby, rest(moby->charge, 150.0f));
        if (moby_get_jump_state_pal(moby) != 0) {
            func_L01_005B9478(moby, 0);
            func_00474368(moby, 0xB, -1);
        } else if (vars->f593 != 0) {
            func_L01_005B9478(moby, 0);
            moby_start_action_pal(moby, 5, 0, 0, 0, 0, 0.0f);
            func_00474368(moby, 0xB, -1);
        } else if (moby_get_action_pal(moby) == 7) {
            moby->charge = 0;
        } else {
            drone_fire_barrels(moby);
            if (moby->charge > 0x96) {
                func_L01_005B9478(moby, 0);
                moby_start_action_pal(moby, 4, 0, 0, 0, 0, 0.0f);
                func_00474368(moby, 0xB, -1);
            }
        }
        break;
    case 11:
        if (enterState(moby)) {
            encounter_refund_reinforcement(moby);
            vars->timer = 0x25;
        }
        moby_turn_toward_point(moby, vars->target);
        if (moby_get_jump_state_pal(moby) != 0) {
            vars->timer = 0;
        } else if (vars->f593 != 0) {
            vars->timer = 0;
            moby_start_action_pal(moby, 5, 0, 0, 0, 0, 0.0f);
        } else if (moby_get_action_pal(moby) == 0 && timer_tick_short(&vars->timer) != 0) {
            func_00474368(moby, 7, -1);
        }
        break;
    case 12:
        moby_mover_hover_to_yaw(moby, moby->yaw);
        if (moby_get_action_pal(moby) == 0) {
            func_00474368(moby, 1, 0);
            vars->home = moby->position;
            vars->goal = moby->position;
        }
        break;
    case 13:
    case 14:
        break;
    }
}
