/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Vars Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 flags;
} Moby;

typedef struct {
    u8 pad00[8];
    f32 reach;
} Seat;

typedef struct {
    u8 pad000[0x2B0];
    Moby *moby;
    u8 pad2B4[0x324 - 0x2B4];
    Seat *seat;
} Vehicle;

typedef struct {
    u32 id;
    u8 pad0004[0x2EF4 - 4];
    Vehicle *vehicle;
} Guber;

typedef struct {
    u8 pad00[4];
    s32 flags;
    u8 pad08[0xD8 - 8];
    f32 fD8;
    f32 fDC;
} Motion;

struct Vars {
    u8 pad000[0x50];
    vu0_q aim;
    Moby *target;
    u8 pad064[0x123 - 0x64];
    u8 action;
    u8 pad124[0x140 - 0x124];
    Moby *f140;
    u8 pad144[0x3E0 - 0x144];
    u8 f3E0[0x3C];
    u16 sound;
    u8 pad41E[0x470 - 0x41E];
    s32 f470;
    u8 pad474[0x490 - 0x474];
    f32 roam;
    f32 lead;
    u8 pad498[4];
    f32 near;
    s32 walk;
    s32 wait;
    s32 rest;
    u8 pad4AC[4];
    s32 f4B0;
    f32 turn;
    u8 pad4B8[8];
    vu0_q home;
    vu0_q goal;
    vu0_q look;
};

