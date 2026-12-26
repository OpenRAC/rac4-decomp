/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_10.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10C];
    f32 speed;
    u8 pad110[0x24];
    f32 floor_height;
    u8 pad138[0x1D8];
    vu0_q alert_settings;
    Moby *assigned_target;
    u8 pad324[0x20];
    f32 f344;
    f32 f348;
    u8 pad34C[0xE4];
    vu0_q goal;
    Moby *target;
} PathShipVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 group_index;
    u8 pad22[0x47];
    u8 state_type;
    u8 pad6A[0x42];
    PathShipVars *pvars;
    u8 padB0[0xC];
    s16 class_id;
    u8 fBE;
    u8 padBF[0x41];
};

extern Moby *moby_array;
extern s32 moby_group_max;
extern s16 *moby_group_lists[];

extern void func_00474368(Moby *, s32, s32);
extern s32 moby_start_action_pal(Moby *, s32, s32, s32, s32, s32, f32);
extern s32 moby_get_action_pal(Moby *);
extern void moby_motion_update(Moby *);
extern void moby_motion_set_speed_params(Moby *, f32, f32, f32, f32, f32, f32, f32);
extern void moby_motion_set_turn_rates(Moby *, f32, f32, f32);
extern void moby_compute_anim_time_level(Moby *, s32, s32);
extern s32 func_L01_005A72B8(Moby *, vu0_q *);
extern void moby_move_toward_point(Moby *, vu0_q, f32);
extern void moby_turn_toward_point(Moby *, vu0_q);
extern s32 moby_set_anim_mask_bit(Moby *, s32, s32);
extern void path_ship_init_l10(Moby *);
extern Moby *path_ship_get_target_l10(Moby *);
extern void ship_start_path_if_requested(Moby *, s32);
extern void path_ship_reset_l10(Moby *, s32);
extern void path_ship_hit_update_l10(Moby *);
extern void path_ship_update_goal_l10(Moby *);
extern void ship_flames_tick(Moby *, PathShipVars *);
extern Moby *path_ship_find_ahead_l10(Moby *, f32);

