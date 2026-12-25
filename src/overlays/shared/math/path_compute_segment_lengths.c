/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    s32 lengths_done;
    u8 pad8[8];
    vu0_q points[1];
} Path;

extern Path *level_splines[];

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q offset = vu0_sub_xyz(a, b);
    s32 acc;

    offset = vu0_mul(offset, offset);
    return vu0_read_x(vu0_sqrt(vu0_sum_acc(offset, vu0_ones(), acc), saved));
}

/* Stores the distance to the next point in the w of every point of a path, once unless told to do it again. */
void path_compute_segment_lengths(s32 index, s32 force) {
    Path *path;
    f32 length;
    s32 i;

    if (index != -1) {
        path = level_splines[index];
        if (path->lengths_done == 0 || force) {
            for (i = 0; i < path->count - 1; i++) {
                length = distance(path->points[i], ((vu0_q *)path)[(i + 1) % path->count + 1]);
                path->points[i] = vu0_set_w(path->points[i], vu0_w_float(length));
            }
            path->lengths_done = 1;
        }
    }
}
