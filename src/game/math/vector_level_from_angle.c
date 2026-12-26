/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

/* The level vector of a length at an angle. */
vu0_q vector_level_from_angle(void *unused, f32 length, f32 angle) {
    f32 r[2];
    s32 vf15;

    vu0_sin_cos(angle, r, vf15);
    return vu0_pack(vu0_pair_floats(length * r[1], length * r[0]), vu0_pair_const(0, 0));
}
