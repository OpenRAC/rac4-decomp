#include "pal/control_target.h"

extern void func_00474368(u8 *, s32, s32);

/* Set the step on entry to state 2 and refresh the target on every call. */
void func_L15_004CDDA8(u8 *object, const vu0_q *position)
{
    ControlTarget *self = (ControlTarget *)object;
    ControlTargetVars *vars = self->vars;

    if (self->state != 2) {
        func_00474368(object, 2, -1);
        vars->step = 0.020000001f;
    }
    vars->position = *position;
}
