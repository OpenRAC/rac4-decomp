#include "common.h"
#include "vu0.h"
#include "names/levels.h"

extern f32 func_L00_005BCEC8(f32, f32);
extern void func_L00_005F53C8(u8 *, vu0_q, s32, f32, f32);

/* Calls func_L00_005F53C8 for the object with the given position, mode 1, the float passed in
   and the yaw from the object towards that position. */
void moby_move_toward_point(u8 *moby, vu0_q position, f32 arg2) {
    vu0_q origin = *(vu0_q *)(moby + 0x10);
    f32 x1 = vec_x(position);
    f32 y0 = vec_y(origin);
    f32 x0 = vec_x(origin);
    f32 y1 = vec_y(position);

    func_L00_005F53C8(moby, position, 1, arg2, func_L00_005BCEC8(x1 - x0, y1 - y0));
}
