/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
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
    u8 pad000[0x50];
    Follow follow;
    u8 pad160[0x310 - 0x160];
    vu0_q target;
    void *enemy;
    u8 pad324[4];
    s16 f328;
    u8 pad32A[0x334 - 0x32A];
    s32 f334;
    u8 pad338[0x3C0 - 0x338];
    u8 *encounter;
    u8 pad3C4[0x40C - 0x3C4];
    s32 patrol;
    u8 pad410[8];
    s32 approach;
    s32 volume;
    u8 pad420[0x540 - 0x420];
    vu0_q home;
    vu0_q goal;
    vu0_q lastTarget;
    u8 pad570[4];
    void *lastEnemy;
    u8 pad578[4];
    s16 timer;
    u8 pad57E[0x592 - 0x57E];
    u8 arrived;
    u8 target_dead;
    u8 pad594[0x8AC - 0x594];
    s32 sound;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x6A - 0x21];
    u16 clock;
    u8 pad6C[0xAC - 0x6C];
    Vars *vars;
    u8 padB0[0xE];
    u8 entered;
    u8 padBF[0xF8 - 0xBF];
    f32 heading;
} Moby;

typedef struct {
    u8 pad00[4];
    s32 flags;
} Motion;

extern s32 *level_splines[];
extern u8 D_002239D0[8];

extern s32 timer_tick_short(s16 *);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, void *, f32, f32);
extern f32 lerp_float(f32, f32, f32);
extern Motion *moby_get_motion_vars(void *);
extern s32 moby_start_action(void *, s32, void *, s32, s32, s32, f32);
extern u8 moby_get_action(void *);
extern u8 moby_get_jump_state(void *);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby(s32, s32, void *);
extern vu0_q vector_level_from_angle(void *, f32, f32);
extern void drone_fire_barrels(Moby *);
extern void drone_lead_target(Moby *);
extern void drone_draw_charge_glow(Moby *, f32);
extern s32 encounter_request_reinforcement(u8 *, void *, s32);
extern s32 encounter_refund_reinforcement(void *);
extern vu0_q moby_group_find_second_best_spot(Moby *, s32);
extern void moby_move_toward_point(Moby *, vu0_q, f32);
extern s32 moby_move_to_point_facing(Moby *, vu0_q, vu0_q, f32);
extern void moby_mover_hover_to_yaw(Moby *, f32);
extern s32 moby_turn_toward_point(Moby *, vu0_q);
extern s32 moby_follow_spline_by_index(Moby *, s32, f32);
extern u8 func_L01_005B4F70(Moby *, s32);
extern u8 path_find_nearest_point(vu0_q, s32 *, s32);

/* Marks the state as begun; true the first time. */
static __inline__ s32 set_once(Moby *moby)
{
    s32 flags = moby->entered;

    if ((flags ^ 1) & 1) {
        moby->entered = flags | 1;
        return 1;
    }
    return 0;
}

static __inline__ void set_z(vu0_q *v, f32 z)
{
    *v = vu0_set_z(*v, vu0_float_x(z));
}

