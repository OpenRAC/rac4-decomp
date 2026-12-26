#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 camera_volume_find_at_point(u128 arg0, f32 arg1);

/* Returns 1 when `camera_volume_find_at_point` finds a collision shape holding the point with no margin. */
s32 point_is_inside_shape(u128 *position) {
    return camera_volume_find_at_point(*position, 0.0f) != 0;
}
