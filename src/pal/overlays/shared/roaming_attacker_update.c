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
    u8 pad064[0x80 - 0x64];
    s32 path;
    u8 pad084[0x123 - 0x84];
    u8 f123;
    u8 pad124[0x140 - 0x124];
    s32 f140;
    u8 pad144[0x38F - 0x144];
    u8 f38F;
    u8 pad390[0x3E0 - 0x390];
    u8 f3E0[0x41C - 0x3E0];
    u16 f41C;
    u8 pad41E[0x470 - 0x41E];
    s32 f470;
    u8 pad474[0x484 - 0x474];
    u8 points[6];
    u8 pad48A[0x490 - 0x48A];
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
    u8 f4B8;
    u8 pad4B9[7];
    vu0_q f4C0;
    vu0_q f4D0;
    vu0_q f4E0;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x68 - 0x21];
    u8 kind;
    u8 pad69[0xAC - 0x69];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 entered;
    u8 padBF[0xF0 - 0xBF];
    vu0_q rotation;
} Moby;

typedef struct {
    u8 f00[0x30];
} Path;

typedef struct {
    u8 pad00[0x20];
    Path paths[1];
} PathList;

typedef struct {
    s32 f0;
    s32 flags;
    u8 pad08[0xD8 - 8];
    f32 fD8;
    f32 fDC;
} Motion;

extern u32 guber_uid_type_mask;
extern s32 guber_uid_type_shift;
extern PathList *level_areas_l01;
extern u8 D_221280;

