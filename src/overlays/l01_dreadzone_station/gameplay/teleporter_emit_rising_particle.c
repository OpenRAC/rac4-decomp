/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Moby;

extern f32 rand_range(f32, f32);
extern void particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Puts one particle round the moby: at a random point of a circle of radius 0.8 just above it, rising slowly. position and
 * velocity are read before they are set, as on the disc: only their w is left. */
void teleporter_emit_rising_particle(Moby *moby) {
    f32 sc[2];
    vu0_q velocity;
    vu0_q position;
    s32 vf15;
    f32 angle;

    rand_range(0.1f, 0.2f);
    angle = rand_range(0.0f, 6.2831855f);
    vu0_sin_cos(angle, sc, vf15);
    position = vu0_set_xyz(position, vu0_join(vu0_quad_floats(sc[1] * 0.8f, sc[0] * 0.8f), vu0_pair_const(0, 0)));
    velocity = vu0_set_x(velocity, vu0_const_x(0));
    position = vu0_add_xyz(position, moby->position);
    velocity = vu0_set_y(velocity, vu0_const_x(0));
    position = vu0_add_z(position, vu0_const_x(0x3EB33333));
    velocity = vu0_set_z(velocity, vu0_const_x(0x3DCCCCCD));
    particle_type_61_spawn(&position, &velocity, 0x14, 0x50FFFF, 1, 0x40, 0, 2, 0.1f * 210000.0f, 0.2f * 210000.0f,
                      -0.0055555557f);
}
