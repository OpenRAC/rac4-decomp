/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    /* w is the height of the particle's floor. */
    vu0_q velocity;
} Particle;

extern void particle_free(Particle *);
extern vu0_q particle_wind[];

/* Whether a height is below a limit. */
static __inline__ s32 below(f32 z, f32 limit) {
    s32 hit = 1;

    if (!(z < limit)) {
        hit = 0;
    }
    return (u8)hit;
}

/* Lets a particle fall with its own floor: freed when it is under it, otherwise moved by its velocity and the wind. */
void particle_update_wind_fall(Particle *p) {
    f32 floor = vec_w(p->velocity);

    if (below(vec_z(p->position), floor)) {
        particle_free(p);
    } else {
        u64 drop_xy = vu0_pair_const(0, 0);

        p->position = vu0_add_xyz(p->position, vu0_set_w(p->velocity, vu0_w_bits(0)));
        p->position = vu0_add_xyz(p->position, particle_wind[0]);
        p->velocity = vu0_add_xyz(vu0_join(drop_xy, vu0_pair_const(0xB911A2B4, 0)), p->velocity);
        p->velocity = vu0_set_w(p->velocity, vu0_w_float(floor + ((f32 *)particle_wind)[2]));
    }
}
