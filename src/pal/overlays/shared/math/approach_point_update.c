/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    s32 pad0[163];
    s32 f28C;
    s32 pad290[9];
    s32 f2B4;
    s32 pad2B8[14];
    vu0_q target;
    vu0_q f300;
    vu0_q approach_point;
} ApproachPointVars;

typedef struct {
    s32 pad0[4];
    vu0_q position;
    s32 pad20[35];
    ApproachPointVars *data;
} Object;

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_mul(v, v));

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* Sets a point on the way from the target to the object: half the ground distance from the
   target, at most 5 units. */
void approach_point_update(Object *object) {
    ApproachPointVars *data = object->data;
    vu0_q step;
    vu0_q offset;
    f32 length;

    data->f2B4 = (data->f28C * 5 + 2) / 6;
    data->f300 = 0;
    step = vu0_sub_xyz(object->position, data->target);
    step = vu0_set_z(step, vu0_const_x(0));
    length = length_xy(step) * 0.5f;
    length = length < 5.0f ? length : 5.0f;
    offset = vu0_resize_xy(&step, length);
    data->approach_point = vu0_add_xyz(data->target, offset);
}
