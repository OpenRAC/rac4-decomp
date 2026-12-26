/* cflags: -mvu0-use-vf0-vf2 -fno-schedule-insns2 */
#include "vu0.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern u8 ground_sheet_lift_axis[];
u8 *ground_sheet_lift_axis_ptr = ground_sheet_lift_axis;

vu0_q point_offset_along_axis(vu0_q point, f32 distance) {
    return vu0_add_xyz(point, vu0_scale_f(*(vu0_q *)(ground_sheet_lift_axis_ptr), distance));
}
