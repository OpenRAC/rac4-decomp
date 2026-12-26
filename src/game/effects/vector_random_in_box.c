#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern f32 rand_range(f32, f32);

/* A vector of three random numbers between low and range. */
vu0_q vector_random_in_box(f32 range) {
    f32 low = -range;
    f32 x = rand_range(low, range);
    f32 y = rand_range(low, range);
    f32 z = rand_range(low, range);

    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}