extern s32 timer_tick_pal(s32 *);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, Moby *, f32, f32);
extern Motion *moby_get_motion_vars_pal(Moby *);
extern s32 area_contains_point(vu0_q, s32);
extern void moby_walk_to_pal(Moby *, vu0_q, f32);
extern void moby_mover_hold_position(Moby *);
extern s32 moby_start_action_pal(Moby *, s32, void *, s32, s32, s32, f32);
extern s32 moby_get_action_pal(Moby *);
extern s32 moby_get_jump_state_pal(Moby *);
extern s32 func_00511D80(u32);
extern Entry *moby_get_guber(u32);
extern s32 npc_init(Moby *);
extern void npc_despawn(Moby *);
extern void npc_activate(Moby *);
extern s32 npc_update_target(Moby *);
extern s32 npc_update_motion_and_fade(Moby *);
extern void npc_try_wake(Moby *, s32);
extern void func_L01_0043B970(Moby *);
extern s32 npc_wait_state_handler(Moby *, s32);
extern void npc_attack_state_handler(void);
extern void roaming_attacker_jump_event(void);
extern void npc_jump_state_handler(void);
extern s32 spawn_effect_class_dispatch(void *, void *, void *, void *, s32, s32, s32);
extern void func_L01_0055DD70(Moby *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32, u32, u32);
extern void cuboid_group_pick_point(void *, vu0_q *, s32);
extern s32 moby_set_far_drawing(Moby *, f32, f32, f32);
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
void roaming_attacker_update(Moby *moby) {
    Vars *vars = moby->vars;
    s32 shown = 1;
    s32 arrived;
    s32 i;

    npc_init(moby);
    npc_update_target(moby);
    switch (moby->state) {
    case 1:
        if ((u8)(vars->f4B8 - 1) < 0xFE) {
            break;
        }
    case 11:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        if (is_first(moby)) {
            vars->f4A8 = frames(rand_int_pal(15, 60));
            vars->f4A4 = frames(rand_int_pal(100, 300));
            pick_goal(moby, vars);
        }
        if (moby->state == 1 && npc_wait_state_handler(moby, 1)) {
            break;
        }
        if (vars->f123 == 0) {
            moby_walk_to_pal(moby, vars->f4D0, vars->f4B4 * 0.020000001f);
            if (((moby_get_motion_vars_pal(moby)->flags & 4) && moby_get_motion_vars_pal(moby)->fDC == 0.0f &&
                 moby_get_motion_vars_pal(moby)->fD8 == 0.0f) ||
                timer_tick_pal(&vars->f4A4)) {
                moby_start_action_pal(moby, rand_int_pal(1, 3), NULL, 0, 0, 0, 0.0f);
                pick_goal(moby, vars);
                vars->f4A4 = frames(rand_int_pal(100, 300));
            }
        } else if (vars->f123 != 11) {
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
            moby_start_action_pal(moby, rand_int_pal(1, 3), NULL, 0, 0, 0, 0.0f);
            vars->f4A4 = rand_int_pal(2, 5) * 50.0f;
        }
        if (vars->f123 == 0 && vars->f4A0 == 0) {
            func_00474368(moby, 1, -1);
        }
        if (vars->f123 != 11) {
            moby_mover_hold_position(moby);
        }
        timer_tick_pal(&vars->f4A8);
        timer_tick_pal(&vars->f4A0);
        timer_tick_pal(&vars->f4A4);
        npc_wait_state_handler(moby, 1);
        break;
    case 3:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        shown = 0;
        if (is_first(moby)) {
            vars->f4A0 = frames(rand_int_pal(100, 400));
            if (moby->kind != 3 && rand_range_pal(0.0f, 1.0f) > 0.5f) {
                moby_start_action_pal(moby, 7, NULL, 0, 0, 0, 0.0f);
            }
        }
        if (vars->f123 == 0) {
            if (npc_wait_state_handler(moby, 0) == 0) {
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
                    moby_start_action_pal(moby, 4, npc_attack_state_handler, 0, 0, 0, 0.0f);
                } else {
                    s32 near = 0;

                    if (flat_distance(moby->position, vars->f50) < 1.75f &&
                        rise(moby, vars) < 4.0f) {
                        near = 1;
                    }
                    if ((u8)near) {
                        moby_start_action_pal(moby, 4, npc_attack_state_handler, 0, 0, 0, 0.0f);
                    }
                }
            }
        } else if (vars->f123 != 6 && vars->f123 != 11 && vars->f123 != 4) {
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
        if (moby_get_action_pal(moby) == 11) {
            break;
        }
        moby_walk_to_pal(moby, vars->f4D0, vars->f4B4 * 0.020000001f);
        if ((moby_get_motion_vars_pal(moby)->flags & 4) || (moby_get_motion_vars_pal(moby)->flags & 0x200)) {
            moby_start_action_pal(moby, 11, roaming_attacker_jump_event, 0, 0, 0, 0.0f);
        }
        break;
    case 5:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        if (moby_get_action_pal(moby) == 11) {
            break;
        }
        path_find_best_point_by_id(&vars->f4D0, &moby->position, vars->f3E0, func_L01_005C1050(vars->f41C), 0.0f, 0);
        moby_start_action_pal(moby, 11, npc_jump_state_handler, 0, 0, 0, 0.0f);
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
        for (i = 0; i < 6; i++) {
            if (vars->points[i] == 10 && area_contains_point(vars->f4D0, vars->path) == 0) {
                cuboid_group_pick_point(&level_areas_l01->paths[vars->path], &vars->f4D0, 0);
            }
        }
        moby_walk_to_pal(moby, vars->f4D0, vars->f4B4 * 0.020000001f);
        arrived = flat_square(moby->position, vars->f4D0) < vars->f49C * vars->f49C;
        if ((u8)arrived) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 8:
        if (is_first(moby)) {
            vars->f4A4 = frames(rand_int_pal(0, 90));
        }
        shown = 0;
        if (timer_tick_pal(&vars->f4A4)) {
            npc_activate(moby);
            spawn_effect_class_dispatch(&D_221280, moby, &moby->position, &moby->rotation, 0, 0, 0);
            vars->f4B0 = 50;
            vars->f38F = 1;
        }
        break;
    case 9:
        if (is_first(moby)) {
            vars->f4A4 = frames(rand_int_pal(30, 60));
        }
        moby_mover_hold_position(moby);
        if (timer_tick_pal(&vars->f4A4)) {
            func_L01_0055DD70(moby, &moby->position, &moby->rotation, 1, 2, 3, 37, 37, 0xFF8040, 0x8F1010);
        }
        break;
    case 10:
        if (is_first(moby)) {
            npc_despawn(moby);
        }
        break;
    case 12:
    case 13:
        break;
    }
    func_L01_0043B970(moby);
    npc_try_wake(moby, shown);
    npc_update_motion_and_fade(moby);
    moby_set_far_drawing(moby, 32.0f, -1.0f, 0.0f);
}
