/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct Vars Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xD];
    s16 f2E;
    u8 pad30[0x37];
    u8 f67;
    u8 pad68[0x44];
    Vars *pvars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
    vu0_q fF0;
};

struct Vars {
    u8 pad0[0xE0];
    vu0_q fE0;
    u8 padF0[0x30];
    vu0_q f120;
    Moby *f130;
    Moby *f134;
    u8 pad138[4];
    s32 f13C;
    f32 f140;
    s32 f144;
    u8 pad148[0x28];
    vu0_q f170;
    vu0_q f180;
    Moby *f190;
    f32 f194;
    u8 pad198[4];
    Moby *f19C;
};

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x140];
    f32 f1F0;
    u8 pad1F4[0x10];
    f32 f204;
} Player;

typedef struct {
    u8 pad0[0x3C];
    s32 f3C;
} Carrier;

typedef struct Hit Hit;

extern s32 game_frame_count;
extern Player *current_hero;
extern vu0_q collision_hit_point;
extern s32 moby_is_crate(Moby *);
extern Carrier *moby_pvar_header_word08(Moby *);
extern f32 func_00476080(f32 *, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void moby_joint_offset_to_world(Moby *, Moby *, vu0_q, vu0_q *, vu0_q *, vu0_q *);
extern void joint_set_turn_between_angles(void *, vu0_q, vu0_q *, vu0_q *);
extern void crate_break(Moby *, s32, Hit *);
extern void crate_give_contents(Moby *);

/* Whether a is not above b. */
static __inline__ s32 below(f32 a, f32 b) {
    return a < b;
}

/* Whether a crate has come down on the one below it, whose top is ground. */
static __inline__ s32 landed(f32 height, f32 ground) {
    s32 result = 0;

    if (below(height, ground) == 1) {
        result = 1;
    }
    return result;
}

static __inline__ void add_z(vu0_q *v, vu0_q z) {
    *v = vu0_add_z(*v, z);
}

static __inline__ f32 length_xy(vu0_q v, vu0_q *saved) {
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_own_ones(vu0_mul(v, v)), saved));
}

/* Stops the rise or drop along the carrier. */
static __inline__ void stop_rise(Vars *vars) {
    vars->f120 = vu0_set_w(vars->f120, vu0_w_bits(0));
}

static __inline__ void mark(Moby *moby) {
    if (moby) {
        moby->f2E = 0x7F80;
    }
}

/* Moves a crate that is carried along with its carrier. */
static __inline__ void ride(Moby *moby, Vars *vars) {
    vu0_q turn[1];
    vu0_q old, place;

    if (vars->f134 == 0) {
        vars->f120 = vu0_sub_w(vars->f120, vu0_const_x(0x3B83126F));
        if (func_00476080(&vars->f194, 0.0f, fabs_asm(vec_w(vars->f120))) == 0.0f) {
            stop_rise(vars);
        }
    } else {
        vars->f120 = vu0_sub_w(vars->f120, vu0_const_x(0x3B83126F));
        if (func_00476080(&vars->f194, vars->f134->pvars->f194 + 1.0f, fabs_asm(vec_w(vars->f120))) == 0.0f) {
            stop_rise(vars);
        }
    }
    place = vu0_add_z(vars->f170, vu0_load_x(vars->f194));
    mark(moby);
    old = moby->position;
    turn[0] = moby->fF0;
    moby_joint_offset_to_world(moby, vars->f190, place, &vars->f180, &moby->position, &moby->fF0);
    if (moby_pvar_header_word08(vars->f190)->f3C & 4) {
        vars->f170 = place;
        vars->f170 = vu0_sub_z(vars->f170, vu0_load_x(vars->f194));
    }
    vars->f120 = vu0_set_w(vu0_sub_xyz(moby->position, old), vars->f120);
    joint_set_turn_between_angles(&vars->fE0, vars->f120, turn, &moby->fF0);
    if (vars->f19C) {
        vars->f19C->position = moby->position;
    }
}

/* Moves a stack of crates, from the lowest one up. */
void crate_stack_update(Moby *moby) {
    Vars *vars;
    Moby *next;
    Moby *lowest;

    if (moby->state == 0) {
        return;
    }
    vars = moby->pvars;
    if (vars->f144 == game_frame_count) {
        return;
    }
    next = moby;
    do {
        lowest = next;
        next = lowest->pvars->f134;
    } while (next);
    next = lowest;
    do {
        f32 local[4];
        vu0_q ground;
        s32 found;

        moby = next;
        vars = moby->pvars;
        next = vars->f130;
        if (!(vars->f13C & 4)) {
            vars->f13C &= ~0x10;
        }
        vars->f13C &= ~4;
        if (!moby_is_crate(moby)) {
            return;
        }
        if (vars->f13C & 2) {
            return;
        }
        vars->f144 = game_frame_count;
        if (moby->state == 0) {
            continue;
        }
        *(vu0_q *)local = vu0_turn(vu0_sub_xyz(current_hero->position, moby->position), moby->basis);
        if (fabs_asm(local[0]) < 0.55f && fabs_asm(local[1]) < 0.55f && local[2] < 0.0f &&
            local[2] > -(current_hero->f1F0 + current_hero->f204)) {
            if (moby->state == 1 || moby->state == 5) {
                crate_break(moby, moby->class_id == 0x1F9, 0);
                crate_give_contents(moby);
            }
        }
        vars->f120 = vu0_sub_z(vars->f120, vu0_const_x(0x3B807358));
        vars->f120 = vu0_max_z(vars->f120, vu0_const_x(0xBE99999A));
        vars->f120 = vu0_min_z(vars->f120, vu0_const_x(0x3E99999A));
        if (vars->f190) {
            ride(moby, vars);
            continue;
        } else {
            vu0_q saved[2];
            vu0_q line[2];

            if (vars->f134) {
                if (length_xy(vu0_sub_xyz(moby->position, vars->f134->position), saved) > 0.707f) {
                    vars->f134 = 0;
                    found = 0;
                } else {
                    f32 height = vu0_lane_z(moby->position) + vu0_lane_z(vars->f120);

                    ground = vars->f134->position;
                    ground = vu0_add_z(ground, vu0_const_x(0x3F800000));
                    found = landed(height, vu0_lane_z(ground));
                }
            }
            if (vars->f134 == 0) {
                vu0_q *hit = &collision_hit_point;

                line[0] = moby->position;
                line[1] = moby->position;
                add_z(&line[0], vu0_float_x(vars->f140 * 0.75f));
                add_z(&line[1], vu0_float_x(vu0_lane_z(vars->f120)));
                found = coll_test_line(&line[0], &line[1], 2, 0, 0);
                ground = *hit;
            }
        }
        if (found) {
            if ((vars->f13C & 0x20) && length(vars->f120) > 0.010000001f) {
                u8 state;

                if (moby->class_id == 0x1F9 && (state = moby->state) == 1) {
                    state = 5;
                    moby->state = state;
                    moby->f67 = 0;
                } else if (vars->f134 && vars->f134->class_id == 0x1F9 && vars->f134->state == 1) {
                    vars->f134->state = 5;
                    vars->f134->f67 = 0;
                }
            }
            moby->position = vu0_copy_z(moby->position, ground);
            vars->f120 = vu0_set_z(vars->f120, vu0_const_x(0));
        } else {
            vars->f13C |= 4;
            moby->position = vu0_add_xyz(moby->position, vars->f120);
        }
    } while (next);
}
