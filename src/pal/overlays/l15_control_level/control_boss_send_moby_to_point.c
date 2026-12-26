#include "pal/control_target.h"
#include "names/pal/levels.h"

extern void func_00474368(u8 *, s32, s32);

/* Set the step on entry to state 2 and refresh the target on every call. */
void control_boss_send_moby_to_point(u8 *object, const vu0_q *position)
{
    ControlTarget *self = (ControlTarget *)object;
    ControlTargetVars *vars = self->vars;

    if (self->state != 2) {
        func_00474368(object, 2, -1);
        vars->step = 0.020000001f;
    }
    vars->position = *position;
}
