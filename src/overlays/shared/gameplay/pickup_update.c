/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x250];
    vu0_q position;
} Carrier;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0xA0];
    vu0_q f150;
    u8 pad160[0x246C];
    s32 state;
    u8 pad25D0[4];
    s32 f25D4;
    u8 pad25D8[0x84C];
    f32 pickup_radius;
    u8 pad2E28[0xC8];
    vu0_q *f2EF0;
    Carrier *f2EF4;
} Target;

typedef struct {
    vu0_q velocity;
    vu0_q spin;
    vu0_q axis;
    vu0_q pivot;
    f32 f40;
    f32 yaw_offset;
    f32 pitch_offset;
    s32 value;
    Target *target;
    u8 f54;
    u8 bounce_count;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x10];
    u8 f31;
    u8 pad32[0x37];
    u8 state_type;
    u16 age_frames;
    u8 pad6C[0x40];
    Vars *vars;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF[1];
    vu0_q basis[3];
} Moby;

extern s32 D_00222D10;
extern s32 current_level;
extern s32 D_0021E8FC;
extern f32 death_height;
extern s32 D_002239D0;
extern s32 player_progress[];
extern vu0_q coll_normal;

extern f32 hero_find_nearest(const vu0_q *, Target **);
extern s32 rand_below(s32);
extern s32 pickup_hero_in_ship_or_turret(Moby *, Target *);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_delete(Moby *);
extern void moby_rotate_basis(Moby *, vu0_q);
extern s32 coll_sphere_push(vu0_q *, s32, void *, f32);
extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);
extern s32 collision_hit_material(void);
extern f32 math_atan2(f32, f32);
extern f32 fast_asin(f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 lerp_float(f32, f32, f32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern s32 sound_play_class_on_moby(s32, s32, Moby *, s32);
extern void pickup_award_bolts(Moby *);
extern void pickup_spawn_sparkles(Moby *);

/* Squared length of a vector. */
static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum;
    s32 acc;

    sum = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum;
    s32 acc;

    sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Length of a vector on the ground. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Angle between a normal and the ground. */
static __inline__ f32 slope(vu0_q v) {
    return math_atan2(vec_z(v), length_xy(v));
}

/* Angle of a vector from the vertical. */
static __inline__ f32 pitch_of(vu0_q v) {
    return math_atan2(length_xy(v), vec_z(v));
}

/* Adds a step to a vector in place. */
static __inline__ void add_to(vu0_q *to, vu0_q step) {
    *to = vu0_add_xyz(*to, step);
}

/* Place where the target takes things. */
static __inline__ void get_goal(vu0_q *goal, Target *target) {
    *goal = target->f2EF0[0];
    *goal = vu0_scale_xyz(vu0_scale_xyz(*goal, vu0_const_x(0x3F800000)), vu0_const_x(0x3A800000));
}

/* Ground heading of a vector. */
static __inline__ f32 heading(vu0_q v) {
    return math_atan2(vec_x(v), vec_y(v));
}

/* A vector scaled to length 1. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* Whether bit 0 of the flags is clear. */
static __inline__ s32 is_clear(u8 flags) {
    return !(flags & 1);
}

/* Tells once per state that the state is new. */
static __inline__ s32 is_first(Moby *moby) {
    if (is_clear(moby->fBE)) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Whether the moby is below the water or kill height. */
static __inline__ s32 is_below(Moby *moby) {
    return vu0_lane_z(moby->position) < death_height;
}

/* Stores the target and switches to the homing state. */
static __inline__ void take_target(Moby *moby, Vars *vars, Target *target) {
    vars->target = target;
    moby_set_state(moby, 3, 1);
}

/* Tells whether the target rides on something that moves it. */
static __inline__ s32 is_carried(Target *target) {
    s32 carried = 0;

    if (target->f25D4 == 15 || target->state == 39 || target->state == 40 || target->state == 41 ||
        target->state == 42 || target->state == 62 || target->state == 63) {
        carried = 1;
    }
    return carried;
}

/* Subtracts a step from a vector in place. */
static __inline__ void take_from(vu0_q *v, vu0_q step) {
    *v = vu0_sub_xyz(*v, step);
}

/* A vector scaled to the given length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

/* Whether a target was found. */
static __inline__ u8 is_found(Target *target) {
    return target != 0;
}

/* Whether the byte at +0x31 is nonzero. */
static __inline__ u8 is_shown(Moby *moby) {
    return moby->f31 != 0;
}

/* Updates a piece that falls to the ground, tips over, rolls and then flies to the nearest player. */
void pickup_update(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q goal;
    vu0_q vec;

    moby->age_frames++;
    if (moby->state_type == 0) {
        Target *target = 0;
        f32 distance = hero_find_nearest(&moby->position, &target);

        if (is_found(target)) {
            s32 wanted;

            if (D_00222D10 < 200 && rand_below(200) == 0) {
                vars->target = target;
            }
            wanted = pickup_hero_in_ship_or_turret(moby, target);
            if ((distance < target->pickup_radius * target->pickup_radius && (moby->state == 1 || moby->state == 2)) || wanted) {
                vars->target = target;
            }
            if (vars->target != 0) {
                moby_set_state(moby, 3, 1);
            } else if (!is_shown(moby) && distance > 1024.0f) {
                player_progress[1] += vars->value;
                moby_delete(moby);
            }
        }
    }
    switch (moby->state) {
    case 0:
        vars->velocity = vu0_sub_z(vars->velocity, vu0_const_x(0x3B5A740E));
        add_to(&moby->position, vars->velocity);
        moby_rotate_basis(moby, vars->spin);
        if ((u8)is_below(moby)) {
            Target *target = 0;

            hero_find_nearest(&moby->position, &target);
            if (is_found(target)) {
                take_target(moby, vars, target);
            }
        } else if (coll_sphere_push(&moby->position, 2, moby, 0.25f)) {
            s32 kind;

            vars->velocity = vector_reflect_off_plane(vars->velocity, coll_normal);
            vars->bounce_count++;
            vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F000000));
            kind = collision_hit_material();
            if (current_level == 1 || current_level == 21 ||
                (kind != -1 && (kind == 0 || kind == 1 || kind == 3 || kind == 4 || kind == 13 || kind == 11))) {
                Target *target = 0;

                hero_find_nearest(&moby->position, &target);
                if (is_found(target)) {
                    take_target(moby, vars, target);
                }
            } else if (length2(vars->velocity) < 2.7777783e-06f) {
                if (slope(coll_normal) < 0.7853982f) {
                    vars->axis = coll_normal;
                    vu0_normalize(&vars->axis);
                    moby_set_state(moby, 1, -1);
                }
            } else if (vars->bounce_count > 30) {
                Target *target = 0;
                f32 distance = hero_find_nearest(&moby->position, &target);

                if (is_found(target)) {
                    if (distance < target->pickup_radius * target->pickup_radius || vars->bounce_count > 90) {
                        take_target(moby, vars, target);
                    }
                }
            }
        } else {
            vars->bounce_count = 0;
        }
        break;
    case 1: {
        f32 turned;

        if (is_first(moby)) {
            vu0_q side;
            vu0_q sum;
            vu0_q saved[1];
            s32 acc;
            f32 rate;
            f32 left;

            side = vu0_cross_acc(vars->axis, moby->basis[0], vars->axis, acc);
            sum = vu0_sum_acc(vu0_mul(vars->axis, moby->basis[0]), vu0_ones(), acc);
            saved[0] = sum;
            vars->f40 = vu0_read_x(sum);
            left = 1.5707964f - fast_asin(vars->f40);
            vars->f40 = fabs_asm(vars->f40);
            rate = -0.104719765f;
            if (left < 1.5707964f) {
                rate = 0.104719765f;
            }
            vars->spin = vu0_axis_quat(side, rate * 0.5f);
        }
        moby_rotate_basis(moby, vars->spin);
        turned = fabs_asm(dot(vars->axis, moby->basis[0]));
        if (vars->f40 < turned) {
            moby_set_state(moby, 2, -1);
        }
        vars->f40 = turned;
        break;
    }
    case 2: {
        vu0_q offset;
        f32 rate;

        if (is_first(moby)) {
            vu0_q way;
            vu0_q step;

            vec = vars->axis;
            rate = 0.017453294f;
            if (vars->f54) {
                rate = -0.017453294f;
            }
            vars->spin = vu0_axis_quat(vec, rate * 0.5f);
            way = vu0_neg_xyz(moby->basis[0]);
            way = vu0_sub_xyz(way, vu0_resize_at(&vars->axis, dot(way, vec)));
            step = vu0_resize_copy(way, 0.25f);
            vars->pivot = vu0_add_xyz(moby->position, step);
        }
        offset = vu0_sub_xyz(moby->position, vars->pivot);
        offset = vu0_spin(offset, vu0_scale(vars->spin, vu0_root2_x()));
        offset = resized(offset, 0.25f);
        moby->position = vu0_add_xyz(vars->pivot, offset);
        moby_rotate_basis(moby, vars->spin);
        rate = -0.026179941f;
        if (vars->f54) {
            rate = 0.026179941f;
        }
        moby_rotate_basis(moby, vu0_axis_quat(moby->basis[0], rate * 0.5f));
        break;
    }
    case 3: {
        vu0_q way;
        vu0_q step;
        f32 yaw;
        f32 pitch;

        if (is_first(moby)) {
            vu0_q axis;
            f32 x, y, z;

            vars->yaw_offset = rand_range_signed(0.2617994f, 0.5235988f);
            vars->pitch_offset = rand_range(0.2617994f, 0.5235988f);
            x = rand_range(0.0f, 1.0f);
            y = rand_range(0.0f, 1.0f);
            z = rand_range(0.0f, 1.0f);
            axis = unit_of(vu0_pack(vu0_xy_floats(x, y), vu0_z_float(z)));
            vars->spin = vu0_axis_quat(axis, rand_range(0.15707964f, 0.2617994f) * 0.5f);
        }
        get_goal(&goal, vars->target);
        way = goal;
        take_from(&way, moby->position);
        yaw = angle_add(heading(way), vars->yaw_offset);
        pitch = angle_add(pitch_of(way), vars->pitch_offset);
        if (D_0021E8FC != 0) {
            step = vu0_from_quad(
                vector_from_angles(&D_002239D0,
                              lerp_float(32.0f, 512.0f,
                                            length_xy(vu0_sub_xyz(moby->position, vars->target->position)) *
                                                0.0009765625f) *
                                  0.016666668f,
                              yaw, pitch));
        } else {
            step = vu0_from_quad(vector_from_angles(&D_002239D0, 0.25f, yaw, pitch));
        }
        vec = vu0_add_xyz(moby->position, step);
        moby->position = vec;
        if (vars->target->f2EF4 != 0) {
            moby->position = vu0_add_xyz(vec, vars->target->f2EF4->position);
        }
        if ((u8)is_carried(vars->target)) {
            step = vars->target->f150;
            moby->position = vu0_add_xyz(moby->position, step);
        }
        moby_rotate_basis(moby, vars->spin);
        if (length2(vu0_sub_xyz(goal, moby->position)) < 0.25f) {
            sound_play_class_on_moby(0, 32, moby, 13);
            pickup_award_bolts(moby);
            moby_delete(moby);
            return;
        }
        break;
    }
    }
    if (is_shown(moby)) {
        pickup_spawn_sparkles(moby);
    }
}
