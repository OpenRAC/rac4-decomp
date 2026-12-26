/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

/* Takes a small share of the vector at pvars+0x80 from the velocity, moves the moby by the
   velocity and keeps the old position. */
void bubble_move(u8 *moby) {
    u8 *vars;
    vu0_q drift;
    vu0_q velocity;

    vars = *(u8 **)(moby + 0xAC);
    drift = *(vu0_q *)(vars + 0x80);
    *(vu0_q *)(vars + 0x90) = *(vu0_q *)(moby + 0x10);
    velocity = vu0_sub_xyz(*(vu0_q *)(vars + 0x70), vu0_scale_xyz(drift, vu0_scalar(0x3B360B61)));
    *(vu0_q *)(vars + 0x70) = velocity;
    *(vu0_q *)(moby + 0x10) = vu0_add_xyz(*(vu0_q *)(moby + 0x10), velocity);
}
