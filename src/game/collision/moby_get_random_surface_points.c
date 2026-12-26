/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec;

typedef struct {
    f32 total, near, far, side;
} Weight;

typedef struct {
    Vec position;
} Moby;

extern s32 moby_collect_volumes(void *, void *);
extern void vector_random_speed(vu0_q *, f32, f32);
extern f32 rand_range(f32, f32);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern f32 lerp_float(f32, f32, f32);
extern f32 rand_angle(void);

/* The distance of two points. */
static __inline__ f32 distance(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q weight, d;

    d = vu0_sub_xyz(*a, *b);
    weight = vu0_ones();
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(d), weight), saved));
}

/* The xyz dot product of a and b. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q weight, sum;
    f32 x;

    weight = vu0_ones();
    sum = vu0_sum_slot_xyz(vu0_mul(a, b), weight, &saved[0]);
    x = vu0_read_x(sum);
    saved[0] = sum;
    return x;
}

/* The level vector of a length at an angle. */
static __inline__ vu0_q at_angle(f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;

    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0));
}

/* Sets x, y and z of v to such a vector. */
static __inline__ void set_level(vu0_q *v, f32 angle, f32 length) {
    *v = vu0_set_xyz(*v, at_angle(angle, length));
}

/* a - b */
static __inline__ vu0_q difference(const vu0_q *a, const vu0_q *b) {
    vu0_q start = *b;
    return vu0_sub_xyz(*a, start);
}

/* Sets v to the direction from b to a. */
static __inline__ void set_direction(vu0_q *v, const vu0_q *a, const vu0_q *b) {
    vu0_q *axis = v;
    *v = difference(a, b);
    ((f32 *)v)[3] = 0.0f;
    vu0_normalize(axis);
}

/* Fills out with count random points on the surface of the collision shapes of an object, of those that the mask picks: a shape is
 * a sphere or a capsule with a radius at each end, and one is chosen by its area for each point. Without a usable shape the points lie on
 * the object's bounding sphere and the result is 0. */
s32 moby_get_random_surface_points(Moby *moby, vu0_q *points_out, s32 point_count, s32 mask) {
    Weight weights[64];
    s32 count;
    vu0_q *points, *a, *b;
    f32 total_weight, choice, part, near, far, first, last;
    s32 i, j, k, n;

    if (moby == 0 || points_out == 0) {
        return 0;
    }
    count = moby_collect_volumes(moby, (void *)0x70000000);
    points = (vu0_q *)0x70000000;
    if ((u32)(count - 1) >= 64 || mask == 0 || !(mask & (0xFFFFFFFFu << (32 - count) >> (32 - count)))) {
        for (n = 0; n < point_count; n++) {
            f32 size = moby->position.w * 0.0009765625f;

            vector_random_speed(&points_out[n], size, size);
            points_out[n] = vu0_add_xyz(points_out[n], vu0_scale_xyz(*(vu0_q *)&moby->position, vu0_lit_x(0.0009765625f)));
        }
        return 0;
    }
    total_weight = 0.0f;
    for (i = 0; i < count; i++) {
        weights[i].total = 0.0f;
        if (mask >> i & 1) {
            vu0_q *from = &points[i * 2];
            vu0_q *to = &points[i * 2 + 1];
            f32 begin = vu0_lane_w(*from);
            f32 end = vu0_lane_w(*to);

            if (end == 0.0f) {
                weights[i].near = begin * 12.566371f * begin;
                weights[i].total += weights[i].near;
            } else {
                f32 middle = (begin + end) * 0.5f;

                weights[i].near = begin * 6.2831855f * begin;
                weights[i].far = end * 6.2831855f * end;
                weights[i].total = weights[i].total + weights[i].near + weights[i].far;
                weights[i].side = distance(from, to) * 3.1415927f * 2.0f * middle;
                weights[i].total += weights[i].side;
            }
            total_weight += weights[i].total;
        }
    }
    for (j = 0; j < point_count; j++) {
        choice = rand_range(0.0f, total_weight);
        for (k = 0; k < count; k++) {
            if (choice < weights[k].total) {
                break;
            }
            choice -= weights[k].total;
        }
        a = &points[k * 2];
        first = vu0_lane_w(*a);
        b = &points[k * 2 + 1];
        last = vu0_lane_w(*b);
        if (last == 0.0f) {
            vector_random_speed(&points_out[j], first, first);
            points_out[j] = vu0_add_xyz(points_out[j], *a);
        } else {
            near = weights[k].near;
            far = weights[k].far;
            part = rand_range(0.0f, weights[k].total);
            if (part < near) {
                vector_random_speed(&points_out[j], first, first);
                if (dot(vu0_sub_xyz(*b, *a), points_out[j]) > 0.0f) {
                    points_out[j] = vu0_scale_xyz(points_out[j], vu0_lit_x(-1.0f));
                }
                points_out[j] = vu0_add_xyz(points_out[j], *a);
            } else if (part - near < far) {
                vector_random_speed(&points_out[j], last, last);
                if (dot(vu0_sub_xyz(*b, *a), points_out[j]) < 0.0f) {
                    points_out[j] = vu0_scale_xyz(points_out[j], vu0_lit_x(-1.0f));
                }
                points_out[j] = vu0_add_xyz(points_out[j], *b);
            } else {
                vu0_q m[3];
                vu0_q center;
                f32 along = rand_range(0.0f, 1.0f);
                f32 radius;

                set_direction(&m[2], b, a);
                if (((f32 *)&m[2])[2] < 1.0f) {
                    set_level(&m[0], angle_add(math_atan2(((f32 *)&m[2])[0], ((f32 *)&m[2])[1]), 1.5707964f), 1.0f);
                } else {
                    vu0_q xy = vu0_xy_const(0x3F800000, 0);

                    m[0] = vu0_join(xy, vu0_z_const(0));
                }
                ((s32 *)&m[0])[3] = 0;
                m[1] = vu0_cross_xyz(m[2], m[0], m[2]);
                ((s32 *)&m[1])[3] = 0;
                center = vector_lerp(*a, *b, along);
                center = vu0_set_w(center, vu0_w_bits(0x3F800000));
                radius = lerp_float(vu0_lane_w(*a), vu0_lane_w(*b), along);
                set_level(&points_out[j], rand_angle(), radius);
                points_out[j] = vu0_turn(points_out[j], m);
                points_out[j] = vu0_add_xyz(points_out[j], center);
            }
        }
    }
    return 1;
}
