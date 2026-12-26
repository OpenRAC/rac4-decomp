/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    vu0_q from_tangent;
    vu0_q to_tangent;
    vu0_q from;
    vu0_q to;
    u8 pad40[0x88 - 0x40];
    s32 timer;
} Arc;

extern vu0_q vector_cubic_curve(vu0_q, vu0_q, vu0_q, vu0_q, f32);
extern vu0_q vector_random_in_box(f32);
extern s32 rand_int(s32, s32);
extern void camera_facing_ribbon_draw(u8 *, s32, vu0_q *, s32);

/* Returns a random offset of at most the given length; none for a length of zero. */
static __inline__ vu0_q random_offset(f32 range) {
    if (range == 0.0f) { /* FAKEMATCH: never true here and leaves no code; as a second mention of the constant in the loop it stops loop.c putting 1.0f back into the call. */
        return vu0_zero();
    }
    return vector_random_in_box(range);
}

/* Draws an arc as a ribbon: 24 points along the curve from one end to the other, each jittered by a
   random offset of fixed length. The empty loop is the constructor of the points. */
void owned_arc_jittered_ribbon_draw(u8 *moby, Arc *arc) {
    vu0_q points[25];
    s32 i;
    s32 n;

    for (n = 24; n != -1; n--) {
    }
    for (i = 0; i < 24; i++) {
        vu0_q from = arc->from;
        vu0_q to = arc->to;
        vu0_q jitter;

        vu0_q control_from = vu0_add_xyz(arc->from_tangent, from);
        vu0_q control_to = vu0_add_xyz(arc->to_tangent, to);
        f32 t = 23.0f;

        t = i / t;
        points[i] = vector_cubic_curve(from, to, control_from, control_to, t);
        jitter = random_offset(1.0f);
        jitter = vu0_resize_at(&jitter, 0.075f);
        points[i] = vu0_add_xyz(points[i], jitter);
    }
    if (arc->timer >= 7) {
        camera_facing_ribbon_draw(moby, rand_int(64, 128), points, 25);
    } else {
        camera_facing_ribbon_draw(moby, rand_int(0, 64), points, 25);
    }
}
