/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s32 pad0[12];
    vu0_q position;
    s32 pad40[16];
} Point;

typedef struct {
    s32 pad0[68];
    s32 point;
} Data;

typedef struct {
    s32 pad0[4];
    vu0_q position;
    s32 pad20[35];
    Data *data;
    s32 padB0[4];
    vu0_q forward;
} Object;

extern Point *level_cuboids;
extern f32 collision_ground_height(vu0_q position, s32, s32, f32, f32);

/* The position of an object's point, or of the ground 7.5 units ahead of it when it has none. */
void timed_turner_get_focus_point(Object *object, vu0_q *out) {
    s32 index = object->data->point;

    if (index >= 0) {
        *out = level_cuboids[index].position;
    } else {
        vu0_q ahead = object->forward;
        f32 height;

        ahead = vu0_resize_at(&ahead, 7.5f);
        *out = vu0_add_xyz(object->position, ahead);
        height = collision_ground_height(*out, 0, 0, 0.5f, 32.0f);
        *out = vu0_set_z(*out, vu0_float_x(height));
    }
}
