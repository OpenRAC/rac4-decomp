#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

s32 D_0021E488 = 0x80805040;
extern s32 rand_below(s32);
extern u8 *particle_spawn_flat_ring(vu0_q *, s32, s32, s32, f32, f32, s32, vu0_q, f32, s32);
extern void moby_joint_world_position(void *, s32, void *);
extern void beam_end_set_velocity(void *, s32, vu0_q, vu0_q, f32, f32);

/* Sets the two start points of a beam record, spawns a particle at each and updates its two
   segments, a to end0 and start1 to end1. */
void beam_set_segments(void *moby, u8 *beam, vu0_q start0, vu0_q end0, vu0_q start1, vu0_q end1) {
    vu0_q buf;
    vu0_q zero = vu0_zero_q();
    *(vu0_q *)(beam + 0x10) = start0;
    *(vu0_q *)(beam + 0x50) = start1;
    particle_spawn_flat_ring(&start0, 2, D_0021E488, 0, 0.4f, 0.4f, rand_below(5), zero, 0.0f, 0);
    particle_spawn_flat_ring(&start1, 2, D_0021E488, 0, 0.4f, 0.4f, rand_below(5), zero, 0.0f, 0);
    moby_joint_world_position(moby, 0, &buf);
    beam_end_set_velocity(beam, 0, start0, end0, 1.4f, 0.0f);
    beam_end_set_velocity(beam, 1, start1, end1, 1.4f, -0.25f);
}
