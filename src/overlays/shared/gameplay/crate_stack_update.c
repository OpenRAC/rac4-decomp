/* cflags: -mvu0-use-vf0-vf4 @divpad -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;
typedef struct CrateStackMoby CrateStackMoby;
typedef struct CrateStackVars {
    u8 pad0[0xE0];
    u8 carry[0x40];
    vu0_q velocity;
    CrateStackMoby *above;
    CrateStackMoby *below;
    u8 pad138[4];
    s32 flags;
    f32 fe0;
    s32 last_frame;
    u8 pad148[0x28];
    vu0_q pin_pos;
    vu0_q pin_rot;
    s32 platform;
    f32 pin_height;
    u8 pad198[4];
    CrateStackMoby *follower;
} CrateStackVars;
struct CrateStackMoby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xD];
    s16 h2E;
    u8 pad30[0x37];
    u8 b67;
    u8 pad68[0x44];
    CrateStackVars *vars;
    u8 padB0[0xC];
    s16 oclass;
    u8 padBE[2];
    vu0_q mat[3];
    vu0_q rot;
};
typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x140];
    f32 f1F0;
    u8 pad1F4[0x10];
    f32 f204;
} CrateStackHero;

extern s32 game_frame_count;
extern CrateStackHero *current_hero;
extern vu0_q collision_hit_point[];
extern s32 moby_is_crate(void *);
extern void crate_break(void *, s32, s32);
extern void crate_give_contents(void *);
extern f32 math_approach(f32 *, f32, f32);
extern void moby_joint_offset_to_world(void *, s32, vu0_q, void *, void *, void *);
extern s32 moby_pvar_header_word08(s32);
extern void joint_set_turn_between_angles(void *, vu0_q, void *, void *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);

/* Clears the fourth lane of a vector. */
static __inline__ void clear_w(vu0_q *v) {
    *v = vu0_set_w(*v, vu0_w_bits(0));
}

/* Whether a number is not 0. */
static __inline__ u8 as_flag(s32 value) {
    u8 flag = 0;

    if (value) {
        flag = 1;
    }
    return flag;
}

