/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

extern f32 func_004539F0(f32, f32);
extern f32 func_00475C68(f32, f32, s32);

/* The heading of a point in the hero's own axes. */
f32 func_0051FC38(u8 *hero, const vu0_q *point, s32 arg2) {
    const vu0_q *m = (vu0_q *)(hero + 0x60);
    vu0_q v[1];

    v[0] = vu0_turn4(*point, m);
    return func_00475C68(func_004539F0(vec_x(v[0]), vec_y(v[0])), 0.0f, arg2);
}
