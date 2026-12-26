/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    s32 pad[3];
    vu0_q points[0];
} Path;

extern f32 segment_find_sphere_contact(vu0_q *, vu0_q *, vu0_q *, vu0_q *, vu0_q *, f32);

static __inline__ f32 length(const vu0_q *v) {
    vu0_q saved[2];
    vu0_q sum = vu0_reduce_xyz(vu0_square(*v), vu0_ones());

    return vu0_read_x(vu0_sqrt(sum, saved));
}

static __inline__ f32 distance(vu0_q b, vu0_q a) {
    vu0_q d = vu0_sub_xyz(a, b);

    return length(&d);
}

static __inline__ s32 closer(vu0_q *a, vu0_q *b, vu0_q *origin) {
    s32 r = distance(*origin, *a) < distance(*origin, *b);
    return (u8)r;
}

/* Returns the best segment score along a path and writes the matching point and segment index. */
f32 path_find_best_segment(vu0_q *out, vu0_q *origin, vu0_q *direction, Path *path, s32 *index, f32 scale) {
    vu0_q candidate;
    f32 best = 100000000000.0f;
    f32 score;
    s32 i;

    for (i = 0; i < path->count - 1; i++) {
        score = segment_find_sphere_contact(&candidate, origin, direction, &path->points[i], &path->points[i + 1], scale);
        if (score < best) {
            *out = candidate;
            best = score;
            if (index != NULL) {
                *index = i;
            }
        } else if (fabs_asm(score - best) < 0.1f && closer(&candidate, out, origin)) {
            *out = candidate;
            best = score;
            if (index != NULL) {
                *index = i;
            }
        }
    }
    return best;
}