extern s32 func_L01_00491520(Moby *);
extern s32 func_L01_00491998(Moby *);
extern s32 func_L01_00491CB8(Moby *, s32);
extern s32 func_L01_00491C18(Moby *);
extern void func_L01_00491B90(Moby *, u8);
extern s32 func_L01_00491A88(Moby *);
extern void func_L01_004918C8(Moby *);
extern void func_L01_00491810(Moby *);
extern s32 func_L01_00491DB8(Moby *, s32);
extern s32 func_L01_00492028(Moby *, s32);
extern s32 func_L01_004920D0(Moby *, s32);
extern s32 func_L01_00492260(Moby *, s32);
extern u8 func_00483368(Moby *);
extern u8 moby_get_action(Moby *);
extern s32 rand_int(s32, s32);
extern void func_00472798(vu0_q *, f32, f32);
extern f32 collision_ground_height(vu0_q, s32, Moby *, f32, f32);
extern void func_00480EC8(Moby *, vu0_q, f32);
extern Motion *func_004765F0(Moby *);
extern s32 timer_tick(s32 *);
extern s32 moby_start_action(Moby *, s32, s32 (*)(Moby *, s32), s32, s32, s32, f32);
extern s32 func_00480F40(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern s32 func_L01_005B4EB0(Moby *, Moby *);
extern s32 func_L01_005AB0C0(Moby *, vu0_q, f32, f32);
extern s32 func_00510CA8(Moby *);
extern Guber *func_005112C8(Moby *);
extern s32 func_0048EB48(u16);
extern f32 path_find_best_point_by_id(vu0_q *, vu0_q *, void *, s32, f32, s32);
extern s32 func_L01_005AB670(Moby *, s32, f32);

extern u32 D_00220620;
extern u32 D_00220628;

/* 1 the first time it is asked in a state. */
static __inline__ s32 state_begins(Moby *moby) {
    if ((moby->flags ^ 1) & 1) {
        moby->flags |= 1;
        return 1;
    }
    return 0;
}

/* The player that an object belongs to, 0 for none. */
static __inline__ Guber *player_of(Moby *moby) {
    Guber *object = func_005112C8(moby);
    Guber *player = 0;

    if (object != 0) {
        player = ((object->id & D_00220628) >> D_00220620) == 0 ? object : 0;
    }
    return player;
}

/* The distance between two points, seen from above. */
static __inline__ f32 distance_xy(vu0_q b, vu0_q a) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* Picks a goal round the place where the object started, on the ground. */
static __inline__ void pick_goal(Moby *moby, Vars *vars) {
    f32 height;

    func_00472798(&vars->goal, -vars->roam, vars->roam);
    vars->goal = vu0_add_xyz(vars->goal, vars->home);
    height = collision_ground_height(vars->goal, 0, moby, 0.5f, 32.0f);
    vars->goal = vu0_set_z(vars->goal, vu0_float_x(height));
}

/* Whether the goal is within the reach of the object, seen from above. */
static __inline__ s32 is_there(Moby *moby, Vars *vars) {
    vu0_q saved[1], sum;

    sum = vu0_sum_xy(vu0_square(vu0_sub_xyz(moby->position, vars->goal)));
    saved[0] = sum;
    return vu0_read_x(sum) < vars->near * vars->near;
}

/* How far what the object aims at is above or below it. */
static __inline__ f32 height_to_aim(Moby *moby, Vars *vars) {
    return __builtin_fabsf(vu0_lane_z(vars->aim) - vu0_lane_z(moby->position));
}

/* Update of a creature: roams round its home, follows and strikes its target, and shows its hurt and its end. */
void func_L01_00490A48(Moby *moby) {
    Vars *vars = moby->vars;
    s32 look = 1;

    func_L01_00491520(moby);
    func_L01_00491998(moby);
    switch (moby->state) {
    case 1:
    case 11:
        if (func_00483368(moby)) {
            break;
        }
        if (state_begins(moby)) {
            vars->rest = rand_int(15, 60);
            vars->wait = rand_int(120, 360);
            pick_goal(moby, vars);
        }
        if (moby->state == 1 && func_L01_00491CB8(moby, 1)) {
            break;
        }
        if (vars->action == 0) {
            func_00480EC8(moby, vars->goal, vars->turn * 0.0166666675f);
            if (((func_004765F0(moby)->flags & 4) && func_004765F0(moby)->fDC == 0.0f && func_004765F0(moby)->fD8 == 0.0f)
                || timer_tick(&vars->wait)) {
                moby_start_action(moby, rand_int(3, 4), 0, 0, 0, 0, 0.0f);
                pick_goal(moby, vars);
                vars->wait = rand_int(120, 360);
            }
        } else if (vars->action != 7) {
            func_00480F40(moby);
        }
        timer_tick(&vars->rest);
        break;
    case 2:
        if (func_00483368(moby)) {
            break;
        }
        if (state_begins(moby)) {
            vars->rest = rand_int(0, 30);
            vars->walk = rand_int(100, 400);
            vars->wait = rand_int(2, 5) * 60.0f;
        }
        if (vars->action == 0 && vars->wait == 0) {
            moby_start_action(moby, rand_int(3, 4), 0, 0, 0, 0, 0.0f);
            vars->wait = rand_int(2, 5) * 60.0f;
        }
        if (vars->action == 0 && vars->walk == 0) {
            moby_set_state(moby, 1, -1);
        }
        if (vars->action != 7) {
            func_00480F40(moby);
        }
        timer_tick(&vars->rest);
        timer_tick(&vars->walk);
        timer_tick(&vars->wait);
        func_L01_00491CB8(moby, 1);
        break;
    case 3:
        if (func_00483368(moby)) {
            break;
        }
        look = 0;
        if (state_begins(moby)) {
            vars->walk = rand_int(100, 400);
        }
        if (vars->action == 0) {
            if (!func_L01_00491CB8(moby, 0)) {
                vars->walk = rand_int(100, 400);
            }
            if (vars->target != 0) {
                func_L01_005B4EB0(moby, vars->target);
            }
            if (distance_xy(vars->look, moby->position) < 20.0f) {
                func_L01_005AB0C0(moby, vars->look, vars->lead * 0.0174532924f, vars->turn * 0.0166666675f);
            } else {
                func_00480EC8(moby, vars->look, vars->turn * 0.0166666675f);
            }
            if (vars->target != 0) {
                if (func_00510CA8(vars->target) && player_of(vars->target)->vehicle != 0
                    && player_of(vars->target)->vehicle->seat != 0) {
                    if (vars->f140 != player_of(vars->target)->vehicle->moby) {
                        s32 close = 0;

                        if (distance_xy(vars->aim, moby->position) < player_of(vars->target)->vehicle->seat->reach
                            && height_to_aim(moby, vars) < 4.0f) {
                            close = 1;
                        }
                        if (!(u8)close) {
                            break;
                        }
                    }
                    moby_start_action(moby, 5, func_L01_00491DB8, 0, 0, 0, 13.0f);
                } else {
                    s32 close = 0;

                    if (distance_xy(vars->aim, moby->position) < 1.75f && height_to_aim(moby, vars) < 4.0f) {
                        close = 1;
                    }
                    if ((u8)close) {
                        moby_start_action(moby, 5, func_L01_00491DB8, 0, 0, 0, 13.0f);
                    }
                }
            }
        } else if (vars->action != 7 && vars->action != 5) {
            func_00480F40(moby);
        }
        break;
    case 4:
        if (func_00483368(moby)) {
            break;
        }
        look = 0;
        if (state_begins(moby)) {
            path_find_best_point_by_id(&vars->goal, &moby->position, vars->f3E0, func_0048EB48(vars->sound), 0.0f, 0);
        }
        if (moby_get_action(moby) != 7) {
            func_00480EC8(moby, vars->goal, vars->turn * 0.0166666675f);
            if ((func_004765F0(moby)->flags & 4) || (func_004765F0(moby)->flags & 0x200)) {
                moby_start_action(moby, 7, func_L01_00492028, 0, 0, 0, 0.0f);
            }
        }
        break;
    case 5:
        if (func_00483368(moby)) {
            break;
        }
        if (moby_get_action(moby) != 7) {
            path_find_best_point_by_id(&vars->goal, &moby->position, vars->f3E0, func_0048EB48(vars->sound), 0.0f, 0);
            moby_start_action(moby, 7, func_L01_004920D0, 0, 0, 0, 0.0f);
        }
        break;
    case 6:
        if (func_00483368(moby)) {
            break;
        }
        look = 0;
        if (func_L01_005AB670(moby, vars->f470, vars->turn * 0.0166666675f)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 7:
        if (func_00483368(moby)) {
            break;
        }
        look = 0;
        func_00480EC8(moby, vars->goal, vars->turn * 0.0166666675f);
        if ((u8)is_there(moby, vars)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 8:
        if (state_begins(moby)) {
            vars->wait = rand_int(15, 45);
        }
        look = 0;
        if (vars->wait >= 0) {
            if (timer_tick(&vars->wait)) {
                func_L01_004918C8(moby);
                vars->f4B0 = 30;
                moby_start_action(moby, 1, func_L01_00492260, 1, 0, 0, 0.0f);
                vars->wait = -1;
            }
        }
        break;
    case 10:
        if (state_begins(moby)) {
            func_L01_00491810(moby);
        }
        break;
    case 9:
    case 12:
    case 13:
        break;
    }
    func_L01_00491C18(moby);
    func_L01_00491B90(moby, look);
    func_L01_00491A88(moby);
}
