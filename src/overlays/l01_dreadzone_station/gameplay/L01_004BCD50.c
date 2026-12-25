/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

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

extern s32 D_00171C14[];
extern s32 D_0021E824;
extern s32 D_0021E828;
extern s32 game_state[1];

extern s32 timer_tick(s32 *);
extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern Motion *func_004765F0(Moby *);
extern void func_00480EC8(Moby *, vu0_q, f32);
extern s32 func_00480F40(Moby *);
extern s32 moby_start_action(Moby *, s32, s32, s32, s32, s32, f32);
extern s32 moby_stop_action(Moby *, s32, s32);
extern void moby_motion_update(Moby *);
extern s32 func_L01_004BD6E0(Moby *);
extern void func_L01_004BD848(Moby *, s32);
extern s32 func_L01_004BDA50(Moby *);
extern s32 func_L01_004BDAE8(Moby *);
extern s32 func_L01_004BDBD8(Moby *);
extern Player *func_L01_004BDD90(Moby *);
extern s32 func_L01_0056DB18(s32);
extern void func_L01_00591C70(Moby *, s32);
extern void func_L01_0059B948(Moby *, u8 *, s32, s32, s32);
extern s32 func_L01_005AB318(Moby *, f32);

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
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* A time between low and high seconds, in frames. */
static __inline__ s32 seconds(s32 low, s32 high) {
    return (s32)((f32)rand_int(low, high) * 60.0f);
}

/* Picks something to say, and the state that goes with it. */
static __inline__ void talk(Moby *moby, Vars *vars) {
    func_L01_004BD848(moby, (D_0021E824 == 0 && D_0021E828 == 1) ? 0 : rand_range(0.0f, 1.0f) < 0.6f ? 0 : 1);
    vars->talk = seconds(40, 60);
    if (vars->line == 0) {
        moby_set_state(moby, 3, -1);
    } else {
        moby_set_state(moby, 1, -1);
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
void func_L01_004BCD50(Moby *moby) {
    Vars *vars = moby->vars;

    if (func_L01_004BD6E0(moby)) {
        return;
    }
    if (game_state[0] == 2 || (!(D_00171C14[0] & 0x10000000) && D_0021E824 == 0 && D_0021E828 == 0)) {
        moby->visible = 0;
        moby->flags |= 1;
    } else {
        moby->visible = 1;
        moby->flags &= ~1;
    }
    switch (moby->mode) {
    case 0:
        if (func_L01_0056DB18(vars->near_area)) {
            moby_set_state(moby, 1, 1);
        }
        break;
    case 1:
        if (begin_mode(moby)) {
            f32 pair[2];
            s32 vf15;

            vu0_sin_cos(angle_to(func_L01_004BDD90(moby)->position, vars->home), pair, vf15);
            vars->goal = vu0_set_xyz(vars->goal, vu0_join(vu0_quad_floats(pair[1] * 3.0f, pair[0] * 3.0f), vu0_pair_const(0, 0)));
            vars->goal = vu0_add_xyz(vars->goal, vars->home);
            moby_set_state(moby, 2, -1);
        }
        if (moby->state != 2) {
            moby_set_state(moby, 3, 2);
        }
        break;
    case 2:
        if (begin_mode(moby)) {
            talk(moby, vars);
        }
        if (!func_L01_0056DB18(vars->far_area) && moby->state != 3) {
            moby_set_state(moby, 1, 0);
        } else if (!func_L01_004BDA50(moby) && timer_tick(&vars->talk)) {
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
            func_00480F40(moby);
            if (vars->anim == 0 || timer_tick(&vars->idle)) {
                if (moby->gait == 0) {
                    moby_start_action(moby, (s32)rand_range(1.0f, 3.0f), 0, 0, 0, 0, 0.0f);
                    vars->idle = seconds(5, 10);
                    func_L01_00591C70(moby, 1);
                } else {
                    moby_stop_action(moby, vars->anim, 0);
                    vars->idle = seconds(5, 10);
                    func_L01_00591C70(moby, 0);
                }
            }
        } else {
            Player *player = func_L01_004BDD90(moby);

            if ((u8)must_turn(moby, player)) {
                moby_stop_action(moby, vars->anim, 0);
                func_L01_005AB318(moby, angle_to(player->position, moby->position));
                func_L01_00591C70(moby, 2);
            } else {
                func_L01_005AB318(moby, moby->heading);
                if (vars->anim == 0 || timer_tick(&vars->idle)) {
                    if (moby->gait == 0) {
                        moby_start_action(moby, rand_int(1, 3), 0, 0, 0, 0, 0.0f);
                        vars->idle = seconds(5, 10);
                        func_L01_00591C70(moby, 1);
                    } else {
                        moby_stop_action(moby, vars->anim, 0);
                        vars->idle = seconds(5, 10);
                        func_L01_00591C70(moby, 0);
                    }
                }
            }
        }
        if (moby->mode == 0 && timer_tick(&vars->wander)) {
            if (func_L01_004BDBD8(moby)) {
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        func_00480EC8(moby, vars->goal, 0.0216666665f);
        if (((func_004765F0(moby)->flags & 4) && func_004765F0(moby)->turn == 0.0f && func_004765F0(moby)->speed == 0.0f)
            || (func_004765F0(moby)->flags & 4)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 3:
        if (begin_state(moby)) {
            moby_stop_action(moby, vars->anim, 0);
        }
        if (!func_L01_004BDAE8(moby)) {
            Player *player;

            if (vars->anim != 0) {
                moby_stop_action(moby, vars->anim, 0);
            }
            player = func_L01_004BDD90(moby);
            if (angle_distance(moby->heading, angle_to(player->position, moby->position)) > 0.785398185f) {
                func_L01_005AB318(moby, angle_to(player->position, moby->position));
            } else {
                func_L01_005AB318(moby, moby->heading);
            }
        } else if (vars->anim == 0) {
            moby_start_action(moby, 4, 0, 0, 0, 0, 0.0f);
            func_L01_005AB318(moby, moby->heading);
        }
        if (!func_L01_004BDA50(moby)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    moby_motion_update(moby);
    func_L01_0059B948(moby, vars->look, 2, 1, func_L01_004BDD90(moby)->index);
}
