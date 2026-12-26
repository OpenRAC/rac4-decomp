/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    vu0_q start;
    vu0_q end;
    vu0_q pos;
    vu0_q second;
    u8 pad40[0x98 - 0x40];
    s32 level;
} Arc;

extern vu0_q vector_cubic_curve(vu0_q, vu0_q, vu0_q, vu0_q, f32);
extern vu0_q vector_random_in_box(f32);
extern s32 rand_int(s32, s32);
extern void electric_arc_ribbon_draw(u8 *, s32, vu0_q *, s32);

/* Returns a random offset of at most the given length; none for a length of zero. */
static __inline__ vu0_q random_offset(f32 range) {
    if (range == 0.0f) { /* FAKEMATCH: never true here and leaves no code; as a second mention of the constant in the loop it stops loop.c putting 1.0f back into the call. */
        return vu0_zero();
    }
    return vector_random_in_box(range);
}

/* Draws an arc as a ribbon: 12 points along the curve from one end to the other, each jittered by a
   random offset of fixed length. The empty loop is the constructor of the points. */
void electric_arc_draw(u8 *owner, Arc *arc) {
    vu0_q points[13];
    s32 i;
    s32 n;

    for (n = 12; n != -1; n--) {
    }
    for (i = 0; i < 12; i++) {
        vu0_q p = arc->pos;
        vu0_q q = arc->second;
        vu0_q jitter;

        vu0_q c = vu0_add_xyz(arc->start, p);
        vu0_q d = vu0_add_xyz(arc->end, q);
        f32 t = 11.0f;

        t = i / t;
        points[i] = vector_cubic_curve(p, q, c, d, t);
        jitter = random_offset(1.0f);
        jitter = vu0_resize_at(&jitter, 0.075f);
        points[i] = vu0_add_xyz(points[i], jitter);
    }
    if (arc->level >= 10) {
        electric_arc_ribbon_draw(owner, rand_int(64, 128), points, 13);
    } else {
        electric_arc_ribbon_draw(owner, rand_int(0, 64), points, 13);
    }
}
