/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 on;
} Flag;

/* Length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* Distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    return length(vu0_sub_xyz(a, b));
}

/* Point of a line at a part of its length. */
static __inline__ vu0_q point_at(vu0_q start, vu0_q way, f32 part) {
    return vu0_add_xyz(vu0_scale_xyz(way, vu0_float_x(part)), start);
}

/* Tells whether the first point is nearer to a place than the second. */
static __inline__ u8 is_nearer(const vu0_q *place, vu0_q first, vu0_q second) {
    Flag near;

    near.on = distance(first, *place) < distance(second, *place);
    return near.on;
}

/* Finds the point of a line that a sphere touches; of two equally good points the one nearer to the last
 * place. Returns how far the point is from the surface. */
f32 segment_find_sphere_contact(vu0_q *out, const vu0_q *last, const vu0_q *center, const vu0_q *start, const vu0_q *end,
                      f32 radius) {
    vu0_q way;
    vu0_q near;
    vu0_q first;
    vu0_q second;
    f32 part;
    f32 half;
    f32 gap;
    f32 gap_first;
    f32 gap_second;
    f32 from;
    f32 to;

    way = vu0_sub_xyz(*end, *start);
    {
        vu0_q saved[1];
        vu0_q sum;
        s32 acc;
        f32 square;

        sum = vu0_sum_acc(vu0_mul(way, way), vu0_ones(), acc);
        saved[0] = sum;
        square = vu0_read_x(sum);
        sum = vu0_sum_acc(vu0_mul(vu0_sub_xyz(*start, *center), way), vu0_ones(), acc);
        saved[0] = sum;
        part = -vu0_read_x(sum) / square;
        near = point_at(*start, way, part);
        gap = distance(near, *center);
    }
    if (gap < radius) {
        half = sqrt_asm(radius * radius - gap * gap);
        half = half / length(way);
        from = part - half;
        if (from < 0.0f) {
            from = 0.0f;
        } else if (from > 1.0f) {
            from = 1.0f;
        }
        to = part + half;
        if (to < 0.0f) {
            to = 0.0f;
        } else if (to > 1.0f) {
            to = 1.0f;
        }
        first = point_at(*start, way, from);
        gap_first = fabs_asm(distance(first, *center) - radius);
        if (gap_first < radius * 0.01f) {
            gap_first = 0.0f;
        }
        second = point_at(*start, way, to);
        gap_second = fabs_asm(distance(second, *center) - radius);
        if (gap_second < radius * 0.01f) {
            gap_second = 0.0f;
        }
        if (gap_first < gap_second || (gap_first == gap_second && is_nearer(last, first, second))) {
            *out = first;
            gap = gap_first;
        } else {
            *out = second;
            gap = gap_second;
        }
    } else {
        if (part < 0.0f) {
            *out = *start;
            gap = fabs_asm(distance(*out, *center) - radius);
        } else if (part > 1.0f) {
            *out = *end;
            gap = fabs_asm(distance(*out, *center) - radius);
        } else {
            *out = near;
        }
        if (gap < radius * 0.01f) {
            gap = 0.0f;
        }
    }
    return gap;
}
