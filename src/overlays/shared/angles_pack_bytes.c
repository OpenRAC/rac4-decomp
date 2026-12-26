/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 vector_floats_to_bytes(vu0_q *);

/* The vector (x, y, z, 0) from two pairs of words. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Packs three angles into one word. */
void angles_pack_bytes(vu0_q angles, s32 *packed) {
    vu0_q lanes = vu0_add_xyz(angles, join(vu0_pair_const_q(0x40490FDA, 0x40490FDA), vu0_pair_const_q(0x40490FDA, 0)));

    lanes = vu0_scale_xyz(lanes, vu0_const_x(0x4222568A));
    *packed = vector_floats_to_bytes(&lanes);
}
