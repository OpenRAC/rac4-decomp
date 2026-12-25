/* cflags: -mvu0-use-vf0-vf5 @divpad -fno-gcse */
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    vu0_q start, end;
    vu0_q startStep, endStep;
    u8 pad40[0x58];
    s32 f98;
} Object;

extern vu0_q vector_cubic_curve(vu0_q, vu0_q, vu0_q, vu0_q, f32);
extern vu0_q func_004784B8(f32);
extern s32 func_00472E70(s32, s32);
extern void func_00429848(void *, s32, vu0_q *, s32);

/* Follow the curve between two moving ends, jitter it and draw it. */
void func_00429670(void *out, Object *object)
{
    vu0_q weight = vu0_ones();
    vu0_q points[13];
    s32 i;
    f32 range;
    vu0_q jitter;

    {
        s32 j;
        for (j = 12; j != -1; j--) {}
    }
    range = 1.0f;
    for (i = 0; i < 12; i++) {
        f32 t = 11.0f;

        t = i / t;
        points[i] = vector_cubic_curve(object->startStep, object->endStep,
                                  vu0_add_xyz(object->start, object->startStep),
                                  vu0_add_xyz(object->end, object->endStep), t);
        jitter = func_004784B8(range);
        jitter = vu0_resize_by(&jitter, 0.075f, weight);
        points[i] = vu0_add_xyz(points[i], jitter);
    }
    if (object->f98 >= 8)
        func_00429848(out, func_00472E70(0x40, 0x80), points, 13);
    else
        func_00429848(out, func_00472E70(0, 0x40), points, 13);
}
