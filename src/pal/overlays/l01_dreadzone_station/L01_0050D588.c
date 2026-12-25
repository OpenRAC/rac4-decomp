/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} Moby;

extern void func_00472FB8(vu0_q *, f32, f32);
extern void func_L01_005D2EA0(vu0_q *, vu0_q *, s32, f32);

/* Spawn two particles just above the moby, each with a random direction. */
void func_L01_0050D588(Moby *moby) {
    vu0_q at;
    vu0_q speed;
    s32 i;
    vu0_q half;

    half = vu0_const_x(0x3F000000);
    for (i = 0; i < 2; i++) {
        func_00472FB8(&at, 3.0f, 3.0f);
        speed = vu0_resize_copy(at, -0.060000002f);
        at = vu0_add_z(at, half);
        at = vu0_add_xyz(at, moby->pos);
        func_L01_005D2EA0(&at, &speed, 0x25, 0.0f);
    }
}
