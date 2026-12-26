/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x12];
    s16 count;
    u8 pad14[0xC];
    s32 *shapes;
    u8 pad24[0xC];
} Zone;

typedef struct {
    u8 pad0[0x20];
    Zone zones[1];
} ZoneTable;

typedef struct {
    vu0_q side;
    u8 pad10[0x70];
} Shape;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[0x180];
    f32 low;
    f32 high;
    u8 pad188[0x1D0 - 0x188];
    s32 zone;
    u8 pad1D4[0x2A0 - 0x1D4];
    vu0_q velocity;
} Vars;

extern ZoneTable *D_00222D18;
extern Shape *level_cuboids;
extern s32 cuboid_contains_point(const vu0_q *position, s32 shape, vu0_q *contact);

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The vector scaled to length 1. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;
    vu0_q *p = &r;

    *p = v;
    vu0_normalize(p);
    return r;
}

/* Moves a position along a normal. */
static __inline__ void move_along(vu0_q *position, const vu0_q *normal, f32 distance) {
    *position = vu0_add_xyz(*position, vu0_scale_here(*normal, vu0_float_x(distance)));
}

/* The up axis. */
static __inline__ vu0_q up_axis(void) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    return up[0];
}

/* Whether a is below b. */
static __inline__ s32 less(f32 a, f32 b) {
    s32 result = 1;

    if (!(a < b)) {
        result = 0;
    }
    return (u8)result;
}

/* Keeps a moby between two heights and pushes it out of the shapes of its zone. */
void hover_ship_push_off_bounds(Moby *moby, Vars *vars) {
    vu0_q unit, way;
    vu0_q contact;
    vu0_q total;
    Zone *zone;
    f32 height = vu0_lane_z(moby->position);
    f32 push;
    f32 weight;
    f32 speed;
    s32 i;
    s32 count;

    push = 0.0f;
    if (less(vars->low - 5.0f, height)) {
        if (less(vars->low, height)) {
            push = -1.0f;
        } else {
            push = -(1.0f - (vars->low - height) / 5.0f);
        }
    } else if (less(height, vars->high + 5.0f)) {
        if (less(height, vars->high)) {
            push = 1.0f;
        } else {
            push = 1.0f - (height - vars->high) / 5.0f;
        }
    }
    if (push != 0.0f) {
        way = vu0_scale_xyz(up_axis(), vu0_float_x(push * 0.10000001f));
        moby->position = vu0_add_xyz(moby->position, way);
        speed = dot(vars->velocity, up_axis());
        if (speed * push < 0.0f) {
            push *= push;
            speed *= push;
            vars->velocity = vu0_sub_xyz(vars->velocity, vu0_scale_xyz(up_axis(), vu0_float_x(speed)));
        }
    }
    zone = &D_00222D18->zones[vars->zone];
    qzero_r(&total);
    count = 0;
    weight = 0.0f;
    for (i = 0; i < zone->count; i++) {
        s32 index = zone->shapes[i];
        Shape *shape = &level_cuboids[index];

        if (cuboid_contains_point(&moby->position, index, &contact)) {
            f32 depth = 1.0f - (vu0_lane_x(contact) * 0.5f + 0.5f);
            f32 amount;

            unit = unit_of(shape->side);
            amount = depth;
            way = unit;
            if (depth >= 0.9f) {
                speed = dot(way, vars->velocity);
                if (speed < 0.0f) {
                    way = vu0_scale_here(way, vu0_float_x(speed));
                    vars->velocity = vu0_sub_xyz(vars->velocity, way);
                }
            }
            total = vu0_add_xyz(total, vu0_scale_here(unit, vu0_float_x(amount)));
            weight += amount;
            count++;
        }
    }
    if (count != 0) {
        vu0_normalize(&total);
        weight /= count;
        move_along(&moby->position, &total, weight * 0.10000001f);
        way = total;
        speed = dot(vars->velocity, way);
        if (speed < 0.0f) {
            weight *= weight;
            speed *= weight;
            vars->velocity = vu0_sub_xyz(vars->velocity, vu0_scale_here(way, vu0_float_x(speed)));
        }
    }
}
