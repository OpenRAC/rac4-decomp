/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    vu0_q pad00;
    vu0_q position;
    u8 pad20[0xC0 - 0x20];
    vu0_q axes[4];
} Moby;

/* Returns the world position of the point (x, y, z) of a moby's own frame; the w lane comes from `point`. */
vu0_q moby_local_to_world(Moby *moby, vu0_q point, f32 x, f32 y, f32 z) {
    point = vu0_set_xyz(point, pcpyld_asm(vu0_z_and_zero(z), vu0_quad_floats(x, y)));
    return vu0_add_xyz(vu0_turn(point, moby->axes), moby->position);
}
