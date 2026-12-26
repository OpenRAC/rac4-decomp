/* cflags: -mvu0-use-vf0-vf2 -fno-schedule-insns2 */
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 ground_sheet_lift_axis_vector[];
u8 *ground_sheet_lift_axis_ptr_l01 = ground_sheet_lift_axis_vector;

/* Returns the point moved by the given distance along the vector that `ground_sheet_lift_axis_ptr_l01` points at. */
vu0_q point_offset_along_axis(vu0_q point, f32 distance) {
    return vu0_add_xyz(point, vu0_scale_f(*(vu0_q *)(ground_sheet_lift_axis_ptr_l01), distance));
}
