/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[8];
    f32 f8;
} Reach;

typedef struct {
    u8 pad000[0x2B0];
    s32 f2B0;
    u8 pad2B4[0x324 - 0x2B4];
    Reach *f324;
} Ride;

typedef struct {
    u32 handle;
    u8 pad0004[0x2EF4 - 4];
    Ride *f2EF4;
} Entry;

typedef struct {
    u8 pad000[0x50];
    vu0_q f50;
    u32 f60;
    u8 pad064[0x123 - 0x64];
    u8 f123;
    u8 pad124[0x140 - 0x124];
    s32 f140;
    u8 pad144[0x3E0 - 0x144];
    u8 f3E0[0x41C - 0x3E0];
    u16 f41C;
    u8 pad41E[0x470 - 0x41E];
    s32 f470;
    u8 pad474[0x490 - 0x474];
    f32 f490;
    f32 f494;
    f32 f498;
    f32 f49C;
    s32 f4A0;
    s32 f4A4;
    s32 f4A8;
    s32 f4AC;
    s32 f4B0;
    f32 f4B4;
    u8 pad4B8[8];
    vu0_q f4C0;
    vu0_q f4D0;
    vu0_q f4E0;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 entered;
} Moby;

typedef struct {
    s32 f0;
    s32 flags;
    u8 pad08[0xD8 - 8];
    f32 fD8;
    f32 fDC;
} Motion;

extern u32 guber_uid_type_mask;
extern s32 guber_uid_type_shift;

extern s32 timer_tick_pal(s32 *);
extern s32 rand_int_pal(s32, s32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, Moby *, f32, f32);
extern Motion *moby_get_motion_vars_pal(Moby *);
extern void moby_walk_to_pal(Moby *, vu0_q, f32);
extern void moby_mover_hold_position(Moby *);
extern s32 moby_start_action_pal(Moby *, s32, void *, s32, s32, s32, f32);
extern s32 moby_get_action_pal(Moby *);
extern s32 moby_get_jump_state_pal(Moby *);
extern s32 func_00511D80(u32);
extern Entry *moby_get_guber(u32);
extern s32 creature_23ff_init(Moby *);
extern void creature_23ff_die_and_release(Moby *);
extern void creature_23ff_activate(Moby *);
extern s32 creature_23ff_update_targeting(Moby *);
extern s32 creature_23ff_update_motion(Moby *);
extern void func_L01_00493388(Moby *, s32);
extern void func_L01_00493410(Moby *);
extern s32 func_L01_004934B0(Moby *, s32);
extern void creature_23ff_melee_action(void);
extern void creature_23ff_jump_action(void);
extern void combat_bot_jump_action(void);
extern void creature_23ff_spawn_sparks(void);
extern void moby_try_circle_point(Moby *, vu0_q, f32, f32);
extern s32 moby_follow_spline_by_index(Moby *, s32, f32);
extern s32 func_L01_005B93B8(Moby *, u32);
extern s32 func_L01_005C1050(u16);
extern void path_find_best_point_by_id(vu0_q *, vu0_q *, void *, s32, f32, s32);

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

/* The object of a handle, or null when the handle is of another pool. */
static __inline__ Entry *find(u32 handle) {
    Entry *entry = moby_get_guber(handle);

    if (entry == NULL) {
        return NULL;
    }
    if ((entry->handle & guber_uid_type_mask) >> guber_uid_type_shift) {
        entry = NULL;
    }
    return entry;
}

/* Picks a point on the ground round the home of the object. */
static __inline__ void pick_goal(Moby *moby, Vars *vars) {
    f32 ground;

    vector_random_speed_pal(&vars->f4D0, -vars->f490, vars->f490);
    vars->f4D0 = vu0_add_xyz(vars->f4D0, vars->f4C0);
    ground = collision_ground_height(vars->f4D0, 0, moby, 0.5f, 32.0f);
    vars->f4D0 = vu0_set_z(vars->f4D0, vu0_float_x(ground));
}

static __inline__ f32 rise(Moby *moby, Vars *vars) {
    return fabs_asm(vu0_lane_z(vars->f50) - vu0_lane_z(moby->position));
}

