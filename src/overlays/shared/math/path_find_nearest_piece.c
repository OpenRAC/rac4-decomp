/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    u8 pad4[0xC];
} Path;

extern s32 path_find_nearest_point(vu0_q, Path *, s32);
extern f32 segment_nearest_point_with_height(vu0_q *, vu0_q *, vu0_q *, vu0_q *, f32);

/* x + y + z of the products, stored to saved[0]; acc stands for the accumulator. */
#define sum(products, acc)                                    \
    __extension__({                                           \
        vu0_q sum_x = vu0_sum_acc(products, vu0_ones(), acc); \
        saved[0] = sum_x;                                    \
        vu0_read_x(sum_x);                                   \
    })

/* Tells whether a point lies farther along a direction than another one. */
static __inline__ s32 is_past(vu0_q point, vu0_q mark, vu0_q way) {
    vu0_q saved[1];
    s32 acc;
    vu0_q far = vu0_mul(point, way);
    vu0_q near = vu0_mul(mark, way);

    return sum(far, acc) > sum(near, acc);
}

/* Tells whether a point lies less far along a direction than another one. */
static __inline__ s32 is_before(vu0_q point, vu0_q mark, vu0_q way) {
    vu0_q saved[1];
    s32 acc;
    vu0_q far = vu0_mul(point, way);
    vu0_q near = vu0_mul(mark, way);

    return sum(far, acc) < sum(near, acc);
}

/* Finds the point of a path nearest to a place and returns the index of the piece that it lies on. */
s32 path_find_nearest_piece(vu0_q *out, Path *path, vu0_q *place) {
    s32 index = path_find_nearest_point(*place, path, 1);
    s32 count = path->count;
    vu0_q *points = (vu0_q *)path;
    vu0_q way, from;

    if (index == count - 1) {
        vu0_q end = points[index + 1];

        way = vu0_sub_xyz(end, points[index]);
        if ((u8)is_past(*place, end, way)) {
            *out = end;
            return index;
        }
        segment_nearest_point_with_height(out, place, &points[index], &points[index + 1], 0.0f);
        return count - 2;
    }
    if (index == 0) {
        vu0_q *first = &points[1];
        vu0_q *second = &points[2];
        vu0_q start = *first;

        way = vu0_sub_xyz(*second, start);
        if ((u8)is_before(*place, start, way)) {
            *out = start;
            return 0;
        }
        segment_nearest_point_with_height(out, place, first, second, 0.0f);
        return 0;
    }
    from = points[index];
    way = vu0_sub_xyz(points[index + 2], from);
    if ((u8)is_past(*place, points[index + 1], way)) {
        segment_nearest_point_with_height(out, place, &points[index + 1], &points[index + 2], 0.0f);
        return index;
    }
    segment_nearest_point_with_height(out, place, &points[index], &points[index + 1], 0.0f);
    return index - 1;
}
