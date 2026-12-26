/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    s32 ready;
    s32 pad8[2];
    vu0_q points[1];
} Path;

/* The distance between two points. */
static __inline__ f32 distance(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt_in_slot(vu0_sum_slot_xyz(vu0_square(vu0_sub_xyz(*a, *b)), vu0_ones(), saved), saved));
}

/* Notes in each point of a closed path how far the next one is. */
void path_store_segment_lengths_l10(Path *path) {
    s32 i;

    for (i = 0; i < path->count; i++) {
        s32 next = i == path->count - 1 ? 0 : i + 1;

        f32 length = distance(&path->points[i], &path->points[next]);

        path->points[i] = vu0_set_w(path->points[i], vu0_w_float(length));
    }
    path->ready = 1;
}
