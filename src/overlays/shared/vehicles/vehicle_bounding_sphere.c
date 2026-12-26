/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct Wheel {
    vu0_q position;
    char _p10[0x30];
} Wheel;
typedef struct Vars {
    char _p0[0x140];
    Wheel wheels[4];
} Vars;
typedef struct Class {
    char _p0[0x24];
    f32 scale;
} Class;
typedef struct Moby {
    char _p0[0x10];
    vu0_q position;
    char _p20[4];
    Class *class_data;
    char _p28[0x48];
    f32 scale;
    char _p74[0x38];
    Vars *pvars;
    char _pB0[0x10];
    vu0_q basis[3];
} Moby;

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

// The sphere round a vehicle: the middle of its four wheels, turned and moved by the moby, and in w a radius from its length and its scale.
vu0_q vehicle_bounding_sphere(Moby *moby) {
    vu0_q center = vu0_zero();
    Wheel *wheels = moby->pvars->wheels;
    s32 i;
    vu0_q out;
    f32 first, radius;

    for (i = 0; i < 4; i++) {
        center = vu0_add_xyz(center, wheels[i].position);
    }
    center = vu0_scale_xyz(center, vu0_const_x(0x39800000));
    out = vu0_turn(center, moby->basis);
    first = length(out) * 0.85f;
    radius = (length(moby->basis[0]) * 0.25f + first) * (moby->scale / moby->class_data->scale);
    radius -= 0.3f;
    if (radius < 0.1f) {
        radius = 0.1f;
    }
    out = vu0_add_xyz(out, moby->position);
    return vu0_set_w(out, vu0_w_float(radius));
}
