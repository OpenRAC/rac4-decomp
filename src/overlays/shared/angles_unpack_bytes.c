/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern void vector_unpack_bytes(vu0_q *, u32);

/* Unpacks three angles of a byte each, from minus pi to pi. */
vu0_q angles_unpack_bytes(u32 *packed) {
    vu0_q xy = vu0_pair_const_q(0x40490FDA, 0x40490FDA);
    vu0_q half = vu0_join(xy, vu0_pair_const_q(0x40490FDA, 0));
    vu0_q angles;

    vector_unpack_bytes(&angles, *packed);
    angles = vu0_scale_xyz(angles, vu0_const_x(0x3CC9D9B4));
    angles = vu0_sub_xyz(angles, half);
    return angles;
}
