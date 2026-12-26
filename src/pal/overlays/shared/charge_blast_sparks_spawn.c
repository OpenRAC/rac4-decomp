/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
} Target;

typedef struct {
    u8 pad00[0x34];
    Target *target;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern void charge_blast_dirt_spawn(vu0_q, vu0_q);
extern void debris_burst_spawn(vu0_q, vu0_q, f32, f32, f32, f32, f32);

/* The square of the distance between two points on the ground. */
static __inline__ f32 distance2_xy(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b)));
    return vu0_read_x(sum[0]);
}

/* Throws sparks from the object, and dust as well when its target is within 10 units. */
void charge_blast_sparks_spawn(Moby *moby, vu0_q speed) {
    Vars *vars = moby->vars;

    charge_blast_dirt_spawn(moby->position, speed);
    if (vars->target != 0 && distance2_xy(vars->target->position, moby->position) < 100.0f) {
        debris_burst_spawn(moby->position, vu0_scale_xyz(speed, vu0_const_x(0x3DCCCCCE)), 2.0f, 5.0f, 2.0f, 6.0f, 15.0f);
    }
}
