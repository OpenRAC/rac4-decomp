/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Object;

typedef struct {
    vu0_q pad0[3];
    vu0_q center;
    vu0_q pad40[4];
} Volume;

extern s32 *capture_point_volume_list[];
extern Volume *level_cuboids[2];

/* Returns the squared length of a vector. */
static __inline__ f32 length_squared(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_square(v), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Returns the slot of the listed volume whose centre is nearest to the object, or -1. */
s32 capture_point_find_nearest_volume(Object *object) {
    s32 *list;
    s32 nearest = -1;
    vu0_q position;
    f32 best;
    f32 distance;
    s32 i;

    if (capture_point_volume_list[0] == 0) {
        return -1;
    }
    list = capture_point_volume_list[0];
    position = object->position;
    best = 65025.0f;
    for (i = 0; i < 64; i++) {
        if (list[i] != -1) {
            distance = length_squared(vu0_sub_xyz(position, level_cuboids[0][list[i]].center));
            if (distance < best) {
                nearest = i;
                best = distance;
            }
        }
    }
    return nearest;
}
