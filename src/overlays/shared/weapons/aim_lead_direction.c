/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x180];
    vu0_q hero_velocity;
    u8 pad190[0xC0];
    vu0_q vehicle_velocity;
} AimTarget;

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The direction from a point to where a target will be when a shot of the given distance arrives. */
vu0_q aim_lead_direction(AimTarget *a, AimTarget *b, vu0_q from, vu0_q to, f32 distance) {
    vu0_q velocity = vu0_zero_r();

    if (a != 0) {
        velocity = a->hero_velocity;
    } else if (b != 0) {
        velocity = b->vehicle_velocity;
    }
    to = vu0_add_xyz(to, vu0_scale_xyz(velocity, vu0_float_x((s32)(distance / 26.666668f))));
    return unit_of(vu0_sub_xyz(to, from));
}
