/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x5E0];
    vu0_q offset;
} MovementVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    MovementVars *vars;
    u8 padB0[0xF8 - 0xB0];
    f32 rate;
} Moby;

extern void moby_mover_hover_to_yaw(Moby *, f32);
extern void moby_hover_drift_update(Moby *, vu0_q);

/* Remove the stored offset from the position, apply the rate and report the old position. */
void moby_drift_hover_in_place(Moby *object)
{
    vu0_q previous = object->position;
    vu0_q origin = vu0_from_quad(previous);
    vu0_q offset = object->vars->offset;

    offset = vu0_scale_f(offset, vec_w(offset));
    object->position = vu0_sub_xyz(origin, offset);
    moby_mover_hover_to_yaw(object, object->rate);
    moby_hover_drift_update(object, previous);
}
