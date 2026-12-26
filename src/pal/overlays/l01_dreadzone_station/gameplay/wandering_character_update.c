/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x83];
    u8 anim;
    u8 pad84[0x17C];
    u8 look[0x170];
    s32 near_area;
    s32 far_area;
    u8 pad378[4];
    s32 line;
    u8 pad380[4];
    s32 idle;
    s32 wander;
    s32 talk;
    u8 pad390[0x10];
    vu0_q goal;
    vu0_q home;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x10];
    u8 visible;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x31];
    u8 gait;
    u8 pad68;
    u8 mode;
    u8 pad6A[0x42];
    Vars *vars;
    u8 padB0[0xE];
    u8 started;
    u8 padBF[0x39];
    f32 heading;
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2E60];
    s32 index;
} Player;

typedef struct {
    u8 pad0[4];
    s32 flags;
    u8 pad8[0xD0];
    f32 speed;
    f32 turn;
} Motion;

extern s32 D_00171C94[];
extern s32 D_0021E8A4;
extern s32 coop_campaign_active;
extern s32 game_state[1];

extern s32 timer_tick_pal(s32 *);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern Motion *moby_get_motion_vars_pal(Moby *);
extern void moby_walk_to_pal(Moby *, vu0_q, f32);
extern s32 moby_mover_hold_position(Moby *);
extern s32 moby_start_action_pal(Moby *, s32, s32, s32, s32, s32, f32);
extern s32 moby_stop_action(Moby *, s32, s32);
extern void moby_motion_update(Moby *);
extern s32 wandering_character_init(Moby *);
extern void wandering_character_say_line(Moby *, s32);
extern s32 wandering_character_has_pending_line(Moby *);
extern s32 wandering_character_is_line_playing(Moby *);
extern s32 wandering_character_pick_destination(Moby *);
extern Player *wandering_character_find_nearest_hero(Moby *);
extern s32 area_contains_any_player(s32);
extern void moby_set_phase(Moby *, s32);
extern void moby_look_at_update_keep_split(Moby *, u8 *, s32, s32, s32);
extern s32 moby_mover_turn_to_yaw(Moby *, f32);

/* Sets the bit for the start of a mode; tells whether it was still clear. */
static __inline__ s32 begin_mode(Moby *moby) {
    if (!(moby->started & 2)) {
        moby->started |= 2;
        return 1;
    }
    return 0;
}

/* Sets the bit for the start of a state; tells whether it was still clear. */
static __inline__ s32 begin_state(Moby *moby) {
    if ((moby->started ^ 1) & 1) {
        moby->started |= 1;
        return 1;
    }
    return 0;
}

