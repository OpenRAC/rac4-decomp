/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q start;
    vu0_q end;
    vu0_q pos;
    vu0_q second;
    u8 pad40[0x88 - 0x40];
    s32 level;
} Arc;

extern vu0_q func_00473B48(vu0_q, vu0_q, vu0_q, vu0_q, f32);
extern vu0_q func_00477B90(f32);
extern s32 func_00472590(s32, s32);
extern void func_L01_003EC538(u8 *, s32, vu0_q *, s32);

/* Returns a random offset of at most the given length; none for a length of zero. */
static __inline__ vu0_q random_offset(f32 range) {
    if (range == 0.0f) { /* FAKEMATCH: never true here and leaves no code; as a second mention of the constant in the loop it stops loop.c putting 1.0f back into the call. */
        return vu0_zero();
    }
    return func_00477B90(range);
}

/* Draws an arc as a ribbon: 24 points along the curve from one end to the other, each jittered by a
   random offset of fixed length. The empty loop is the constructor of the points. */
void func_L01_003EC360(u8 *owner, Arc *arc) {
    vu0_q points[25];
    s32 i;
    s32 n;

    for (n = 24; n != -1; n--) {
    }
    for (i = 0; i < 24; i++) {
        vu0_q p = arc->pos;
        vu0_q q = arc->second;
        vu0_q jitter;

        vu0_q c = vu0_add_xyz(arc->start, p);
        vu0_q d = vu0_add_xyz(arc->end, q);
        f32 t = 23.0f;

        t = i / t;
        points[i] = func_00473B48(p, q, c, d, t);
        jitter = random_offset(1.0f);
        jitter = vu0_resize_at(&jitter, 0.075f);
        points[i] = vu0_add_xyz(points[i], jitter);
    }
    if (arc->level >= 7) {
        func_L01_003EC538(owner, func_00472590(64, 128), points, 25);
    } else {
        func_L01_003EC538(owner, func_00472590(0, 64), points, 25);
    }
}
