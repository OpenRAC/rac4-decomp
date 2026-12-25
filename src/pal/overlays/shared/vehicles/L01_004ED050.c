/* cflags: -G8 -mvu0-use-vf0-vf3 -fno-schedule-insns2 */
#include "vu0.h"

typedef struct {
    u8 pad[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q basis[3];
} PointTransform;

extern vu0_q D_L01_002225A0;
vu0_q *D_L01_002225B0 = &D_L01_002225A0;

/* Returns the point D_L01_002225B0 points at, transformed by the moby basis and position. */
vu0_q func_L01_004ED050(void *moby)
{
    PointTransform *transform = moby;
    vu0_q *local_point = D_L01_002225B0;
    vu0_q *m = transform->basis;
    vu0_q x, y, v;

    do {
        x = transform->basis[0];
    } while (0);
    v = *local_point;
    y = m[1];
    return vu0_transform_point(v, x, y, m + 2, &transform->position);
}
