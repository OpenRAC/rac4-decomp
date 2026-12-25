/* cflags: @divpad -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    vu0_q from;
    vu0_q to;
    vu0_q fromControl;
    vu0_q toControl;
    u8 pad40[0x98 - 0x40];
    s32 level;
} Arc;

s32 D_L01_00221238 = 8;
extern vu0_q vector_cubic_curve(vu0_q, vu0_q, vu0_q, vu0_q, f32);
extern vu0_q func_004784B8(f32);
extern s32 func_00472E70(s32, s32);
extern void func_L01_00425838(u8 *, s32, vu0_q *, s32);

/* Returns a random offset of at most the given length; none for a length of zero. */
static __inline__ vu0_q random_offset(f32 range) {
    if (range == 0.0f) { /* FAKEMATCH: never true here and leaves no code; as a second mention of the constant in the loop it stops loop.c putting 1.0f back into the call. */
        return vu0_zero();
    }
    return func_004784B8(range);
}

/* Draws an arc as a ribbon: points along the curve from one end to the other, each jittered by a
   random offset of fixed length. The word in the frame and the empty loop are the constructor of the
   points. */
void func_L01_004250A8(u8 *owner, Arc *arc) {
    s32 last[4];
    vu0_q points[D_L01_00221238 + 1];
    s32 i;
    s32 n;
    vu0_q jitter;

    last[0] = D_L01_00221238;
    for (n = last[0]; n != -1; n--) {
    }
    for (i = 0; i < D_L01_00221238; i++) {
        points[i] = vector_cubic_curve(arc->fromControl, arc->toControl, vu0_add_xyz(arc->from, arc->fromControl),
                                  vu0_add_xyz(arc->to, arc->toControl), (f32)i / (D_L01_00221238 - 1));
        jitter = random_offset(1.0f);
        jitter = vu0_resize_at(&jitter, 0.075f);
        points[i] = vu0_add_xyz(points[i], jitter);
    }
    if (arc->level >= 8) {
        func_L01_00425838(owner, func_00472E70(64, 128), points, D_L01_00221238 + 1);
    } else {
        func_L01_00425838(owner, func_00472E70(0, 64), points, D_L01_00221238 + 1);
    }
}
