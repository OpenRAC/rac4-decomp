/* cflags: -mvu0-use-vf0-vf3 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    vu0_q velocity;
} Particle;

extern vu0_q particle_wind;
extern void particle_free(Particle *);

static __inline__ s32 below_floor(vu0_q pos, f32 floor) {
    return vec_z(pos) < floor;
}

/* Lets a particle fall until it is below its floor (the w of its velocity), then frees it. */
void particle_update_wind_fall(Particle *p) {
    vu0_q xy;
    f32 floor = vec_w(p->velocity);

    if ((u8)below_floor(p->position, floor)) {
        particle_free(p);
    } else {
        p->position = vu0_add_xyz(p->position, vu0_set_w(p->velocity, vu0_w_bits(0)));
        p->position = vu0_add_xyz(p->position, particle_wind);
        xy = vu0_pair_const_q(0, 0);
        p->velocity = vu0_add_xyz(vu0_join(xy, vu0_pair_const_q(0xB951B718, 0)), p->velocity);
        p->velocity = vu0_set_w(p->velocity, vu0_w_float(floor + ((f32 *)&particle_wind)[2]));
    }
}
