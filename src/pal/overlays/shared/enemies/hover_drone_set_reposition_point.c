/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    s32 pad0[200];
    s32 target;
    s32 pad324[167];
    vu0_q reposition_point;
    vu0_q f5D0;
    s16 f5E0;
} DroneRepositionVars;

typedef struct {
    s32 pad0[4];
    vu0_q position;
    s32 pad20[35];
    DroneRepositionVars *data;
} Object;

extern void moby_get_aim_point(s32, void *, s32);

/* The length of v on the ground plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_square(v));

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* Sets a point on the way from the target to the object: half the distance on the ground, at most 5 units. */
void hover_drone_set_reposition_point(Object *object) {
    DroneRepositionVars *data = object->data;
    vu0_q target, step;
    f32 length;
    vu0_q ahead;

    data->f5D0 = 0;
    data->f5E0 = 25;
    moby_get_aim_point(data->target, &target, 0);
    step = vu0_sub_xyz(object->position, target);
    step = vu0_set_z(step, vu0_const_x(0));
    length = length_xy(step) * 0.5f;
    ahead = vu0_resize_xy(&step, length < 5.0f ? length : 5.0f);
    data->reposition_point = vu0_add_xyz(target, ahead);
}
