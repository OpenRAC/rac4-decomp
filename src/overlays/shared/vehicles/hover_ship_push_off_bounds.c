/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad000[0x180];
    f32 ceiling;
    f32 floor;
    u8 pad188[0x1D0 - 0x188];
    s32 group;
    u8 pad1D4[0x2A0 - 0x1D4];
    vu0_q velocity;
} Vars;

typedef struct {
    u8 pad00[0x12];
    s16 count;
    u8 pad14[0x20 - 0x14];
    s32 *list;
    u8 pad24[0x30 - 0x24];
} Group;

typedef struct {
    u8 pad00[0x20];
    Group groups[1];
} Groups;

typedef struct {
    vu0_q rows[3];
    vu0_q pos;
    u8 pad40[0x40];
} Cuboid;

extern Groups *level_areas;
extern Cuboid *level_cuboids;
extern s32 cuboid_contains_point(vu0_q *, s32, f32 *);

/* Whether a is less than b. */
static __inline__ s32 below(f32 a, f32 b) {
    return a < b;
}

/* The dot product of the x, y and z of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q sum[1];
    s32 acc;

    sum[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(sum[0]);
}

/* The up direction. */
static __inline__ vu0_q up_axis(void) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    return up[0];
}

/* A vector scaled to length 1. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r;
    vu0_q *at = &r;

    r = v;
    vu0_normalize(at);
    return r;
}

/* Pushes the object up or down near the floor and ceiling of its region, and along the axis of every box of its group that holds it, damping the speed against each push. */
void hover_ship_push_off_bounds(Moby *moby, Vars *vars) {
    f32 z = vu0_lane_z(moby->position);
    f32 push = 0.0f;
    f32 total;
    f32 along;
    vu0_q axis;
    vu0_q dir;
    s32 found;
    s32 i;
    vu0_q sum;
    Group *group;

    if ((u8)below(vars->ceiling - 5.0f, z)) {
        if ((u8)below(vars->ceiling, z)) {
            push = -1.0f;
        } else {
            push = -(1.0f - (vars->ceiling - z) / 5.0f);
        }
    } else if ((u8)below(z, vars->floor + 5.0f)) {
        if ((u8)below(z, vars->floor)) {
            push = 1.0f;
        } else {
            push = 1.0f - (z - vars->floor) / 5.0f;
        }
    }
    if (push != 0.0f) {
        axis = up_axis();
        dir = up_axis();
        dir = vu0_scale_xyz(dir, vu0_float_x(push * (1.0f / 12.0f)));
        moby->position = vu0_add_xyz(moby->position, dir);
        along = dot(vars->velocity, up_axis());
        if (along * push < 0.0f) {
            push *= push;
            along *= push;
            vars->velocity = vu0_sub_xyz(vars->velocity, vu0_scale_xyz(up_axis(), vu0_float_x(along)));
        }
    }
    group = &level_areas->groups[vars->group];
    found = 0;
    sum = vu0_zero_r();
    total = 0.0f;
    for (i = 0; i < group->count; i++) {
        Cuboid *box;
        s32 id;
        struct {
            vu0_q v;
        } hit;

        id = group->list[i];
        box = &level_cuboids[id];
        if (cuboid_contains_point(&moby->position, id, (f32 *)&hit.v)) {
            f32 weight;

            weight = 1.0f - (vu0_lane_x(hit.v) * 0.5f + 0.5f);
            axis = unit(box->rows[0]);
            along = 0.0f; /* FAKEMATCH: a dead store. Right behind the assignment of axis, cse would load the vector into dir and copy it to axis (it swaps a load and the copy next to it); the disc loads axis and copies dir. */
            dir = axis;
            if (0.9f <= weight) {
                along = dot(dir, vars->velocity);
                if (along < 0.0f) {
                    vars->velocity = vu0_sub_xyz(vars->velocity, vu0_scale_xyz(dir, vu0_float_x(along)));
                }
            }
            found++;
            sum = vu0_add_xyz(sum, vu0_scale_xyz(axis, vu0_float_x(weight)));
            total += weight;
        }
    }
    if (found) {
        vu0_q step;

        vu0_normalize(&sum);
        total /= found;
        step = sum;
        step = vu0_scale_xyz(step, vu0_float_x(total * (1.0f / 12.0f)));
        moby->position = vu0_add_xyz(moby->position, step);
        dir = sum;
        along = dot(vars->velocity, dir);
        if (along < 0.0f) {
            total *= total;
            along *= total;
            vars->velocity = vu0_sub_xyz(vars->velocity, vu0_scale_xyz(dir, vu0_float_x(along)));
        }
    }
}
