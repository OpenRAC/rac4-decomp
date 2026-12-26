/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct RoamingCreatureVars RoamingCreatureVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x68 - 0x21];
    u8 kind;
    u8 pad69[0xAC - 0x69];
    RoamingCreatureVars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 flags;
    u8 padBF[0xF0 - 0xBF];
    vu0_q rotation;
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

struct RoamingCreatureVars {
    u8 pad000[0x50];
    vu0_q aim;
    Moby *target;
    u8 pad064[0x80 - 0x64];
    s32 area;
    u8 pad084[0x123 - 0x84];
    u8 action;
    u8 pad124[0x140 - 0x124];
    Moby *f140;
    u8 pad144[0x38F - 0x144];
    u8 f38F;
    u8 pad390[0x3E0 - 0x390];
    u8 f3E0[0x3C];
    u16 nav_link_id;
    u8 pad41E[0x470 - 0x41E];
    s32 f470;
    u8 pad474[0x484 - 0x474];
    u8 parts[6];
    u8 pad48A[0x490 - 0x48A];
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
    u8 f4B8;
    u8 pad4B9[7];
    vu0_q home;
    vu0_q goal;
    vu0_q look;
};

typedef struct {
    u8 pad00[0x30];
} Area;

typedef struct {
    u8 pad00[0x20];
    Area areas[1];
} Areas;

