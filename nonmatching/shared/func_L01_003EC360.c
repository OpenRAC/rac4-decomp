/* Not matching yet: SIZE ours 424 / disc 432 (tools/try_func.py func_L01_003EC360 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q start;
    vu0_q end;
    vu0_q pos;
    vu0_q second;
    u8 pad40[0x88 - 0x40];
    s32 x88;
} Arc;

extern vu0_q func_00473B48(vu0_q, vu0_q, vu0_q, vu0_q, f32);
extern vu0_q func_00477B90(f32);
extern s32 func_00472590(s32, s32);
extern void func_L01_003EC538(void *, s32, vu0_q *, s32);

/* Builds a jittered cubic arc of 24 points and draws it. */
void func_L01_003EC360(void *source, Arc *arc) {
    vu0_q points[25];
    s32 i;
    s32 n;

    n = 24;
    do {
    } while (--n != -1);
    for (i = 0; i < 24; i++) {
        vu0_q p = arc->pos;
        vu0_q q = arc->second;
        vu0_q jitter;

        {
            vu0_q c = vu0_add_xyz(arc->start, p);
            vu0_q d = vu0_add_xyz(arc->end, q);

            points[i] = func_00473B48(p, q, c, d, (f32)i / 23.0f);
        }
        jitter = vu0_resize(func_00477B90(1.0f), 0.075f);
        points[i] = vu0_add_xyz(points[i], jitter);
    }
    if (arc->x88 >= 7) {
        func_L01_003EC538(source, func_00472590(0x40, 0x80), points, 0x19);
    } else {
        func_L01_003EC538(source, func_00472590(0, 0x40), points, 0x19);
    }
}
