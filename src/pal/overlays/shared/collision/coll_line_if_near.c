/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 coll_test_line(u8 *, u8 *, s32, s32, s32);

/* Runs the line test `coll_test_line` between two points less than 64 units apart and returns its
   result; returns 0 without testing when they are farther apart. */
s32 coll_line_if_near(u8 *from, u8 *to, s32 flags, s32 arg3, s32 arg4) {
    union { vu0_q q; f32 x; } slot0;
    s32 result;
    vu0_q start;
    vu0_q end;
    vu0_q offset;
    s32 hit;

    start = *(vu0_q *)(from);
    end = *(vu0_q *)(to);
    offset = vu0_sub_xyz(end, start);
    slot0.q = vu0_dot_xyz(offset, offset);
    if ((vec_x(slot0.q) < 4096.0f) == 0) {
        result = 0;
    } else {
        hit = coll_test_line(from, to, flags, arg3, arg4);
        result = hit;
    }
    return result;
}
