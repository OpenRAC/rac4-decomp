#include "common.h"
#include "vu0.h"
#include "names/levels.h"

extern f32 func_L00_005BCEC8(f32, f32);
extern void func_L00_005F53C8(u8 *, vu0_q, s32, f32, f32);

/* Calls func_L00_005F53C8 for the object at its own position with mode 0 and the yaw towards
   face_point. */
void moby_mover_turn_to_point(u8 *moby, vu0_q face_point) {
    vu0_q position = *(vu0_q *)(moby + 0x10);

    func_L00_005F53C8(moby, position, 0, 0.0f, func_L00_005BCEC8(vec_x(face_point) - vec_x(position), vec_y(face_point) - vec_y(position)));
}
