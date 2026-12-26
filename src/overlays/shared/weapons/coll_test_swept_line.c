/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);

/* The way from one point to another. */
static __inline__ vu0_q motion(vu0_q to, const vu0_q *from)
{
    return vu0_sub_xyz(to, *from);
}

/* Tests a swept line for hits, stepping between the old and new positions of its two ends. */
s32 coll_test_swept_line(vu0_q newStart, vu0_q newEnd, vu0_q oldStart, vu0_q oldEnd, void *skipMoby, s32 damageInfo, s32 steps)
{
    vu0_q lineStart;
    vu0_q lineEnd;
    vu0_q startMotion;
    vu0_q endMotion;
    f32 step = 1.0f / (f32)steps;
    f32 t = step;
    s32 i;

    startMotion = motion(newStart, &oldStart);
    endMotion = motion(newEnd, &oldEnd);
    for (i = 0; i < steps; i++) {
        lineStart = vu0_scale_xyz(startMotion, vu0_float_x(t));
        lineEnd = vu0_scale_xyz(endMotion, vu0_float_x(t));
        lineStart = vu0_add_xyz(lineStart, oldStart);
        lineEnd = vu0_add_xyz(lineEnd, oldEnd);
        if (coll_test_line(&lineStart, &lineEnd, 0, skipMoby, damageInfo) != 0) {
            return 1;
        }
        t += step;
    }
    return 0;
}
