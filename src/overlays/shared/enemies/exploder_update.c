/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

struct Moby;

/* What the creature keeps for itself. */
typedef struct {
    u8 pad000[0x50];
    vu0_q spot; /* where its target stands */
    struct Moby *target;
    u8 pad064[0x123 - 0x64];
    u8 f123;
    u8 pad124[0x140 - 0x124];
    struct Moby *f140;
    u8 pad144[0x38F - 0x144];
    u8 f38F;
    u8 pad390[0x470 - 0x390];
    s32 spline_index;
    u8 pad474[0x490 - 0x474];
    f32 range;
    f32 turn; /* degrees */
    f32 rate; /* a second */
    u8 pad49C[0x4A0 - 0x49C];
    s32 timer;
    s32 f4A4;
    s32 wait_timer;
    u8 pad4AC[0x4B0 - 0x4AC];
    s32 f4B0;
    u8 pad4B4[0x4B8 - 0x4B4];
    f32 reach;
    u8 f4BC;
    u8 pad4BD[0x4C0 - 0x4BD];
    vu0_q home;
    vu0_q goal;
    vu0_q aim;
} ExploderVars;

/* An object. */
typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    ExploderVars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
    u8 padBF[0xF0 - 0xBF];
    vu0_q fF0;
} Moby;

/* The motion that plays. */
typedef struct {
    u8 pad00[4];
    s32 flags;
    u8 pad08[0xD8 - 8];
    f32 fD8;
    f32 fDC;
} MotionVars;

extern s32 D_00222B20[2];

extern s32 timer_tick(s32 *);
extern s32 rand_int(s32, s32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, Moby *, f32, f32);
extern MotionVars *moby_get_motion_vars(Moby *);
extern void moby_walk_to(Moby *, vu0_q, f32);
extern s32 moby_mover_hold_position(Moby *);
extern s32 moby_start_action(Moby *, s32, s32 (*)(s32, s32), s32, s32, s32, f32);
extern s32 moby_get_jump_state(Moby *);
extern s32 func_00510CA8(Moby *);
extern s32 exploder_init(Moby *);
extern s32 enemy_blow_up_into_pieces(Moby *);
extern void exploder_restart(Moby *);
extern s32 exploder_update_damage(Moby *);
extern void exploder_update_visuals(Moby *);
extern void func_L01_004C3980(Moby *, s32);
extern s32 func_L01_004C3A18(Moby *);
extern s32 func_L01_004C3A58(Moby *, s32);
extern s32 exploder_melee_action(s32, s32);
extern void spawn_effect_class_dispatch(void *, Moby *, vu0_q *, vu0_q *, s32, s32, s32);
extern void func_L01_0055B180(Moby *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32, u32, u32);
extern s32 moby_try_circle_point(Moby *, vu0_q, f32, f32);
extern s32 moby_follow_spline_by_index(Moby *, s32, f32);
extern s32 func_L01_005B4EB0(Moby *, Moby *);

/* Says once for each state that it is new. */
static __inline__ s32 first(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* The distance between two points on the ground. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(way, way)), saved));
}

