/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

/* Scales four vectors of the object and its float at 0x1784 by one factor. */
void hero_scale_velocities(u8 *object, f32 factor) {
    vu0_q scale;

    scale = vu0_float_x(factor);
    *(vu0_q *)(object + 0x150) = vu0_scale_xyz(*(vu0_q *)(object + 0x150), scale);
    *(vu0_q *)(object + 0x160) = vu0_scale_xyz(*(vu0_q *)(object + 0x160), scale);
    *(vu0_q *)(object + 0x170) = vu0_scale_xyz(*(vu0_q *)(object + 0x170), scale);
    *(vu0_q *)(object + 0x130) = vu0_scale_xyz(*(vu0_q *)(object + 0x130), scale);
    *(vu0_q *)(object + 0x1A0) = vu0_scale_xyz(*(vu0_q *)(object + 0x1A0), scale);
    *(f32 *)(object + 0x1784) *= factor;
}
