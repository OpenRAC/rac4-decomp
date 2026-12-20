/* cflags: @divpad -mvu0-use-vf0-vf3 -malign-loops=2 */
#include "pal/control_target.h"

/* State 2 tests whether the object is within one unit of the target. */
s32 func_L15_004CDE08(ControlTarget *self)
{
    vu0_q scratch[2], delta, position, weight, root;
    f32 distance, limit;
    ControlTargetVars *vars = self->vars;

    if (self->state == 2) {
        do {
            delta = vars->position;
            weight = vu0_ones();
            position = self->position;
            delta = vu0_sub_xyz(delta, position);
            delta = vu0_square(delta);
            weight = vu0_sum_xyz(delta, weight);
        } while (0);
        root = vu0_length_x(&scratch[0], weight, delta);
        limit = 1.0f;
        scratch[1] = root;
        distance = vu0_read_x(root);
        if (distance < limit)
            return 1;
    }
    return 0;
}
