/* cflags: -mvu0-use-vf0-vf3 */
/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xC0];
    vu0_q fC0[3];
} Moby;

extern void func_00472798(vu0_q *, f32, f32);

/* Turns an object along a direction, with a random roll. */
void func_L01_003F16E8(Moby *moby, vu0_q dir) {
    vu0_q roll;
    vu0_q side;
    vu0_q *basis;

    func_00472798(&roll, 1.0f, 1.0f);
    basis = moby->fC0;
    side = vu0_cross_xyz(roll, dir, roll);
    basis[0] = side;
    basis[1] = vu0_cross_xyz(dir, side, dir);
    basis[2] = dir;
}
