/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x250];
    vu0_q axis;
    u8 pad260[0x10];
    vu0_q normal;
    u8 pad280[0x2659 - 0x280];
    u8 mode;
} Obj;

/* Projects the vector onto the plane set by the object's mode: flat ground, its free axis or its stored normal. */
void hero_project_to_ground_plane(Obj *obj, vu0_q *out, vu0_q *in) {
    vu0_q saved[3];

    switch (obj->mode) {
    case 0:
        *out = *in;
        *out = vu0_set_z(*out, vu0_const_x(0));
        break;
    case 1: {
        vu0_q axis, ones, weight, sum, v, unit, dot;

        axis = obj->axis;
        ones = vu0_ones();
        weight = vu0_copy(ones);
        sum = vu0_sum_slot_xyz(vu0_square(axis), ones, &saved[0]);
        vu0_unit_direction(&saved[2], &saved[0], &saved[1], sum, axis);
        v = *in;
        unit = saved[2];
        dot = vu0_reduce_xyz(vu0_mul(unit, v), weight);
        saved[0] = dot;
        *out = vu0_sub_xyz(v, vu0_scale_xyz(unit, vu0_float_x(vec_x(dot))));
        break;
    }
    case 2: {
        vu0_q normal, v, dot;

        normal = obj->normal;
        v = *in;
        dot = vu0_dot_xyz(normal, v);
        saved[0] = dot;
        *out = vu0_sub_xyz(v, vu0_scale_xyz(normal, vu0_float_x(vec_x(dot))));
        break;
    }
    }
}
