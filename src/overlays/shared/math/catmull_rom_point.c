/* cflags: -mvu0-use-vf0-vf11 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

/* The point at t on the Catmull-Rom curve from b to c, with a before and d behind them. */
vu0_q catmull_rom_point(vu0_q a, vu0_q b, vu0_q c, vu0_q d, f32 t) {
    vu0_q back = vu0_neg_xyz(a), three = vu0_const_x(0x40400000), two = vu0_const_x(0x40000000), x = vu0_float_x(t);
    vu0_q cube = vu0_add_xyz(vu0_sub_xyz(vu0_add_xyz(back, vu0_scale_xyz(b, three)), vu0_scale_xyz(c, three)), d);
    vu0_q square = vu0_sub_xyz(vu0_add_xyz(vu0_sub_xyz(vu0_scale_xyz(a, two), vu0_scale_xyz(b, vu0_const_x(0x40A00000))),
                                           vu0_scale_xyz(c, vu0_const_x(0x40800000))), d);
    vu0_q line = vu0_add_xyz(back, c);

    cube = vu0_scale_xyz(vu0_scale_xyz(vu0_scale_xyz(cube, x), x), x);
    square = vu0_scale_xyz(vu0_scale_xyz(square, x), x);
    line = vu0_scale_xyz(line, x);
    return vu0_scale_xyz(vu0_add_xyz(vu0_add_xyz(vu0_add_xyz(cube, square), line), vu0_scale_xyz(b, two)), vu0_const_x(0x3F000000));
}
