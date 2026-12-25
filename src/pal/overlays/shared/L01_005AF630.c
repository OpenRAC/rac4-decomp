#include "common.h"
#include "vu0.h"

extern f32 func_00454208(f32, f32);
extern void func_004801E8(u8 *, vu0_q, s32, f32, f32);

/* Forward position and planar angle from moby+0x10 to face_point into func_004801E8 with mode 0. */
void func_L01_005AF630(u8 *moby, vu0_q position, vu0_q face_point, f32 arg3) {
    vu0_q origin = *(vu0_q *)(moby + 0x10);

    func_004801E8(moby, position, 0, arg3, func_00454208(vec_x(face_point) - vec_x(origin), vec_y(face_point) - vec_y(origin)));
}
