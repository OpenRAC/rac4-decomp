/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

/* A closed path: its points, each with the length of its side in w. */
typedef struct {
    s32 count;
    u8 pad4[0xC];
    vu0_q points[1];
} Path;

extern f32 segment_get_point_fraction_l10(vu0_q from, vu0_q line, vu0_q point, f32 length);

/* The products of the lanes of two vectors. */
static __inline__ void multiply(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_mul(*a, *b);
}

/* The sum of two vectors. */
static __inline__ void add(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

/* The difference of two vectors. */
static __inline__ void subtract(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

/* A vector times a number. */
static __inline__ void scale_by(vu0_q *out, const vu0_q *v, f32 scale) {
    *out = vu0_scale_xyz(*v, vu0_float_x(scale));
}

/* The sum of the lanes x, y and z, in x of a vector of ones. */
static __inline__ void add_up(vu0_q *out, const vu0_q *v) {
    s32 acc;

    *out = vu0_sum_acc(*v, vu0_ones(), acc);
}

/* The way from one point to another. */
static __inline__ vu0_q way_from(vu0_q from, vu0_q to) {
    vu0_q way;

    subtract(&way, &to, &from);
    return way;
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q products, sum;

    multiply(&products, &v, &v);
    add_up(&sum, &products);
    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* How far a point is from the point at a share of the way along a line. */
static __inline__ f32 distance_at(vu0_q from, vu0_q line, f32 share, vu0_q point) {
    vu0_q along, place;

    scale_by(&along, &line, share);
    add(&place, &from, &along);
    return length_of(way_from(point, place));
}

/* Finds the place on a closed path nearest to a point, as the number of the side plus the share along it. */
f32 path_find_nearest_position_l10(Path *path, vu0_q point) {
    f32 best = 0.0f;
    f32 nearest = 1.0e8f;
    s32 i;

    for (i = 0; i < path->count; i++) {
        s32 next = 0;
        vu0_q from = ((vu0_q *)path)[1 + i];
        vu0_q line;
        f32 share;

        if (i != path->count - 1) {
            next = i + 1;
        }
        line = way_from(from, ((vu0_q *)path)[1 + next]);
        share = segment_get_point_fraction_l10(from, line, point, vec_w(from));

        if (!(share >= 1.0f)) {
            f32 distance = distance_at(from, line, share, point);

            if (distance < nearest) {
                nearest = distance;
                best = i + share;
            }
        }
    }
    return best;
}