/* The square of the distance between two points on the ground. */
static __inline__ f32 distance2_xy(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q way = vu0_sub_xyz(a, b);
    vu0_q sum = vu0_sum_xy(vu0_mul(way, way));

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Is the target close enough to strike. */
static __inline__ s32 in_reach(Moby *moby, ExploderVars *vars) {
    s32 reached = 0;

    if (distance_xy(moby->position, vars->spot) < 2.5f && fabs_asm(vu0_lane_z(vars->spot) - vu0_lane_z(moby->position)) < 4.0f) {
        reached = 1;
    }
    return reached;
}

/* The same, but a target that is held already counts as near. */
static __inline__ s32 in_reach_or_held(Moby *moby, ExploderVars *vars) {
    s32 reached = 0;

    if ((vars->f140 == vars->target || distance_xy(moby->position, vars->spot) < 2.5f) &&
        fabs_asm(vu0_lane_z(vars->spot) - vu0_lane_z(moby->position)) < 4.0f) {
        reached = 1;
    }
    return reached;
}

/* Is the creature at its goal. */
static __inline__ s32 at_goal(Moby *moby, ExploderVars *vars) {
    return distance2_xy(moby->position, vars->goal) < vars->reach * vars->reach;
}

/* Blows itself up, or starts to strike. */
static __inline__ void strike(Moby *moby, ExploderVars *vars) {
    if (vars->f4BC == 0) {
        moby_set_state(moby, 8, -1);
    } else {
        moby_start_action(moby, 1, exploder_melee_action, 0, 0, 0, 0.0f);
    }
}

/* Update of a creature that wanders round its home, chases its target and blows up beside it. */
void exploder_update(Moby *moby) {
    ExploderVars *vars = moby->vars;
    s32 roaming;
    f32 ground;

    if (exploder_init(moby)) {
        return;
    }
    if (exploder_update_damage(moby)) {
        return;
    }
    roaming = 1;
    switch (moby->state) {
    case 1:
    case 10:
        if (moby_get_jump_state(moby)) {
            break;
        }
        if (first(moby)) {
            vars->wait_timer = rand_int(0xF, 0x3C);
            vars->timer = rand_int(0x78, 0x168);
            vector_random_speed(&vars->goal, -vars->range, vars->range);
            vars->goal = vu0_add_xyz(vars->goal, vars->home);
            ground = collision_ground_height(vars->goal, 0, moby, 0.5f, 32.0f);
            vars->goal = vu0_set_z(vars->goal, vu0_float_x(ground));
        }
        if (moby->state == 1 && func_L01_004C3A58(moby, 1)) {
            break;
        }
        if (vars->f123 == 0) {
            moby_walk_to(moby, vars->goal, vars->rate * 0.016666668f);
            if (((moby_get_motion_vars(moby)->flags & 4) && moby_get_motion_vars(moby)->fDC == 0.0f && moby_get_motion_vars(moby)->fD8 == 0.0f) ||
                vars->timer == 0) {
                moby_set_state(moby, moby->state, -1);
            }
        }
        timer_tick(&vars->wait_timer);
        timer_tick(&vars->timer);
        break;
    case 3:
        if (moby_get_jump_state(moby)) {
            break;
        }
        roaming = 0;
        if (first(moby)) {
            vars->f4A4 = rand_int(0x64, 0x190);
        }
        if (vars->f123 == 0) {
            if (!func_L01_004C3A58(moby, 0)) {
                vars->f4A4 = rand_int(0x64, 0x190);
            }
            if (vars->target != NULL) {
                func_L01_005B4EB0(moby, vars->target);
            }
            moby_try_circle_point(moby, vars->aim, vars->turn * 0.017453292f, vars->rate * 0.016666668f);
            if (vars->target != NULL) {
                if (func_00510CA8(vars->target)) {
                    if ((u8)in_reach_or_held(moby, vars)) {
                        strike(moby, vars);
                    }
                } else {
                    if ((u8)in_reach(moby, vars)) {
                        strike(moby, vars);
                    }
                }
            }
        } else {
            moby_mover_hold_position(moby);
        }
        break;
    case 4:
        if (moby_get_jump_state(moby)) {
            break;
        }
        roaming = 0;
        if (moby_follow_spline_by_index(moby, vars->spline_index, vars->rate * 0.016666668f)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 5:
        if (moby_get_jump_state(moby)) {
            break;
        }
        roaming = 0;
        moby_walk_to(moby, vars->goal, vars->rate * 0.016666668f);
        if ((u8)at_goal(moby, vars)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 6:
        if (first(moby)) {
            vars->timer = rand_int(0, 0x5A);
        }
        roaming = 0;
        if (timer_tick(&vars->timer)) {
            exploder_restart(moby);
            spawn_effect_class_dispatch(D_00222B20, moby, &moby->position, &moby->fF0, 0, 0, 0);
            vars->f4B0 = 0x3C;
            vars->f38F = 1;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 7:
        if (first(moby)) {
            vars->timer = rand_int(0x1E, 0x3C);
        }
        moby_mover_hold_position(moby);
        if (timer_tick(&vars->timer)) {
            func_L01_0055B180(moby, &moby->position, &moby->fF0, 1, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
        }
        break;
    case 8:
        if (first(moby)) {
            enemy_blow_up_into_pieces(moby);
        }
        return;
    case 2:
    case 9:
    case 11:
        break;
    }
    func_L01_004C3A18(moby);
    func_L01_004C3980(moby, roaming);
    exploder_update_visuals(moby);
}
