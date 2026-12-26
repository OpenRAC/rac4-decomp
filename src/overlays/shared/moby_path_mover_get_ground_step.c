/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/level_06.h"
#include "names/levels.h"

typedef struct {
    s32 pad0[4];
    vu0_q position;
    s32 pad20[56];
} Point;

typedef struct {
    s32 path;
    s32 point;
    s32 pad8[3];
    f32 speed;
    s32 pad18[2];
    s32 index;
} Data;

typedef struct {
    s32 pad0[8];
    u8 state;
    s32 pad24[34];
    Data *data;
} Object;

extern vu0_q *level_splines[];
extern Point *moby_array;

/* The step on the ground from an object's point to the current place of its path; zero while it stands. */
vu0_q moby_path_mover_get_ground_step(Object *object) {
    Data *data = object->data;
    Point *point;
    vu0_q step;

    if ((u32)(object->state - 6) < 2 || data->speed <= 0.0f) {
        return 0;
    }
    point = &moby_array[data->point];
    step = vu0_sub_xyz(level_splines[data->path][data->index + 1], point->position);
    step = vu0_set_z(step, vu0_const_x(0));
    step = vu0_resize_xy(&step, data->speed);
    return step;
}
