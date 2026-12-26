/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    f32 x, y, z;
    f32 length;
} Point;

typedef struct {
    s32 f0;
    Point *points;
    s32 f8;
    s32 count;
    s32 left;
    s32 index;
    u8 pad18[0x18];
    vu0_q position;
} TrailPath;

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(vu0_sub_xyz(a, b)), vu0_ones(), acc), saved));
}

/* Tells whether the way along the path is at least as long as a limit. */
s32 path_is_at_least_length(s32 unused, TrailPath *path, f32 limit) {
    Point *point;
    f32 length;
    s32 i;

    point = &path->points[path->index];
    length = distance(path->position, *(vu0_q *)point);
    if (length >= limit) {
        return 1;
    }
    for (i = 0; i < path->left; i++) {
        point = &path->points[(path->index + path->count - i) % path->count];
        length += point->length;
        if (length >= limit) {
            return 1;
        }
    }
    return 0;
}
