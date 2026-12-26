/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x46];
    u8 kind;
} Info;

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x98];
    Moby *owner;
} Vars;

struct Moby {
    vu0_q center;
    vu0_q position;
    u8 pad20[4];
    Info *info;
    u8 pad28[0x84];
    Vars *vars;
    u8 padB0[0x30];
    vu0_q up;
};

typedef struct {
    u8 pad0[0x14];
    f32 height;
} Body;

extern Moby *D_0028CA20[];
s32 straight_shot_target_rotation = 0;

extern Body *moby_get_damage_vars(Moby *);

/* The product of two vectors as a number. */
static __inline__ f32 dot_of(vu0_q a, vu0_q b) {
    vu0_q sum[1];
    s32 acc;

    sum[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    /* FAKEMATCH: a dead store that flow deletes. cse otherwise takes the accumulator of the same product's last dot for this one
     * and drops the vadday; on the disc it is made again, and the branch in front of it goes past it. */
    acc = 0;
    return vu0_read_x(sum[0]);
}

/* How far a vector reaches along a direction. */
static __inline__ f32 along(vu0_q v, vu0_q direction) {
    vu0_q sum[1];

    sum[0] = vu0_sum_lo_xyz(vu0_mul(v, direction), vu0_ones());
    return vu0_read_x(sum[0]);
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The kind of an object. */
static __inline__ s32 kind_of(Moby *moby) {
    return moby->info != NULL ? moby->info->kind : 0;
}

/* The kind of an object that may be missing. */
static __inline__ s32 kind_or_none(Moby *moby) {
    return moby != NULL && moby->info != NULL ? moby->info->kind : 0;
}

/* The middle of an object's bounding sphere. */
static __inline__ vu0_q middle_of(Moby *moby) {
    return vu0_scale_lit(moby->center, 0.0009765625f);
}

/* The point at which to aim at an object. */
static __inline__ vu0_q aim_point(Moby *moby) {
    Body *body = moby_get_damage_vars(moby);

    if (body != NULL) {
        return vu0_add_xyz(moby->position, vu0_scale_xyz(moby->up, vu0_load_x(body->height)));
    }
    return middle_of(moby);
}

/* The way from the weapon to a point. */
static __inline__ vu0_q way_to(Moby *moby, vu0_q point) {
    return vu0_sub_xyz(vu0_set_w(point, vu0_w_bits(0)), moby->position);
}

/* Whether a way lies in one of three cones round a direction: the wider the cone, the shorter it is. */
static __inline__ s32 in_cone(vu0_q way, vu0_q near, vu0_q direction, f32 distance) {
    s32 inside = 0;

    if ((along(near, direction) > distance * 0.75f && distance < 60.0f) ||
        (dot_of(way, direction) > distance * 0.35f && distance < 30.0f) ||
        (dot_of(way, direction) > 0.0f && distance < 5.0f)) {
        inside = 1;
    }
    return inside;
}

/* The same with the middle one of the three cones alone. */
static __inline__ s32 in_wide_cone(vu0_q way, vu0_q direction, f32 distance) {
    s32 inside = 0;

    if (along(way, direction) > distance * 0.35f && distance < 30.0f) {
        inside = 1;
    }
    return inside;
}

/* A count with one more object, if that one lies in a cone. */
static __inline__ s32 tally(s32 inside, s32 count) {
    return inside + count;
}

/* Turns a shot's direction to an enemy in front of the weapon, another one with each shot. With no enemy in reach it
 * goes to an object of kind 22, or stays as it is. */
vu0_q straight_shot_pick_direction(Moby *moby, vu0_q direction) {
    Vars *vars = moby->vars;
    s32 count = 0;
    s32 i;
    f32 distance;
    vu0_q near;
    vu0_q heading;
    Moby *other;

    straight_shot_target_rotation = (straight_shot_target_rotation + 1) & 0xFF;
    for (i = 0; (other = D_0028CA20[i]) != NULL; i++) {
        if (kind_of(other) == 5 && other != vars->owner) {
            vu0_q way = way_to(moby, aim_point(other));

            near = vu0_copy(way);
            distance = length_of(near);
            count = tally(in_cone(way, near, direction, distance), count);
        }
    }
    i = 0;
    if (count > 0) {
        for (; (other = D_0028CA20[i]) != NULL; i++) {
            if (i == straight_shot_target_rotation % count && kind_or_none(other) == 5 && other != vars->owner) {
                vu0_q way = way_to(moby, aim_point(other));

                near = vu0_copy(way);
                distance = length_of(near);
                if ((u8)in_cone(way, near, direction, distance)) {
                    return vu0_scale_xyz(way, vu0_float_x(1.0f / distance));
                }
            }
        }
    } else {
        for (; (other = D_0028CA20[i]) != NULL; i++) {
            if (kind_of(other) == 22) {
                vu0_q way = way_to(moby, middle_of(other));

                near = vu0_copy(way);
                heading = direction;
                distance = length_of(near);
                if ((u8)in_wide_cone(near, heading, distance)) {
                    return vu0_scale_xyz(way, vu0_float_x(1.0f / distance));
                }
            }
        }
    }
    return direction;
}
