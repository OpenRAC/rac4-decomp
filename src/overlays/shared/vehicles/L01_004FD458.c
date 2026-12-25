/* cflags: -G8 -mvu0-use-vf0-vf3 -fno-schedule-insns2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q basis[3];
} PointTransform;

extern vu0_q D_L01_00222650;
vu0_q *D_L01_002225B0 = &D_L01_00222650;

/* Returns a fixed local point transformed by the moby's basis and position. */
vu0_q func_L01_004FD458(void *moby)
{
    PointTransform *obj = moby;
    vu0_q *point = D_L01_002225B0;
    vu0_q *m = obj->basis;
    vu0_q x, y, v;

    do {
        x = obj->basis[0];
    } while (0);
    v = *point;
    y = m[1];
    return vu0_transform_point(v, x, y, m + 2, &obj->position);
}
