/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec __attribute__((aligned(16)));

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
} Range;

typedef struct {
    s32 f0;
    s32 f4;
} Mover;

typedef struct Place {
    u8 pad0[0x10];
    vu0_q pos;
} Place;

typedef struct {
    u8 pad0[0x46C];
    s32 f46C;
    u8 pad470[0x5A0 - 0x470];
    vu0_q attack_spot;
    u8 pad5B0[0x5F4 - 0x5B0];
    Place *f5F4;
    u8 pad5F8[0x604 - 0x5F8];
    f32 f604;
    u8 pad608[0x610 - 0x608];
    s16 attack_kind;
    u8 pad612[2];
    u8 f614;
    u8 pad615[0x61D - 0x615];
    u8 f61D;
    u8 f61E;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x67 - 0x20];
    u8 state;
    u8 pad68[0xAC - 0x68];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
    u8 padBF[0xF8 - 0xBF];
    f32 yaw;
} Moby;

extern s32 D_002239D0;
extern f32 bot_attack_position_score_params[];
extern Range turret_attack_weights[];

extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 lerp_float(f32, f32, f32);
extern Mover *moby_get_motion_vars(Moby *);
extern u8 func_004887D8(Moby *, s32);
extern vu0_q vector_level_from_angle(void *, f32, f32);
extern void bot_turn_to_yaw(Moby *, f32);
extern void bot_move_to_point(Moby *, vu0_q, f32);
extern vu0_q turret_get_aim_position(Moby *);
extern Vec turret_get_aim_rotation(Moby *);
extern s32 bot_pick_attack_spot(Moby *, vu0_q);
extern s32 func_L01_0045C038(Moby *);
extern f32 bearing_distance_score(vu0_q, vu0_q, Vec, f32 *);
extern s32 tactical_map_line_is_clear(vu0_q, vu0_q *);
extern void moby_set_phase(Moby *, s32);
extern vu0_q moby_group_find_second_best_spot(Moby *, s32);
extern s32 func_L01_005B4EB0(Moby *, Place *);

/* Whether the object is new in its state. */
static inline s32 first(Moby *moby) {
    if (!(moby->fBE & 0x20)) {
        moby->fBE |= 0x20;
        return 1;
    }
    return 0;
}

/* The direction from the object to its target. */
static inline f32 heading(Moby *moby) {
    f32 x = vec_x(turret_get_aim_position(moby)) - vu0_lane_x(moby->pos);

    return math_atan2(x, vec_y(turret_get_aim_position(moby)) - vu0_lane_y(moby->pos));
}

/* The direction from the target to the object. */
static inline f32 heading_away(Moby *moby) {
    f32 x = vu0_lane_x(moby->pos) - vec_x(turret_get_aim_position(moby));

    return math_atan2(x, vu0_lane_y(moby->pos) - vec_y(turret_get_aim_position(moby)));
}

/* The dot product of the ways from one place to two others. */
static inline f32 between(vu0_q a, vu0_q b, vu0_q from) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xyz(vu0_mul(vu0_sub_xyz(b, from), vu0_sub_xyz(a, from)), vu0_ones());
    return vu0_read_x(sum[0]);
}

/* Moves an object that attacks its target from places near it: looks for a place, goes there, aims and moves on. */
void bot_update_attack_position(Moby *moby) {
    Vars *vars = moby->vars;

    if (func_L01_0045C038(moby)) {
        bot_turn_to_yaw(moby, heading(moby));
        return;
    }
    switch (moby->state) {
    case 0:
    case 3:
        bot_turn_to_yaw(moby, moby->yaw);
        if (bot_pick_attack_spot(moby, moby->pos)) {
            moby_set_phase(moby, 1);
        } else {
            vars->f604 += 10.0f;
            if (vars->f604 > 100.0f) {
                moby_set_phase(moby, 4);
            }
        }
        break;
    case 1:
        if (tactical_map_line_is_clear(turret_get_aim_position(moby), &vars->attack_spot)) {
            vars->f61D = 1;
            bot_pick_attack_spot(moby, vars->attack_spot);
            vars->f604 += 20.0f;
            if (vars->f604 > 100.0f) {
                moby_set_phase(moby, 4);
                break;
            }
        }
        if (vars->f5F4 != 0) {
            if (between(vars->attack_spot, moby->pos, vars->f5F4->pos) > 0.0f) {
                func_L01_005B4EB0(moby, vars->f5F4);
            } else {
                func_L01_005B4EB0(moby, 0);
            }
        } else {
            func_L01_005B4EB0(moby, 0);
        }
        bot_move_to_point(moby, vars->attack_spot, heading(moby));
        if (moby_get_motion_vars(moby)->f4 & 4) {
            if (vars->f61E) {
                moby_set_phase(moby, 5);
            } else {
                moby_set_phase(moby, 2);
            }
        } else if ((moby_get_motion_vars(moby)->f4 & 0x200) || (moby_get_motion_vars(moby)->f4 & 0x400)) {
            vars->f604 += 15.0f;
            if (vars->f604 > 100.0f) {
                moby_set_phase(moby, 5);
            }
        }
        if (moby->state != 1) {
            func_L01_005B4EB0(moby, 0);
        }
        break;
    case 2:
        if (first(moby)) {
            func_004887D8(moby, 2);
        }
        bot_turn_to_yaw(moby, heading(moby));
        if (bearing_distance_score(moby->pos, turret_get_aim_position(moby), turret_get_aim_rotation(moby), bot_attack_position_score_params) > 0.4f) {
            func_004887D8(moby, 1);
            moby_set_phase(moby, 3);
        } else if (vars->f61E) {
            func_004887D8(moby, 1);
            moby_set_phase(moby, 5);
        }
        break;
    case 4:
        if (first(moby)) {
            vars->f61D = 1;
            if (vars->f46C == -1) {
                s32 kind = vars->attack_kind;
                f32 radius = lerp_float(turret_attack_weights[kind].f0, turret_attack_weights[kind].f4, rand_range(0.0f, 1.0f));
                vu0_q offset;
                f32 turn = heading_away(moby);

                turn = angle_add(turn, rand_range(-0.5235988f, 0.5235988f));
                offset = vector_level_from_angle(&D_002239D0, radius, turn);
                vars->attack_spot = vu0_add_xyz(turret_get_aim_position(moby), offset);
            } else {
                vars->attack_spot = moby_group_find_second_best_spot(moby, vars->f46C);
                if (vars->f614) {
                    vars->attack_spot = vu0_sub_z(vars->attack_spot, vu0_const_x(0x40000000));
                }
            }
        }
        bot_move_to_point(moby, vars->attack_spot, heading(moby));
        if ((moby_get_motion_vars(moby)->f4 & 4) || (moby_get_motion_vars(moby)->f4 & 0x200) || (moby_get_motion_vars(moby)->f4 & 0x400)) {
            moby_set_phase(moby, 5);
        }
        break;
    case 5:
        bot_turn_to_yaw(moby, heading(moby));
        break;
    }
}
