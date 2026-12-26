/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad000[0x50];
    vu0_q spot;
    s32 target;
    u8 pad064[0x123 - 0x64];
    u8 f123;
    u8 pad124[0x140 - 0x124];
    s32 f140;
    u8 pad144[0x38F - 0x144];
    u8 f38F;
    u8 pad390[0x470 - 0x390];
    s32 spline_index;
    u8 pad474[0x490 - 0x474];
    f32 range;
    f32 turn;
    f32 rate;
    u8 pad49C[4];
    s32 timer;
    s32 f4A4;
    s32 wait_timer;
    u8 pad4AC[4];
    s32 f4B0;
    u8 pad4B4[4];
    f32 reach;
    u8 f4BC;
    u8 pad4BD[3];
    vu0_q home;
    vu0_q goal;
    vu0_q aim;
} ExploderVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    ExploderVars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 entered;
    u8 padBF[0xF0 - 0xBF];
    vu0_q rotation;
} Moby;

typedef struct {
    s32 f0;
    s32 flags;
    u8 pad08[0xD8 - 8];
    f32 fD8;
    f32 fDC;
} MotionVars;

extern u8 D_221280;

extern s32 timer_tick_pal(s32 *);
extern s32 rand_int_pal(s32, s32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, Moby *, f32, f32);
extern MotionVars *moby_get_motion_vars_pal(Moby *);
extern void moby_walk_to_pal(Moby *, vu0_q, f32);
extern void moby_mover_hold_position(Moby *);
extern s32 moby_start_action_pal(Moby *, s32, void *, s32, s32, s32, f32);
extern s32 moby_get_jump_state_pal(Moby *);
extern s32 func_00511D80(s32);
extern s32 exploder_init(Moby *);
extern s32 enemy_blow_up_into_pieces(Moby *);
extern void exploder_restart(Moby *);
extern s32 exploder_update_damage(Moby *);
extern s32 exploder_update_visuals(Moby *);
extern void func_L01_004C5868(Moby *, s32);
extern void func_L01_004C5900(Moby *);
extern s32 func_L01_004C5940(Moby *, s32);
extern void exploder_melee_action(void);
extern s32 spawn_effect_class_dispatch(void *, void *, void *, void *, s32, s32, s32);
extern void func_L01_0055DD70(Moby *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32, u32, u32);
extern void moby_try_circle_point(Moby *, vu0_q, f32, f32);
extern s32 moby_follow_spline_by_index(Moby *, s32, f32);
extern s32 func_L01_005B93B8(Moby *, s32);

/* Whether this is the first update since the last change of state. */
static __inline__ s32 is_first(Moby *moby) {
    u8 entered = moby->entered;

    if ((entered ^ 1) & 1) {
        moby->entered = entered | 1;
        return 1;
    }
    return 0;
}

/* A time of 60 updates a second in the 50 of this version. */
static __inline__ s32 frames(s32 time) {
    return (time * 5 + 2) / 6;
}

/* The distance of two points on the ground. */
static __inline__ f32 flat_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* The square of the distance of two points on the ground. */
static __inline__ f32 flat_square(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b)));
    return vu0_read_x(sum[0]);
}

/* Picks a point on the ground round the home of the object. */
static __inline__ void pick_goal(Moby *moby, ExploderVars *vars) {
    f32 ground;

    vector_random_speed_pal(&vars->goal, -vars->range, vars->range);
    vars->goal = vu0_add_xyz(vars->goal, vars->home);
    ground = collision_ground_height(vars->goal, 0, moby, 0.5f, 32.0f);
    vars->goal = vu0_set_z(vars->goal, vu0_float_x(ground));
}

static __inline__ f32 rise(Moby *moby, ExploderVars *vars) {
    return fabs_asm(vu0_lane_z(vars->spot) - vu0_lane_z(moby->position));
}

/* Runs the state of a walking enemy: it wanders round its home, follows its target and attacks when near, returns, and
 * comes apart. */
