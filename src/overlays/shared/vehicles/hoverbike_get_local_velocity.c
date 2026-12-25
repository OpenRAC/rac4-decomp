/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef struct Joint {
    u8 pad0[0x250];
    vu0_q velocity;
} Joint;

typedef struct Object {
    u8 pad0[0x170];
    Joint *vehicle;
} Object;

extern vu0_q hoverbike_work[];

static __inline__ void dot(f32 *out, vu0_q a, vu0_q b, vu0_q one) {
    vu0_q saved[1];
    vu0_q sum = vu0_reduce_xyz(vu0_mul(a, b), one);

    vu0_store_x(out, sum);
    saved[0] = sum;
}

static __inline__ void dot_last(f32 *out, vu0_q a, vu0_q b, vu0_q one) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_xyz(vu0_mul(a, b), one);

    vu0_store_x(out, sum);
    saved[0] = sum;
}

/* Writes the parts of the hoverbike's velocity along the three axes of the shared heading frame. */
void hoverbike_get_local_velocity(void *unused, Object *vars, f32 *forward, f32 *side, f32 *up) {
    Joint *vehicle = vars->vehicle;
    const vu0_q *axes = hoverbike_work;
    vu0_q one = vu0_ones();

    dot(forward, vehicle->velocity, axes[0], one);
    dot(side, vehicle->velocity, axes[1], one);
    dot_last(up, vehicle->velocity, axes[2], one);
}
