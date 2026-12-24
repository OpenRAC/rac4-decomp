/* Not matching yet: SIZE ours 416 / disc 432 (tools/try_func.py func_00429408 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q start;
    vu0_q end;
    vu0_q startHandle;
    vu0_q endHandle;
    u8 pad40[0x58];
    s32 level;
} Arc;

extern vu0_q func_00473B48(f32, vu0_q, vu0_q, vu0_q, vu0_q);
extern vu0_q func_00477B90(f32);
extern s32 func_00472590(s32, s32);
extern void func_004295E0(void *, s32, vu0_q *, s32);

/* Builds a jittered bezier arc of twelve points from the emitter's ends and draws it as a ribbon. */
void func_00429408(void *owner, Arc *arc) {
    vu0_q points[13];
    s32 i;
    s32 n;

    for (n = 12; n != -1; n--) {}
    for (i = 0; i < 12; i++) {
        f32 t = 11.0f;

        t = i / t;
        points[i] = func_00473B48(t, arc->startHandle, arc->endHandle,
                                  vu0_add_xyz(arc->start, arc->startHandle),
                                  vu0_add_xyz(arc->end, arc->endHandle));
        {
            vu0_q jitter = vu0_resize(func_00477B90(1.0f), 0.075f);
            points[i] = vu0_add_xyz(points[i], jitter);
        }
    }
    if (arc->level >= 10) {
        func_004295E0(owner, func_00472590(0x40, 0x80), points, 13);
    } else {
        func_004295E0(owner, func_00472590(0, 0x40), points, 13);
    }
}