void exploder_update(Moby *moby) {
    ExploderVars *vars = moby->vars;
    s32 shown;
    s32 arrived;

    if (exploder_init(moby)) {
        return;
    }
    if (exploder_update_damage(moby)) {
        return;
    }
    shown = 1;
    switch (moby->state) {
    case 1:
    case 10:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        if (is_first(moby)) {
            vars->wait_timer = frames(rand_int_pal(15, 60));
            vars->timer = frames(rand_int_pal(100, 300));
            pick_goal(moby, vars);
        }
        if (moby->state == 1 && func_L01_004C5940(moby, 1)) {
            break;
        }
        if (vars->f123 == 0) {
            moby_walk_to_pal(moby, vars->goal, vars->rate * 0.020000001f);
            if (((moby_get_motion_vars_pal(moby)->flags & 4) && moby_get_motion_vars_pal(moby)->fDC == 0.0f &&
                 moby_get_motion_vars_pal(moby)->fD8 == 0.0f) ||
                vars->timer == 0) {
                func_00474368(moby, moby->state, -1);
            }
        }
        timer_tick_pal(&vars->wait_timer);
        timer_tick_pal(&vars->timer);
        break;
    case 3:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        shown = 0;
        if (is_first(moby)) {
            vars->f4A4 = frames(rand_int_pal(100, 400));
        }
        if (vars->f123 == 0) {
            if (func_L01_004C5940(moby, 0) == 0) {
                vars->f4A4 = frames(rand_int_pal(100, 400));
            }
            if (vars->target != 0) {
                func_L01_005B93B8(moby, vars->target);
            }
            moby_try_circle_point(moby, vars->aim, vars->turn * 0.017453292f, vars->rate * 0.020000001f);
            if (vars->target != 0) {
                if (func_00511D80(vars->target)) {
                    s32 near = 0;

                    if ((vars->f140 == vars->target || flat_distance(moby->position, vars->spot) < 2.5f) &&
                        rise(moby, vars) < 4.0f) {
                        near = 1;
                    }
                    if (!(u8)near) {
                        break;
                    }
                    if (vars->f4BC == 0) {
                        func_00474368(moby, 8, -1);
                    } else {
                        moby_start_action_pal(moby, 1, exploder_melee_action, 0, 0, 0, 0.0f);
                    }
                } else {
                    s32 near = 0;

                    if (flat_distance(moby->position, vars->spot) < 2.5f &&
                        rise(moby, vars) < 4.0f) {
                        near = 1;
                    }
                    if (!(u8)near) {
                        break;
                    }
                    if (vars->f4BC == 0) {
                        func_00474368(moby, 8, -1);
                    } else {
                        moby_start_action_pal(moby, 1, exploder_melee_action, 0, 0, 0, 0.0f);
                    }
                }
            }
        } else {
            moby_mover_hold_position(moby);
        }
        break;
    case 4:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        shown = 0;
        if (moby_follow_spline_by_index(moby, vars->spline_index, vars->rate * 0.020000001f)) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 5:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        shown = 0;
        moby_walk_to_pal(moby, vars->goal, vars->rate * 0.020000001f);
        arrived = flat_square(moby->position, vars->goal) < vars->reach * vars->reach;
        if ((u8)arrived) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 6:
        if (is_first(moby)) {
            vars->timer = frames(rand_int_pal(0, 90));
        }
        shown = 0;
        if (timer_tick_pal(&vars->timer)) {
            exploder_restart(moby);
            spawn_effect_class_dispatch(&D_221280, moby, &moby->position, &moby->rotation, 0, 0, 0);
            vars->f4B0 = 50;
            vars->f38F = 1;
            func_00474368(moby, 1, -1);
        }
        break;
    case 7:
        if (is_first(moby)) {
            vars->timer = frames(rand_int_pal(30, 60));
        }
        moby_mover_hold_position(moby);
        if (timer_tick_pal(&vars->timer)) {
            func_L01_0055DD70(moby, &moby->position, &moby->rotation, 1, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
        }
        break;
    case 8:
        if (is_first(moby)) {
            enemy_blow_up_into_pieces(moby);
        }
        return;
    case 2:
    case 9:
    case 11:
        break;
    }
    func_L01_004C5900(moby);
    func_L01_004C5868(moby, shown);
    exploder_update_visuals(moby);
}