/* Runs the state of a walking enemy: it wanders round its home, waits, follows its target and attacks when near. */
void creature_23ff_update(Moby *moby) {
    Vars *vars = moby->vars;
    s32 shown = 1;
    s32 arrived;

    creature_23ff_init(moby);
    creature_23ff_update_targeting(moby);
    switch (moby->state) {
    case 1:
    case 11:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        if (is_first(moby)) {
            vars->f4A8 = frames(rand_int_pal(15, 60));
            vars->f4A4 = frames(rand_int_pal(100, 300));
            pick_goal(moby, vars);
        }
        if (moby->state == 1 && func_L01_004934B0(moby, 1)) {
            break;
        }
        if (vars->f123 == 0) {
            moby_walk_to_pal(moby, vars->f4D0, vars->f4B4 * 0.020000001f);
            if (((moby_get_motion_vars_pal(moby)->flags & 4) && moby_get_motion_vars_pal(moby)->fDC == 0.0f &&
                 moby_get_motion_vars_pal(moby)->fD8 == 0.0f) ||
                timer_tick_pal(&vars->f4A4)) {
                moby_start_action_pal(moby, rand_int_pal(3, 4), NULL, 0, 0, 0, 0.0f);
                pick_goal(moby, vars);
                vars->f4A4 = frames(rand_int_pal(100, 300));
            }
        } else if (vars->f123 != 7) {
            moby_mover_hold_position(moby);
        }
        timer_tick_pal(&vars->f4A8);
        break;
    case 2:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        if (is_first(moby)) {
            vars->f4A8 = frames(rand_int_pal(0, 30));
            vars->f4A0 = frames(rand_int_pal(100, 400));
            vars->f4A4 = rand_int_pal(2, 5) * 50.0f;
        }
        if (vars->f123 == 0 && vars->f4A4 == 0) {
            moby_start_action_pal(moby, rand_int_pal(3, 4), NULL, 0, 0, 0, 0.0f);
            vars->f4A4 = rand_int_pal(2, 5) * 50.0f;
        }
        if (vars->f123 == 0 && vars->f4A0 == 0) {
            func_00474368(moby, 1, -1);
        }
        if (vars->f123 != 7) {
            moby_mover_hold_position(moby);
        }
        timer_tick_pal(&vars->f4A8);
        timer_tick_pal(&vars->f4A0);
        timer_tick_pal(&vars->f4A4);
        func_L01_004934B0(moby, 1);
        break;
    case 3:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        shown = 0;
        if (is_first(moby)) {
            vars->f4A0 = frames(rand_int_pal(100, 400));
        }
        if (vars->f123 == 0) {
            if (func_L01_004934B0(moby, 0) == 0) {
                vars->f4A0 = frames(rand_int_pal(100, 400));
            }
            if (vars->f60 != 0) {
                func_L01_005B93B8(moby, vars->f60);
            }
            if (flat_distance(moby->position, vars->f4E0) < 20.0f) {
                moby_try_circle_point(moby, vars->f4E0, vars->f494 * 0.017453292f, vars->f4B4 * 0.020000001f);
            } else {
                moby_walk_to_pal(moby, vars->f4E0, vars->f4B4 * 0.020000001f);
            }
            if (vars->f60 != 0) {
                if (func_00511D80(vars->f60) && find(vars->f60)->f2EF4 && find(vars->f60)->f2EF4->f324) {
                    if (vars->f140 != find(vars->f60)->f2EF4->f2B0) {
                        s32 near = 0;

                        if (flat_distance(moby->position, vars->f50) < find(vars->f60)->f2EF4->f324->f8 &&
                            rise(moby, vars) < 4.0f) {
                            near = 1;
                        }
                        if (!(u8)near) {
                            break;
                        }
                    }
                    moby_start_action_pal(moby, 5, creature_23ff_melee_action, 0, 0, 0, 13.0f);
                } else {
                    s32 near = 0;

                    if (flat_distance(moby->position, vars->f50) < 1.75f &&
                        rise(moby, vars) < 4.0f) {
                        near = 1;
                    }
                    if ((u8)near) {
                        moby_start_action_pal(moby, 5, creature_23ff_melee_action, 0, 0, 0, 13.0f);
                    }
                }
            }
        } else if (vars->f123 != 7 && vars->f123 != 5) {
            moby_mover_hold_position(moby);
        }
        break;
    case 4:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        shown = 0;
        if (is_first(moby)) {
            path_find_best_point_by_id(&vars->f4D0, &moby->position, vars->f3E0, func_L01_005C1050(vars->f41C), 0.0f, 0);
        }
        if (moby_get_action_pal(moby) == 7) {
            break;
        }
        moby_walk_to_pal(moby, vars->f4D0, vars->f4B4 * 0.020000001f);
        if ((moby_get_motion_vars_pal(moby)->flags & 4) || (moby_get_motion_vars_pal(moby)->flags & 0x200)) {
            moby_start_action_pal(moby, 7, creature_23ff_jump_action, 0, 0, 0, 0.0f);
        }
        break;
    case 5:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        if (moby_get_action_pal(moby) == 7) {
            break;
        }
        path_find_best_point_by_id(&vars->f4D0, &moby->position, vars->f3E0, func_L01_005C1050(vars->f41C), 0.0f, 0);
        moby_start_action_pal(moby, 7, combat_bot_jump_action, 0, 0, 0, 0.0f);
        break;
    case 6:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        shown = 0;
        if (moby_follow_spline_by_index(moby, vars->f470, vars->f4B4 * 0.020000001f)) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 7:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        shown = 0;
        moby_walk_to_pal(moby, vars->f4D0, vars->f4B4 * 0.020000001f);
        arrived = flat_square(moby->position, vars->f4D0) < vars->f49C * vars->f49C;
        if ((u8)arrived) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 8:
        if (is_first(moby)) {
            vars->f4A4 = frames(rand_int_pal(15, 45));
        }
        shown = 0;
        if (vars->f4A4 >= 0) {
            if (timer_tick_pal(&vars->f4A4)) {
                creature_23ff_activate(moby);
                vars->f4B0 = 25;
                moby_start_action_pal(moby, 1, creature_23ff_spawn_sparks, 1, 0, 0, 0.0f);
                vars->f4A4 = -1;
            }
        }
        break;
    case 10:
        if (is_first(moby)) {
            creature_23ff_die_and_release(moby);
        }
        break;
    case 9:
    case 12:
    case 13:
        break;
    }
    func_L01_00493410(moby);
    func_L01_00493388(moby, shown);
    creature_23ff_update_motion(moby);
}
