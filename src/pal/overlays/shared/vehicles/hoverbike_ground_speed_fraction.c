/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x250];
    vu0_q velocity;
} Rider;

typedef struct {
    u8 pad00[0x170];
    Rider *vehicle;
} Vars;

typedef struct {
    vu0_q row[4];
} Axes;

typedef struct {
    u8 pad00[0xC0];
    Axes axes;
} Moby;

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q sum[1];
    s32 acc;

    sum[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(sum[0]);
}

/* The rest of a direction without its part along the third axis. */
static __inline__ vu0_q flat(Axes *axes, vu0_q *v) {
    f32 height = dot(axes->row[2], *v);

    return vu0_sub_xyz(*v, vu0_scale_xyz(axes->row[2], vu0_float_x(height)));
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* Returns the hoverbike's speed along its own floor plane as a fraction of 0.4 per frame, at
   most 1. */
f32 hoverbike_ground_speed_fraction(Moby *moby, Vars *vars) {
    f32 fraction = ratio( length_of(flat(&moby->axes, &vars->vehicle->velocity)) , 0.48000002f);

    return fraction < 1.0f ? fraction : 1.0f;
}
