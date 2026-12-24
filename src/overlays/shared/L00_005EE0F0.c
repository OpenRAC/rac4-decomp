/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

extern void func_004538A0(vu0_q *, u32);

/* Unpacks three angles of a byte each, from minus pi to pi. */
vu0_q func_L00_005EE0F0(u32 *packed) {
    vu0_q xy = vu0_pair_const_q(0x40490FDA, 0x40490FDA);
    vu0_q half = vu0_join(xy, vu0_pair_const_q(0x40490FDA, 0));
    vu0_q angles;

    func_004538A0(&angles, *packed);
    angles = vu0_scale_xyz(angles, vu0_const_x(0x3CC9D9B4));
    angles = vu0_sub_xyz(angles, half);
    return angles;
}