/* The length of a vector on the ground. */
static __inline__ f32 length_xy(vu0_q v, vu0_q *saved) {
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The length of a vector. */
static __inline__ f32 length_xyz(vu0_q v, vu0_q *saved) {
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Puts a crate into the state in which it breaks. */
static __inline__ void set_broken(CrateStackMoby *crate) {
    u8 value = 5;

    crate->state = value;
    value = 0;
    crate->b67 = value;
}

/* Updates a stack of crates from the bottom up: breaks ones that land on the hero, moves riders and drops the rest. */
void crate_stack_update(CrateStackMoby *crate) {
    Vec to_hero;
    vu0_q scratch[3];
    Vec start;
    Vec end;
    vu0_q floor;
    vu0_q old_pos;
    vu0_q pin_pos;
    CrateStackMoby *next;
    CrateStackMoby *bottom;
    CrateStackVars *vars;
    CrateStackHero *hero;
    s32 hit;
    f32 remaining;
    f32 z;
    f32 apart;
    f32 zero;
    vu0_q *hit_point;

    if (crate->state == 0) {
        return;
    }
    vars = crate->vars;
    if (vars->last_frame == game_frame_count) {
        return;
    }
    next = crate;
    do {
        bottom = next;
        next = bottom->vars->below;
    } while (next != 0);
    next = bottom;
    zero = 0.0f;
    do {
        crate = next;
        vars = crate->vars;
        hit_point = collision_hit_point;
        next = vars->above;
        if (!(vars->flags & 4)) {
            vars->flags &= ~0x10;
        }
        vars->flags &= ~4;
        if (moby_is_crate(crate) == 0) {
            return;
        }
        if (vars->flags & 2) {
            return;
        }
        vars->last_frame = game_frame_count;
        if (crate->state != 0) {
            hero = current_hero;
            {
                vu0_q p = crate->pos;
                vu0_q d = hero->pos;
                to_hero.q = vu0_turn(vu0_sub_xyz(d, p), crate->mat);
            }
            if (fabs_asm(to_hero.f[0]) < 0.55f && fabs_asm(to_hero.f[1]) < 0.55f && to_hero.f[2] < zero) {
                if (-(hero->f1F0 + hero->f204) < to_hero.f[2]) {
                    if (crate->state == 1 || crate->state == 5) {
                        crate_break(crate, crate->oclass == 0x1F9, 0);
                        crate_give_contents(crate);
                    }
                }
            }
            vars->velocity = vu0_sub_z(vars->velocity, vu0_const_x(0x3B326750));
            vars->velocity = vu0_max_z(vars->velocity, vu0_const_x(0xBE99999A));
            vars->velocity = vu0_min_z(vars->velocity, vu0_const_x(0x3E99999A));
            if (vars->platform != 0) {
                if (vars->below == 0) {
                    vars->velocity = vu0_sub_w(vars->velocity, vu0_const_x(0x3B360B61));
                    remaining = math_approach(&vars->pin_height, zero, fabs_asm(vec_w(vars->velocity)));
                    if (remaining == zero) {
                        clear_w(&vars->velocity);
                    }
                } else {
                    vars->velocity = vu0_sub_w(vars->velocity, vu0_const_x(0x3B360B61));
                    remaining = math_approach(&vars->pin_height, vars->below->vars->pin_height + 1.0f, fabs_asm(vec_w(vars->velocity)));
                    if (remaining == zero) {
                        clear_w(&vars->velocity);
                    }
                }
                pin_pos = vu0_add_z(vars->pin_pos, vu0_load_x(vars->pin_height));
                if (crate != 0) {
                    crate->h2E = 0x7F80;
                }
                old_pos = crate->pos;
                scratch[0] = crate->rot;
                moby_joint_offset_to_world(crate, vars->platform, pin_pos, &vars->pin_rot, &crate->pos, &crate->rot);
                if (*(s32 *)(moby_pvar_header_word08(vars->platform) + 0x3C) & 4) {
                    vars->pin_pos = pin_pos;
                    vars->pin_pos = vu0_sub_z(vars->pin_pos, vu0_load_x(vars->pin_height));
                }
                vars->velocity = vu0_set_w(vu0_sub_xyz(crate->pos, old_pos), vars->velocity);
                joint_set_turn_between_angles(vars->carry, vars->velocity, &scratch[0], &crate->rot);
                if (vars->follower != 0) {
                    vars->follower->pos = crate->pos;
                }
            } else {
                if (vars->below != 0) {
                    apart = length_xy(vu0_sub_xyz(crate->pos, vars->below->pos), &scratch[1]);
                    if (0.707f < apart) {
                        vars->below = 0;
                        hit = 0;
                    } else {
                        z = vu0_lane_z(crate->pos) + vu0_lane_z(vars->velocity);
                        floor = vars->below->pos;
                        floor = vu0_add_z(floor, vu0_const_x(0x3F800000));
                        hit = as_flag(z < vu0_lane_z(floor));
                    }
                }
                if (vars->below == 0) {
                    start.q = crate->pos;
                    end.q = crate->pos;
                    start.q = vu0_add_z(start.q, vu0_float_x(vars->fe0 * 0.75f));
                    end.q = vu0_add_z(end.q, vu0_float_x(((f32 *)&vars->velocity)[2]));
                    hit = coll_test_line(&start.q, &end.q, 2, 0, 0);
                    floor = hit_point[0];
                }
                if (hit != 0) {
                    if (vars->flags & 0x20) {
                        if (0.008333334f < length_xyz(vars->velocity, scratch)) {
                            if (crate->oclass == 0x1F9 && crate->state == 1) {
                                set_broken(crate);
                            } else if (vars->below != 0) {
                                if (vars->below->oclass == 0x1F9 && vars->below->state == 1) {
                                    vars->below->state = 5;
                                    vars->below->b67 = 0;
                                }
                            }
                        }
                    }
                    crate->pos = vu0_copy_z(crate->pos, floor);
                    vars->velocity = vu0_set_z(vars->velocity, vu0_const_x(0));
                } else {
                    vars->flags |= 4;
                    crate->pos = vu0_add_xyz(crate->pos, vars->velocity);
                }
            }
        }
    } while (next != 0);
}
