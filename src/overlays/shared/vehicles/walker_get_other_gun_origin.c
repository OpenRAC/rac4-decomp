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
vu0_q *walker_other_gun_origin_offset_ptr = &turret_mount_offset_l01;

/* Returns the point `walker_other_gun_origin_offset_ptr` points at, transformed by the moby basis and position. */
vu0_q walker_get_other_gun_origin(void *moby)
{
    PointTransform *transform = moby;
    vu0_q *local_point = walker_other_gun_origin_offset_ptr;
    vu0_q *m = transform->basis;
    vu0_q x, y, v;

    do {
        x = transform->basis[0];
    } while (0);
    v = *local_point;
    y = m[1];
    return vu0_transform_point(v, x, y, m + 2, &transform->position);
}