/* The direction from one place to another. */
static __inline__ f32 angle_to(vu0_q to, vu0_q from) {
    return math_atan2_pal(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* A time between low and high seconds, in frames. */
static __inline__ s32 seconds(s32 low, s32 high) {
    return (s32)((f32)rand_int_pal(low, high) * 50.0f);
}

/* Picks something to say, and the state that goes with it. */
static __inline__ void talk(Moby *moby, Vars *vars) {
    wandering_character_say_line(moby, (D_0021E8A4 == 0 && coop_campaign_active == 1) ? 0 : rand_range_pal(0.0f, 1.0f) < 0.6f ? 0 : 1);
    vars->talk = seconds(40, 60);
    if (vars->line == 0) {
        func_00474368(moby, 3, -1);
    } else {
        func_00474368(moby, 1, -1);
    }
}

/* Whether the object is so far turned away from the player that it has to turn. */
static __inline__ s32 must_turn(Moby *moby, Player *player) {
    s32 turn = 0;

    if ((moby->gait == 2 || angle_distance(moby->heading, angle_to(player->position, moby->position)) > 0.785398185f)
        && angle_distance(moby->heading, angle_to(player->position, moby->position)) > 0.052359879f) {
        turn = 1;
    }
    return turn;
}

/* Updates a character that waits, walks to a place or talks to the nearest player, by the area the player is in. */
void wandering_character_update(Moby *moby) {
    Vars *vars = moby->vars;

    if (wandering_character_init(moby)) {
        return;
    }
    if (game_state[0] == 2 || (!(D_00171C94[0] & 0x10000000) && D_0021E8A4 == 0 && coop_campaign_active == 0)) {
        moby->visible = 0;
        moby->flags |= 1;
    } else {
        moby->visible = 1;
        moby->flags &= ~1;
    }
    switch (moby->mode) {
    case 0:
        if (area_contains_any_player(vars->near_area)) {
            func_00474368(moby, 1, 1);
        }
        break;
    case 1:
        if (begin_mode(moby)) {
            f32 pair[2];
            s32 vf15;

            vu0_sin_cos(angle_to(wandering_character_find_nearest_hero(moby)->position, vars->home), pair, vf15);
            vars->goal = vu0_set_xyz(vars->goal, vu0_join(vu0_quad_floats(pair[1] * 3.0f, pair[0] * 3.0f), vu0_pair_const(0, 0)));
            vars->goal = vu0_add_xyz(vars->goal, vars->home);
            func_00474368(moby, 2, -1);
        }
        if (moby->state != 2) {
            func_00474368(moby, 3, 2);
        }
        break;
    case 2:
        if (begin_mode(moby)) {
            talk(moby, vars);
        }
        if (!area_contains_any_player(vars->far_area) && moby->state != 3) {
            func_00474368(moby, 1, 0);
        } else if (!wandering_character_has_pending_line(moby) && timer_tick_pal(&vars->talk)) {
            talk(moby, vars);
        }
        break;
    }
    switch (moby->state) {
    case 1:
        if (begin_state(moby)) {
            vars->idle = seconds(5, 10);
            vars->wander = seconds(7, 9);
            moby_stop_action(moby, vars->anim, 0);
        }
        if (moby->mode == 0) {
            moby_mover_hold_position(moby);
            if (vars->anim == 0 || timer_tick_pal(&vars->idle)) {
                if (moby->gait == 0) {
                    moby_start_action_pal(moby, (s32)rand_range_pal(1.0f, 3.0f), 0, 0, 0, 0, 0.0f);
                    vars->idle = seconds(5, 10);
                    moby_set_phase(moby, 1);
                } else {
                    moby_stop_action(moby, vars->anim, 0);
                    vars->idle = seconds(5, 10);
                    moby_set_phase(moby, 0);
                }
            }
        } else {
            Player *player = wandering_character_find_nearest_hero(moby);

            if ((u8)must_turn(moby, player)) {
                moby_stop_action(moby, vars->anim, 0);
                moby_mover_turn_to_yaw(moby, angle_to(player->position, moby->position));
                moby_set_phase(moby, 2);
            } else {
                moby_mover_turn_to_yaw(moby, moby->heading);
                if (vars->anim == 0 || timer_tick_pal(&vars->idle)) {
                    if (moby->gait == 0) {
                        moby_start_action_pal(moby, rand_int_pal(1, 3), 0, 0, 0, 0, 0.0f);
                        vars->idle = seconds(5, 10);
                        moby_set_phase(moby, 1);
                    } else {
                        moby_stop_action(moby, vars->anim, 0);
                        vars->idle = seconds(5, 10);
                        moby_set_phase(moby, 0);
                    }
                }
            }
        }
        if (moby->mode == 0 && timer_tick_pal(&vars->wander)) {
            if (wandering_character_pick_destination(moby)) {
                func_00474368(moby, 2, -1);
            }
        }
        break;
    case 2:
        moby_walk_to_pal(moby, vars->goal, 0.026f);
        if (((moby_get_motion_vars_pal(moby)->flags & 4) && moby_get_motion_vars_pal(moby)->turn == 0.0f && moby_get_motion_vars_pal(moby)->speed == 0.0f)
            || (moby_get_motion_vars_pal(moby)->flags & 4)) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 3:
        if (begin_state(moby)) {
            moby_stop_action(moby, vars->anim, 0);
        }
        if (!wandering_character_is_line_playing(moby)) {
            Player *player;

            if (vars->anim != 0) {
                moby_stop_action(moby, vars->anim, 0);
            }
            player = wandering_character_find_nearest_hero(moby);
            if (angle_distance(moby->heading, angle_to(player->position, moby->position)) > 0.785398185f) {
                moby_mover_turn_to_yaw(moby, angle_to(player->position, moby->position));
            } else {
                moby_mover_turn_to_yaw(moby, moby->heading);
            }
        } else if (vars->anim == 0) {
            moby_start_action_pal(moby, 4, 0, 0, 0, 0, 0.0f);
            moby_mover_turn_to_yaw(moby, moby->heading);
        }
        if (!wandering_character_has_pending_line(moby)) {
            func_00474368(moby, 1, -1);
        }
        break;
    }
    moby_motion_update(moby);
    moby_look_at_update_keep_split(moby, vars->look, 2, 1, wandering_character_find_nearest_hero(moby)->index);
}
