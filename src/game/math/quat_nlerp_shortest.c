/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

/* Blends two quaternions, t of the way from a to b, the shorter way round, and scales the result to length 1. */
vu0_q quat_nlerp_shortest(vu0_q a, vu0_q b, f32 t) {
    return vu0_quat_blend(a, b, t);
}