extern s32 npc_init(Moby *);
extern s32 npc_update_target(Moby *);
extern s32 npc_wait_state_handler(Moby *, s32);
extern s32 func_L01_0043A9A0(Moby *);
extern void npc_try_wake(Moby *, u8);
extern s32 npc_update_motion_and_fade(Moby *);
extern void npc_activate(Moby *);
extern void npc_despawn(Moby *);
extern s32 npc_attack_state_handler(Moby *, s32);
extern s32 roaming_attacker_jump_event(Moby *, s32);
extern s32 npc_jump_state_handler(Moby *, s32);
extern u8 moby_get_jump_state(Moby *);
extern u8 moby_get_action(Moby *);
extern s32 rand_int(s32, s32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern f32 collision_ground_height(vu0_q, s32, Moby *, f32, f32);
extern void moby_walk_to(Moby *, vu0_q, f32);
extern Motion *moby_get_motion_vars(Moby *);
extern s32 timer_tick(s32 *);
extern s32 moby_start_action(Moby *, s32, s32 (*)(Moby *, s32), s32, s32, s32, f32);
extern s32 moby_mover_hold_position(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern s32 func_L01_005B4EB0(Moby *, Moby *);
extern s32 moby_try_circle_point(Moby *, vu0_q, f32, f32);
extern s32 func_00510CA8(Moby *);
extern Guber *moby_get_guber(Moby *);
extern s32 nav_link_get_spline_index(u16);
extern f32 path_find_best_point_by_id(vu0_q *, vu0_q *, void *, s32, f32, s32);
extern s32 moby_follow_spline_by_index(Moby *, s32, f32);
extern f32 rand_range(f32, f32);
extern s32 area_contains_point(vu0_q, s32);
extern void cuboid_group_pick_point(void *, void *, void *);
extern void spawn_effect_class_dispatch(void *, Moby *, vu0_q *, vu0_q *, s32, s32, s32);
extern void func_L01_0055B180(Moby *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32, u32, u32);
extern s32 moby_set_far_drawing(void *, f32, f32, f32);

extern u32 guber_uid_type_shift;
extern u32 guber_uid_type_mask;
extern s32 D_00222B20;
extern Areas *level_areas;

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
    Guber *object = moby_get_guber(moby);
    Guber *player = 0;

    if (object != 0) {
        player = ((object->id & guber_uid_type_mask) >> guber_uid_type_shift) == 0 ? object : 0;
    }
    return player;
}

/* The distance between two points, seen from above. */
static __inline__ f32 distance_xy(vu0_q b, vu0_q a) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* Picks a goal round the place where the object started, on the ground. */
static __inline__ void pick_goal(Moby *moby, RoamingCreatureVars *vars) {
    f32 height;

    vector_random_speed(&vars->goal, -vars->roam, vars->roam);
    vars->goal = vu0_add_xyz(vars->goal, vars->home);
    height = collision_ground_height(vars->goal, 0, moby, 0.5f, 32.0f);
    vars->goal = vu0_set_z(vars->goal, vu0_float_x(height));
}

/* Whether the goal is within the reach of the object, seen from above. */
static __inline__ s32 is_there(Moby *moby, RoamingCreatureVars *vars) {
    vu0_q saved[1], sum;

    sum = vu0_sum_xy(vu0_square(vu0_sub_xyz(moby->position, vars->goal)));
    saved[0] = sum;
    return vu0_read_x(sum) < vars->near * vars->near;
}

/* How far what the object aims at is above or below it. */
static __inline__ f32 height_to_aim(Moby *moby, RoamingCreatureVars *vars) {
    return __builtin_fabsf(vu0_lane_z(vars->aim) - vu0_lane_z(moby->position));
}

/* Update of another creature: roams round its home, follows and strikes its target, and shows its hurt and its end. */
void roaming_attacker_update(Moby *moby) {
    RoamingCreatureVars *vars = moby->vars;
    s32 look = 1;
    s32 i;

    npc_init(moby);
    npc_update_target(moby);
    switch (moby->state) {
    case 1:
        if ((u8)(vars->f4B8 - 1) < 0xFE) {
            break;
        }
    case 11:
        if (moby_get_jump_state(moby)) {
            break;
        }
        if (state_begins(moby)) {
            vars->rest = rand_int(15, 60);
            vars->wait = rand_int(120, 360);
            pick_goal(moby, vars);
        }
        if (moby->state == 1 && npc_wait_state_handler(moby, 1)) {
            break;
        }
        if (vars->action == 0) {
            moby_walk_to(moby, vars->goal, vars->turn * 0.0166666675f);
            if (((moby_get_motion_vars(moby)->flags & 4) && moby_get_motion_vars(moby)->fDC == 0.0f && moby_get_motion_vars(moby)->fD8 == 0.0f)
                || timer_tick(&vars->wait)) {
                moby_start_action(moby, rand_int(1, 3), 0, 0, 0, 0, 0.0f);
                pick_goal(moby, vars);
                vars->wait = rand_int(120, 360);
            }
        } else if (vars->action != 11) {
            moby_mover_hold_position(moby);
        }
        timer_tick(&vars->rest);
        break;
    case 2:
        if (moby_get_jump_state(moby)) {
            break;
        }
        if (state_begins(moby)) {
            vars->rest = rand_int(0, 30);
            vars->walk = rand_int(100, 400);
            vars->wait = rand_int(2, 5) * 60.0f;
        }
        if (vars->action == 0 && vars->wait == 0) {
            moby_start_action(moby, rand_int(1, 3), 0, 0, 0, 0, 0.0f);
            vars->wait = rand_int(2, 5) * 60.0f;
        }
        if (vars->action == 0 && vars->walk == 0) {
            moby_set_state(moby, 1, -1);
        }
        if (vars->action != 11) {
            moby_mover_hold_position(moby);
        }
        timer_tick(&vars->rest);
        timer_tick(&vars->walk);
        timer_tick(&vars->wait);
        npc_wait_state_handler(moby, 1);
        break;
    case 3:
        if (moby_get_jump_state(moby)) {
            break;
        }
        look = 0;
        if (state_begins(moby)) {
            vars->walk = rand_int(100, 400);
            if (moby->kind != 3 && rand_range(0.0f, 1.0f) > 0.5f) {
                moby_start_action(moby, 7, 0, 0, 0, 0, 0.0f);
            }
        }
        if (vars->action == 0) {
            if (!npc_wait_state_handler(moby, 0)) {
                vars->walk = rand_int(100, 400);
            }
            if (vars->target != 0) {
                func_L01_005B4EB0(moby, vars->target);
            }
            if (distance_xy(vars->look, moby->position) < 20.0f) {
                moby_try_circle_point(moby, vars->look, vars->lead * 0.0174532924f, vars->turn * 0.0166666675f);
            } else {
                moby_walk_to(moby, vars->look, vars->turn * 0.0166666675f);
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
                    moby_start_action(moby, 4, npc_attack_state_handler, 0, 0, 0, 0.0f);
                } else {
                    s32 close = 0;

                    if (distance_xy(vars->aim, moby->position) < 1.75f && height_to_aim(moby, vars) < 4.0f) {
                        close = 1;
                    }
                    if ((u8)close) {
                        moby_start_action(moby, 4, npc_attack_state_handler, 0, 0, 0, 0.0f);
                    }
                }
            }
        } else if (vars->action != 6 && vars->action != 11 && vars->action != 4) {
            moby_mover_hold_position(moby);
        }
        break;
    case 4:
        if (moby_get_jump_state(moby)) {
            break;
        }
        look = 0;
        if (state_begins(moby)) {
            path_find_best_point_by_id(&vars->goal, &moby->position, vars->f3E0, nav_link_get_spline_index(vars->nav_link_id), 0.0f, 0);
        }
        if (moby_get_action(moby) != 11) {
            moby_walk_to(moby, vars->goal, vars->turn * 0.0166666675f);
            if ((moby_get_motion_vars(moby)->flags & 4) || (moby_get_motion_vars(moby)->flags & 0x200)) {
                moby_start_action(moby, 11, roaming_attacker_jump_event, 0, 0, 0, 0.0f);
            }
        }
        break;
    case 5:
        if (moby_get_jump_state(moby)) {
            break;
        }
        if (moby_get_action(moby) != 11) {
            path_find_best_point_by_id(&vars->goal, &moby->position, vars->f3E0, nav_link_get_spline_index(vars->nav_link_id), 0.0f, 0);
            moby_start_action(moby, 11, npc_jump_state_handler, 0, 0, 0, 0.0f);
        }
        break;
    case 6:
        if (moby_get_jump_state(moby)) {
            break;
        }
        look = 0;
        if (moby_follow_spline_by_index(moby, vars->f470, vars->turn * 0.0166666675f)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 7:
        if (moby_get_jump_state(moby)) {
            break;
        }
        look = 0;
        for (i = 0; i < 6; i++) {
            if (vars->parts[i] == 10 && !area_contains_point(vars->goal, vars->area)) {
                cuboid_group_pick_point(&level_areas->areas[vars->area], &vars->goal, 0);
            }
        }
        moby_walk_to(moby, vars->goal, vars->turn * 0.0166666675f);
        if ((u8)is_there(moby, vars)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 8:
        if (state_begins(moby)) {
            vars->wait = rand_int(0, 90);
        }
        look = 0;
        if (timer_tick(&vars->wait)) {
            npc_activate(moby);
            spawn_effect_class_dispatch(&D_00222B20, moby, &moby->position, &moby->rotation, 0, 0, 0);
            vars->f4B0 = 60;
            vars->f38F = 1;
        }
        break;
    case 9:
        if (state_begins(moby)) {
            vars->wait = rand_int(30, 60);
        }
        moby_mover_hold_position(moby);
        if (timer_tick(&vars->wait)) {
            func_L01_0055B180(moby, &moby->position, &moby->rotation, 1, 2, 3, 45, 45, 0xFF8040, 0x8F1010);
        }
        break;
    case 10:
        if (state_begins(moby)) {
            npc_despawn(moby);
        }
        break;
    case 12:
    case 13:
        break;
    }
    func_L01_0043A9A0(moby);
    npc_try_wake(moby, look);
    npc_update_motion_and_fade(moby);
    moby_set_far_drawing(moby, 32.0f, -1.0f, 0.0f);
}
