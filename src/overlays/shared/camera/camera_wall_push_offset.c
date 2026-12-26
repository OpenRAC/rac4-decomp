/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    s32 pad0[20];
    vu0_q position;
} Camera;

typedef struct {
    s32 pad0[28];
    u8 *data;
} Object;

/* Pulls a position to a length from its anchor, then returns the offset of a point at a length from the object. */
void camera_wall_push_offset(Object *object, vu0_q *out, vu0_q *position, const vu0_q *anchor, const vu0_q *origin, f32 pull, f32 reach) {
    Camera *part = (Camera *)(object->data + 0x60);
    vu0_q from_anchor = vu0_sub_xyz(*position, *anchor);
    vu0_q step = vu0_resize_vmove(from_anchor, pull);

    *position = vu0_add_xyz(*position, step);
    step = vu0_sub_xyz(*position, part->position);
    step = vu0_resize_at(&step, reach);
    *out = vu0_sub_xyz(vu0_add_xyz(part->position, step), *origin);
}