/* True the first time it is asked in a state. */
static __inline__ s32 entered(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* The square of the distance of two points in xy. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sub_xyz(a, b);

    sum = vu0_mul(sum, sum);
    sum = vu0_sum_xy(sum);
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* How much of a speed is added at a distance: all of it close by, nothing at the limit. */
static __inline__ f32 nearness(f32 square, f32 limit) {
    return 1.0f - sqrt_asm(square / limit);
}

/* True while an object is under a height above its floor. */
static __inline__ s32 sunk(Moby *moby, f32 floor) {
    return vec_z(moby->position) - 0.5f < floor;
}

/* Takes the target of the closest leader of the object's group. */
static __inline__ void follow(Moby *moby, PathShipVars *vars) {
    f32 best = 1600.0f;
    s16 *p;

    for (p = moby_group_lists[moby->group_index];
         moby->group_index != 0xFF && moby->group_index <= moby_group_max && p != 0 && (p[-1] >= 0 || p == moby_group_lists[moby->group_index]);
         p++) {
        Moby *other = &moby_array[*p & 0x7FFF];

        if (other == 0) {
            break;
        }
        if (other->state == 0xFE) {
            continue;
        }
        if (other->state == 0xFD) {
            continue;
        }
        if (other->class_id == 0x209A && other->state_type != 0 && other != moby) {
            f32 square = distance2(moby->position, other->position);

            if (square < best) {
                PathShipVars *theirs = other->pvars;

                if (other->state_type == 2 && theirs->assigned_target != 0) {
                    vars->target = theirs->assigned_target;
                    best = square;
                }
            }
        }
    }
}

/* Update of a flying enemy: picks a target alone or with its group, flies to it, attacks and stays above its floor. */
void path_ship_update_l10(Moby *moby) {
    PathShipVars *vars = moby->pvars;
    s32 i;

    if (vars == 0) {
        return;
    }
    if (moby->state == 0) {
        path_ship_init_l10(moby);
        return;
    }
    if (moby->state_type == 2) {
        vars->f344 = 40.0f;
    } else {
        vars->f344 = 20.0f;
    }
    vars->f348 = 100.0f;
    if (moby->state != 1) {
        path_ship_hit_update_l10(moby);
    }
    vars->target = 0;
    switch (moby->state_type) {
    case 1:
        if (func_L01_005A72B8(moby, &vars->alert_settings)) {
            vars->target = vars->assigned_target;
        } else {
            follow(moby, vars);
        }
        if (vars->target != 0) {
            func_00474368(moby, 3, 2);
        }
        break;
    case 2:
        if (vars->assigned_target != 0) {
            vars->target = vars->assigned_target;
        } else {
            follow(moby, vars);
        }
        if (vars->target == 0) {
            func_00474368(moby, 2, 1);
        }
        break;
    }
    switch (moby->state) {
    case 2: {
        f32 speed;
        Moby *target;

        if (entered(moby)) {
            moby_set_anim_mask_bit(moby, 1, 1);
        }
        speed = 15.0f;
        target = path_ship_find_ahead_l10(moby, 1600.0f);
        if (target != 0) {
            f32 square;

            speed = target->pvars->speed;
            square = distance2(moby->position, target->position);
            if (square < 1600.0f) {
                speed += nearness(square, 1600.0f) * 40.0f;
            }
        }
        for (i = 0; i >= 0; i--) {
            path_ship_update_goal_l10(moby);
            moby_move_toward_point(moby, vars->goal, speed * 0.020000001f);
        }
        if (path_ship_get_target_l10(moby) != 0) {
            func_00474368(moby, 3, -1);
            moby_start_action_pal(moby, 1, 0, 0, 0, 0, 20.0f);
        }
        break;
    }
    case 3: {
        f32 heading;

        if (entered(moby)) {
            moby_motion_set_turn_rates(moby, 0.041887905f, 0.041887905f, 3.4906588f);
            moby_motion_set_speed_params(moby, 0.040000003f, 0.040000003f, 0.14000002f, 0.14000002f, 0.080000006f, 0.080000006f, 1000.0f);
            moby_set_anim_mask_bit(moby, 1, 1);
        }
        heading = ((f32 *)&vars->goal)[3];
        if (path_ship_get_target_l10(moby) == 0) {
            func_00474368(moby, 2, -1);
        } else {
            vars->goal = path_ship_get_target_l10(moby)->position;
            if (moby_get_action_pal(moby) == 0) {
                func_00474368(moby, 4, -1);
            }
        }
        for (i = 0; i >= 0; i--) {
            moby_turn_toward_point(moby, vars->goal);
        }
        vars->goal = vu0_set_w(vars->goal, vu0_w_float(heading));
        break;
    }
    case 4: {
        f32 speed;
        Moby *target;

        speed = 15.0f;
        if (path_ship_get_target_l10(moby) == 0) {
            func_00474368(moby, 2, -1);
        } else {
            f32 square = distance2(moby->position, path_ship_get_target_l10(moby)->position);

            if (square < 1600.0f) {
                speed = nearness(square, 1600.0f) * 35.0f + speed;
            }
        }
        target = path_ship_find_ahead_l10(moby, 1600.0f);
        if (target != 0) {
            f32 square;

            speed = target->pvars->speed;
            square = distance2(moby->position, target->position);
            if (square < 1600.0f) {
                speed += nearness(square, 1600.0f) * 40.0f;
            }
        }
        for (i = 0; i >= 0; i--) {
            path_ship_update_goal_l10(moby);
            moby_move_toward_point(moby, vars->goal, speed * 0.020000001f);
        }
        break;
    }
    case 5:
        path_ship_reset_l10(moby, 0);
        break;
    }
    if (moby->state != 1) {
        moby_motion_update(moby);
        if ((u8)sunk(moby, vars->floor_height)) {
            moby->position = vu0_set_z(moby->position, vu0_float_x(vars->floor_height + 0.5f));
        }
        moby_compute_anim_time_level(moby, 0x11, -1);
        ship_flames_tick(moby, vars);
    }
    ship_start_path_if_requested(moby, 1);
}
