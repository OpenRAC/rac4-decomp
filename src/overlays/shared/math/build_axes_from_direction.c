/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The dot product of the x, y and z lanes. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Builds three axes whose third is the opposite of a direction; the first is square to the x axis, or to the y axis
 * when the direction runs along x. */
void build_axes_from_direction(vu0_q *axes, const vu0_q *direction) {
    vu0_q zero = vu0_z_const(0);
    vu0_q x = join(vu0_xy_const(0x3F800000, 0), zero);
    vu0_q back = vu0_scale_xyz(*direction, vu0_const_x(0xBF800000));
    vu0_q y = join(vu0_xy_const(0, 0x3F800000), zero);

    if (fabs_asm(dot(x, back)) > 0.98f) {
        axes[0] = vu0_cross_xyz(back, y, back);
    } else {
        axes[0] = vu0_cross_xyz(back, x, back);
    }
    axes[2] = back;
    axes[1] = vu0_cross_xyz(axes[0], back, axes[0]);
}
