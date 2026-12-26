#include "common.h"

#include "vu0.h"
#include "names/levels.h"

extern f32 func_L00_005BCEC8(f32, f32);
extern void func_L00_005F53C8(u8 *, vu0_q, s32, f32, f32);

/* Calls func_L00_005F53C8 for the object with the given position, mode 0, the float passed in
   and the yaw from the object towards face_point. */
void moby_mover_walk_to_facing_point(u8 *moby, vu0_q position, vu0_q face_point, f32 fparg0) {
    vu0_q origin = *(vu0_q *)(moby + 0x10);
    func_L00_005F53C8(moby, position, 0, fparg0,
                      func_L00_005BCEC8(vec_x(face_point) - vec_x(origin), vec_y(face_point) - vec_y(origin)));
}
