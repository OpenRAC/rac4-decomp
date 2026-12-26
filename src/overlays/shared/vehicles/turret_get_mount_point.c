/* cflags: -G8 -mvu0-use-vf0-vf3 -fno-schedule-insns2 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q basis[3];
} PointTransform;

extern vu0_q turret_mount_offset_l01;
vu0_q *turret_mount_point_offset_ptr = &turret_mount_offset_l01;

/* Returns a fixed local point transformed by the moby's basis and position. */
vu0_q turret_get_mount_point(void *moby)
{
    PointTransform *obj = moby;
    vu0_q *point = turret_mount_point_offset_ptr;
    vu0_q *m = obj->basis;
    vu0_q x, y, v;

    do {
        x = obj->basis[0];
    } while (0);
    v = *point;
    y = m[1];
    return vu0_transform_point(v, x, y, m + 2, &obj->position);
}
