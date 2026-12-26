/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad0[0xC0];
    vu0_q basis[3];
} Moby;

/* Turns the object's three axes by a quaternion. */
void moby_rotate_basis(Moby *moby, vu0_q quat) {
    vu0_q *basis = moby->basis;

    moby->basis[0] = vu0_spin(basis[0], vu0_scale(quat, vu0_root2_x()));
    moby->basis[1] = vu0_spin(basis[1], vu0_scale(quat, vu0_root2_x()));
    moby->basis[2] = vu0_spin(basis[2], vu0_scale(quat, vu0_root2_x()));
}
