/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    u8 pad4[0xC];
    vu0_q points[1];
} Path;

static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    v = vu0_mul(v, v);
    return vu0_read_x(vu0_sqrt(vu0_sum_acc(v, vu0_ones(), acc), saved));
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root;

    v = vu0_sum_xy(vu0_mul(v, v));
    root = vu0_sqrt_again(v, saved);
    return vu0_read_x(root);
}

/* Finds the point of a path that lies nearest to a place, with or without the height, or -1. */
s32 path_find_nearest_point(vu0_q place, Path *path, u8 use_height) {
    f32 best = 9999999.0f;
    s32 nearest = -1;
    f32 length;
    s32 i;

    if (path == NULL) {
        return -1;
    }
    for (i = 0; i < path->count; i++) {
        length = use_height ? length_xyz(vu0_sub_xyz(place, path->points[i])) : length_xy(vu0_sub_xyz(place, path->points[i]));
        if (length < best) {
            best = length;
            nearest = i;
        }
    }
    return nearest;
}
