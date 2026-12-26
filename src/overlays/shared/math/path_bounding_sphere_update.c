/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct PathPoints {
    s32 count;
    char _p4[0xC];
    vu0_q points[1];
} PathPoints;
typedef struct PathGroup {
    vu0_q bounding_sphere;
    PathPoints *f10;
} PathGroup;
typedef struct PathMobyVars {
    char _p0[0x100];
    PathGroup *f100;
} PathMobyVars;
typedef struct Moby {
    char _p0[0xAC];
    PathMobyVars *pvars;
} Moby;

static __inline__ s32 lower(f32 a, f32 b) {
    s32 r = a < b;
    return (u8)r;
}

static __inline__ f32 distance_squared(vu0_q a, vu0_q b) {
    vu0_q delta = vu0_sub_xyz(a, b);
    vu0_q sum[1];
    sum[0] = vu0_sum_lo_xyz(vu0_mul(delta, delta), vu0_ones());
    return vu0_read_x(sum[0]);
}

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q delta = vu0_sub_xyz(a, b);
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(delta, delta), vu0_ones()), saved));
}

static __inline__ f32 apart_squared(const vu0_q *a, const vu0_q *b) {
    return distance_squared(*a, *b);
}

static __inline__ f32 apart(const vu0_q *a, const vu0_q *b) {
    return distance(*a, *b);
}

// Gives a moby's group the sphere round its points: their middle as the centre, the largest distance from it as the radius.
// center is read before it is set, as on the disc: the sum starts from what $vf3 holds.
void path_bounding_sphere_update(Moby *moby) {
    PathMobyVars *vars = moby->pvars;
    PathPoints *points;
    vu0_q center;
    f32 radius;
    s32 i;

    if (vars == 0 || vars->f100 == 0) {
        return;
    }
    points = vars->f100->f10;
    if (points == 0) {
        return;
    }
    for (i = 0; i < points->count; i++) {
        center = vu0_add_xyz(center, points->points[i]);
    }
    if (points->count != 0) {
        center = vu0_scale_xyz(center, vu0_float_x(1.0f / points->count));
    }
    radius = 0.0f;
    for (i = 0; i < points->count; i++) {
        PathPoints *at = (PathPoints *)((s32)points + i * 16);
        if (lower(radius * radius, apart_squared(&center, at->points))) {
            radius = apart(at->points, &center);
        }
    }
    vars->f100->bounding_sphere = center;
    vars->f100->bounding_sphere = vu0_set_w(vars->f100->bounding_sphere, vu0_w_float(radius));
}
