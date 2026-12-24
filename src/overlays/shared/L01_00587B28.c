/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x70];
    f32 f70;
} Moby;

extern vu0_q *func_0046F4A8(Moby *, s32);

/* Gives a direction of the object, scaled by the object's own size. */
void func_L01_00587B28(Moby *moby, s32 index, vu0_q *out) {
    f32 scale = moby->f70 * (1.0f / 1024.0f);

    *out = vu0_scale_xyz(*func_0046F4A8(moby, index), vu0_float_x(scale));
}
