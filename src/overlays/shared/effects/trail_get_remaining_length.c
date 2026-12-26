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

/* The length of the way that is left along the path. */
f32 trail_get_remaining_length(TrailPath *path) {
    f32 length = distance(path->position, *(vu0_q *)((u32)path->points + (path->index << 4)));
    s32 i;

    for (i = 0; i < path->left - 1; i++) {
        length += ((Point *)((u32)path->points + ((path->index + path->count - i) % path->count << 4)))->length;
    }
    return length;
}
