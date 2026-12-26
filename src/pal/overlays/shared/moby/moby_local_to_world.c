/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q basis[3];
} Moby;

/* A point of the object's own space in the world; w comes from the vector passed in. */
vu0_q moby_local_to_world(Moby *moby, vu0_q point, f32 x, f32 y, f32 z) {
    point = vu0_set_xyz(point, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
    return vu0_add_xyz(vu0_turn(point, moby->basis), moby->position);
}
