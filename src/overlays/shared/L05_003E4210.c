/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[8];
    f32 f8;
    f32 fC;
    vu0_q position;
} Source;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xBC - 0x20];
    s16 kind;
    u8 padBE[2];
    vu0_q axis[2];
} Zone;

/* Whether the first point is below the second. */
static __inline__ s32 is_below(vu0_q a, vu0_q b) {
    s32 below = 1;

    if (!(vec_z(a) < vec_z(b))) {
        below = 0;
    }
    return (u8)below;
}

/* A dot product. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The square of the distance between two points, seen from above. */
static __inline__ f32 distance2_xy(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q v = vu0_sub_xyz(a, b);

    v = vu0_sum_xy(vu0_mul(v, v));
    saved[0] = v;
    return vu0_read_x(v);
}

/* Whether an offset from a zone lies within its box, given by two axes. */
static __inline__ s32 is_inside(vu0_q to, const Zone *zone) {
    s32 inside = 0;
    const vu0_q *axes = zone->axis;

    if (fabs_asm(dot(to, axes[0])) < 8.0f && fabs_asm(dot(to, axes[1])) < 6.5f) {
        inside = 1;
    }
    return (u8)inside;
}

/* How strongly a source is caught. */
static __inline__ f32 strength(const Source *source) {
    return (source->f8 + source->fC) * 0.0009765625f + 0.6f;
}

/* The strength with which a zone catches a source, 0 when it does not: the source must be below the zone and within its box,
   or near its mouth. */
f32 func_L05_003E4210(Zone *zone, Source *source) {
    if (is_below(source->position, zone->position)) {
        if (zone->kind == 0x2607) {
            if (is_inside(vu0_sub_xyz(source->position, zone->position), zone)) {
                return strength(source);
            }
        } else {
            if (distance2_xy(source->position, vu0_sub_xyz(zone->position, vu0_scale_xyz(zone->axis[1], vu0_const_x(0x40800000)))) < 64.0f) {
                return strength(source);
            }
        }
    }
    return 0.0f;
}
