/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 pad0[200];
    s32 f320;
    s32 pad324[167];
    vu0_q f5C0;
    vu0_q f5D0;
    s16 f5E0;
} Data;

typedef struct {
    s32 pad0[4];
    vu0_q position;
    s32 pad20[35];
    Data *data;
} Object;

extern void func_L00_005F4188(s32, void *, s32);

/* The length of v on the ground plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_square(v));

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* Sets a point on the way from the target to the object: half the distance on the ground, at most 5 units. */
void func_L01_004B9320(Object *object) {
    Data *data = object->data;
    vu0_q target, step;
    f32 length;
    vu0_q ahead;

    data->f5D0 = 0;
    data->f5E0 = 25;
    func_L00_005F4188(data->f320, &target, 0);
    step = vu0_sub_xyz(object->position, target);
    step = vu0_set_z(step, vu0_const_x(0));
    length = length_xy(step) * 0.5f;
    ahead = vu0_resize_xy(&step, length < 5.0f ? length : 5.0f);
    data->f5C0 = vu0_add_xyz(target, ahead);
}
