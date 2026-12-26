/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u16 kind;
    u8 pad2[0xA];
    s32 index;
    vu0_q center;
} NavShape;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vector4 __attribute__((aligned(16)));

extern f32 unit_box_entry_fraction(void *);
extern f32 segment_unit_sphere_fraction(void *, const vu0_q *);
extern f32 segment_clip_unit_cylinder(void *, const Vector4 *);
extern f32 spline_segment_crossing_fraction(vu0_q, vu0_q, s32, s64);

static __inline__ f32 square_length(vu0_q v, vu0_q *saved) {
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* The vector (0, 0, 0, 0) from one pair of constants. */
static __inline__ vu0_q zero_pairs(void) {
    vu0_q pair = vu0_pair_const_q(0, 0);

    return pcpyld_asm(pair, pair);
}

/* The squared distance of a point from a shape's centre, in units of the shape's size in that direction. */
f32 shape_scaled_distance_squared(NavShape *shape, vu0_q *point, void *local_point) {
    f32 scale;
    union {
        vu0_q q;
        Vector4 v;
    } work;
    vu0_q centre;

    if (shape->kind == 1) {
        scale = unit_box_entry_fraction(local_point);
    } else if (shape->kind == 2) {
        centre = zero_pairs();
        scale = segment_unit_sphere_fraction(local_point, &centre);
    } else if (shape->kind == 3) {
        work.v.x = 0.0f;
        work.v.y = 0.0f;
        work.v.z = 0.0f;
        work.v.w = 0.0f;
        scale = segment_clip_unit_cylinder(local_point, &work.v);
    } else if (shape->kind == 4) {
        scale = spline_segment_crossing_fraction(*point, shape->center, shape->index, 1);
    } else {
        scale = 1.0f;
    }
    return square_length(vu0_scale_xyz(vu0_sub_xyz(*point, shape->center), vu0_float_x(scale)), &work.q);
}