static __inline__ f32 angle_xy(vu0_q to, vu0_q from)
{
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

static __inline__ f32 distance_squared(vu0_q a, vu0_q b)
{
    vu0_q sum[1];

    vu0_q way = vu0_sub_xyz(a, b);

    sum[0] = vu0_dot_xyz(way, way);
    return vu0_read_x(sum[0]);
}

static __inline__ s32 is_below(vu0_q v, f32 ground)
{
    return vec_z(v) - 3.8f < ground;
}

static __inline__ f32 ratio(f32 a, f32 b)
{
    return a / b;
}

static __inline__ f32 rest(f32 clock, f32 time)
{
    return 1.0f - clock / time;
}

/* Runs one of the drone's states: hover, wander, follow a path, close in on its target, take aim, fire and rest. */
void drone_run_state(Moby *moby)
{
    Vars *vars = moby->vars;

    switch (moby->state) {
    case 0:
    case 13:
    case 14:
        break;
    case 1:
        if (set_once(moby)) {
            vars->timer = rand_int(250, 650);
            func_L01_005B4F70(moby, 0);
        }
        moby_mover_hover_to_yaw(moby, moby->heading);
        if (moby_get_action(moby) == 0 && timer_tick_short(&vars->timer)) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (set_once(moby)) {
            f32 length = rand_range(0.0f, 10.0f);

            vu0_q way = vector_level_from_angle(D_002239D0, length, rand_range(-3.1415927f, 3.1415927f));

            vars->goal = vu0_add_xyz(vars->home, way);
        }
        moby_move_toward_point(moby, vars->goal, 0.10000001f);
        if ((moby_get_motion_vars(moby)->flags & 4) || (moby_get_motion_vars(moby)->flags & 0x200) || (moby_get_motion_vars(moby)->flags & 0x400)) {
            if (rand_below(5) == 0) {
                moby_start_action(moby, 1, 0, 0, 0, 0, 0.0f);
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    case 3:
        if (set_once(moby)) {
            vars->timer = 300;
        }
        moby_mover_hover_to_yaw(moby, moby->heading);
        if (timer_tick_short(&vars->timer)) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 4:
        if (set_once(moby)) {
            Follow *follow = &vars->follow;
            s32 *path = level_splines[vars->patrol];

            follow->path = path;
            follow->point = path_find_nearest_point(moby->position, path, 1);
            if (!(follow->point < (path[0] >> 1))) {
                follow->last = 0;
            } else {
                follow->last = path[0] - 1;
            }
        }
        if (moby_follow_spline_by_index(moby, vars->patrol, 0.10000001f) || (moby_get_motion_vars(moby)->flags & 0x200) || (moby_get_motion_vars(moby)->flags & 0x400)) {
            if (rand_below(3) == 0) {
                moby_start_action(moby, 1, 0, 0, 0, 0, 0.0f);
            }
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5:
        if (set_once(moby)) {
            vars->timer = rand_int(120, 200);
        }
        moby_mover_hover_to_yaw(moby, moby->heading);
        if (timer_tick_short(&vars->timer)) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 6:
        if (set_once(moby)) {
            if (vars->approach >= 0) {
                Follow *follow = &vars->follow;
                s32 *path = level_splines[vars->approach];

                follow->path = path;
                follow->point = path_find_nearest_point(moby->position, path, 1);
                follow->last = path[0] - 1;
            }
        }
        if (moby_follow_spline_by_index(moby, vars->approach, 0.18333334f) || (moby_get_motion_vars(moby)->flags & 0x200) || (moby_get_motion_vars(moby)->flags & 0x400)) {
            vars->home = moby->position;
            vars->goal = moby->position;
            vars->arrived = 1;
            moby_set_state(moby, 7, 3);
        }
        break;
    case 7: {
        s32 close;

        if (set_once(moby)) {
            if (vars->volume >= 0) {
                vars->goal = moby_group_find_second_best_spot(moby, vars->volume);
            } else {
                f32 length = lerp_float(15.0f, 25.0f, rand_range(0.0f, 1.0f));
                f32 angle = angle_xy(moby->position, vars->target);
                vu0_q way = vector_level_from_angle(D_002239D0, length, angle_add(angle, rand_range(-0.5235988f, 0.5235988f)));
                f32 ground = collision_ground_height(way, 0, 0, 0.5f, 32.0f);

                if ((u8)is_below(way, ground)) {
                    set_z(&way, ground + 3.8f);
                }
                vars->goal = vu0_add_xyz(vars->target, way);
            }
        }
        close = distance_squared(vars->goal, moby->position) < 4.0f;
        moby_move_to_point_facing(moby, vars->goal, vars->target, 0.18333334f);
        if ((moby_get_motion_vars(moby)->flags & 0x200) || (moby_get_motion_vars(moby)->flags & 0x400) || close) {
            if (encounter_request_reinforcement(vars->encounter, moby, 0)) {
                func_L01_005B4F70(moby, 2);
                moby_start_action(moby, 2, 0, 0, 0, 0, 0.0f);
                moby_set_state(moby, 9, -1);
            }
        }
        break;
    }
    case 8:
        if (set_once(moby) || moby_get_jump_state(moby)) {
            vars->timer = 45;
        }
        moby_turn_toward_point(moby, vars->target);
        if (timer_tick_short(&vars->timer)) {
            func_L01_005B4F70(moby, 2);
            moby_start_action(moby, 2, 0, 0, 0, 0, 0.0f);
            moby_set_state(moby, 9, -1);
        }
        break;
    case 9:
        if (set_once(moby) || moby_get_jump_state(moby)) {
            vars->sound = sound_play_moby(13, 4, moby);
            vars->timer = 120;
        }
        drone_lead_target(moby);
        moby_move_to_point_facing(moby, vars->goal, vars->target, 0.18333334f);
        if (vars->f328 == 0 && vars->f334 >= 0) {
            vars->timer = 120;
        }
        if (vars->timer < 90 || moby_get_action(moby) == 0) {
            f32 charge = ratio(moby->clock, 120.0f);

            drone_draw_charge_glow(moby, charge > 1.0f ? 1.0f : charge);
        }
        if (timer_tick_short(&vars->timer) && moby_get_action(moby) == 0) {
            if (vars->sound != -1) {
                sound_stop_handle(vars->sound);
            }
            moby_start_action(moby, 7, 0, 0, 0, 0, 0.0f);
            func_L01_005B4F70(moby, 3);
            moby_set_state(moby, 10, -1);
            vars->lastEnemy = vars->enemy;
            vars->lastTarget = vars->target;
        }
        break;
    case 10:
        if (vars->lastEnemy == vars->enemy) {
            drone_lead_target(moby);
            vars->lastTarget = vars->target;
        } else {
            vars->target = vars->lastTarget;
        }
        moby_turn_toward_point(moby, vars->target);
        drone_draw_charge_glow(moby, rest(moby->clock, 180.0f));
        if (moby_get_jump_state(moby)) {
            func_L01_005B4F70(moby, 0);
            moby_set_state(moby, 11, -1);
        } else if (vars->target_dead) {
            func_L01_005B4F70(moby, 0);
            moby_start_action(moby, 5, 0, 0, 0, 0, 0.0f);
            moby_set_state(moby, 11, -1);
        } else if (moby_get_action(moby) == 7) {
            moby->clock = 0;
        } else {
            drone_fire_barrels(moby);
            if (moby->clock > 180) {
                func_L01_005B4F70(moby, 0);
                moby_start_action(moby, 4, 0, 0, 0, 0, 0.0f);
                moby_set_state(moby, 11, -1);
            }
        }
        break;
    case 11:
        if (set_once(moby)) {
            encounter_refund_reinforcement(moby);
            vars->timer = 45;
        }
        moby_turn_toward_point(moby, vars->target);
        if (moby_get_jump_state(moby)) {
            vars->timer = 0;
        } else if (vars->target_dead) {
            vars->timer = 0;
            moby_start_action(moby, 5, 0, 0, 0, 0, 0.0f);
        } else if (moby_get_action(moby) == 0 && timer_tick_short(&vars->timer)) {
            moby_set_state(moby, 7, -1);
        }
        break;
    case 12:
        moby_mover_hover_to_yaw(moby, moby->heading);
        if (moby_get_action(moby) == 0) {
            moby_set_state(moby, 1, 0);
            vars->home = moby->position;
            vars->goal = moby->position;
        }
        break;
    }
}
