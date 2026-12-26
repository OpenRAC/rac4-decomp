#include "common.h"

#include "vu0.h"
#include "names/levels.h"

extern f32 func_L00_005BCEC8(f32, f32);
extern void func_L01_005AAF80(u8 *, vu0_q, f32, f32, f32);

/* Calls func_L01_005AAF80 for the object with the given position, the two floats and the yaw
   from the object towards face_point. */
void moby_mover_circle_facing_point(u8 *moby, vu0_q position, vu0_q face_point, f32 arg3, f32 arg4) {
    vu0_q origin = *(vu0_q *)(moby + 0x10);

    func_L01_005AAF80(moby, position, arg3, arg4, func_L00_005BCEC8(vec_x(face_point) - vec_x(origin), vec_y(face_point) - vec_y(origin)));
}
