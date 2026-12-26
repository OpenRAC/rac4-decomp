/* cflags: -mvu0-use-vf0-vf5 @divpad -fno-gcse */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q start, end;
    vu0_q startStep, endStep;
    u8 pad40[0x48];
    s32 f88;
} Object;

extern vu0_q vector_cubic_curve(vu0_q, vu0_q, vu0_q, vu0_q, f32);
extern vu0_q vector_random_in_box(f32);
extern s32 rand_int_pal(s32, s32);
extern void camera_facing_ribbon_draw(void *, s32, vu0_q *, s32);

/* Follow the curve between two moving ends, jitter it and draw it. */
void owned_arc_jittered_ribbon_draw(void *out, Object *object)
{
    vu0_q weight = vu0_ones();
    vu0_q points[25];
    s32 i;
    f32 range;
    vu0_q jitter;

    {
        s32 j;
        for (j = 24; j != -1; j--) {}
    }
    range = 1.0f;
    for (i = 0; i < 24; i++) {
        f32 t = 23.0f;

        t = i / t;
        points[i] = vector_cubic_curve(object->startStep, object->endStep,
                                  vu0_add_xyz(object->start, object->startStep),
                                  vu0_add_xyz(object->end, object->endStep), t);
        jitter = vector_random_in_box(range);
        jitter = vu0_resize_by(&jitter, 0.075f, weight);
        points[i] = vu0_add_xyz(points[i], jitter);
    }
    if (object->f88 >= 6)
        camera_facing_ribbon_draw(out, rand_int_pal(0x40, 0x80), points, 25);
    else
        camera_facing_ribbon_draw(out, rand_int_pal(0, 0x40), points, 25);
}
