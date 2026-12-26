#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 rand_range(f32, f32);

/* A vector whose x, y and z are random values from low to high. */
vu0_q vector_random_in_range_xyz(f32 low, f32 high) {
    f32 x = rand_range(low, high);
    f32 y = rand_range(low, high);
    f32 z = rand_range(low, high);
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}
