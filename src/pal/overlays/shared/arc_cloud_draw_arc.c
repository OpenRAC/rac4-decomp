/* cflags: @divpad -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q from;
    vu0_q to;
    vu0_q fromControl;
    vu0_q toControl;
    u8 pad40[0x98 - 0x40];
    s32 level;
} Arc;

s32 arc_cloud_segment_count = 8;
extern vu0_q vector_cubic_curve(vu0_q, vu0_q, vu0_q, vu0_q, f32);
extern vu0_q vector_random_in_box(f32);
extern s32 rand_int_pal(s32, s32);
extern void draw_ribbon_along_points(u8 *, s32, vu0_q *, s32);

/* Returns a random offset of at most the given length; none for a length of zero. */
static __inline__ vu0_q random_offset(f32 range) {
    if (range == 0.0f) { /* FAKEMATCH: never true here and leaves no code; as a second mention of the constant in the loop it stops loop.c putting 1.0f back into the call. */
        return vu0_zero();
    }
    return vector_random_in_box(range);
}

/* Draws an arc as a ribbon: points along the curve from one end to the other, each jittered by a
   random offset of fixed length. The word in the frame and the empty loop are the constructor of the
   points. */
void arc_cloud_draw_arc(u8 *owner, Arc *arc) {
    s32 last[4];
    vu0_q points[arc_cloud_segment_count + 1];
    s32 i;
    s32 n;
    vu0_q jitter;

    last[0] = arc_cloud_segment_count;
    for (n = last[0]; n != -1; n--) {
    }
    for (i = 0; i < arc_cloud_segment_count; i++) {
        points[i] = vector_cubic_curve(arc->fromControl, arc->toControl, vu0_add_xyz(arc->from, arc->fromControl),
                                  vu0_add_xyz(arc->to, arc->toControl), (f32)i / (arc_cloud_segment_count - 1));
        jitter = random_offset(1.0f);
        jitter = vu0_resize_at(&jitter, 0.075f);
        points[i] = vu0_add_xyz(points[i], jitter);
    }
    if (arc->level >= 8) {
        draw_ribbon_along_points(owner, rand_int_pal(64, 128), points, arc_cloud_segment_count + 1);
    } else {
        draw_ribbon_along_points(owner, rand_int_pal(0, 64), points, arc_cloud_segment_count + 1);
    }
}
