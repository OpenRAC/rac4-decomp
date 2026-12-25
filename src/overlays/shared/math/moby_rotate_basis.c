/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct Obj {
    u8 pad0[0xC0];
    vu0_q fC0[3];
} Obj;

/* Turns the object's three axes by a quaternion. */
void moby_rotate_basis(Obj *moby, vu0_q quat) {
    vu0_q *basis = moby->fC0;

    moby->fC0[0] = vu0_spin(basis[0], vu0_scale(quat, vu0_root2_x()));
    moby->fC0[1] = vu0_spin(basis[1], vu0_scale(quat, vu0_root2_x()));
    moby->fC0[2] = vu0_spin(basis[2], vu0_scale(quat, vu0_root2_x()));
}
