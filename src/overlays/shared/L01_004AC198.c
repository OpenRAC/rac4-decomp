/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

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

extern void func_L01_005AB5E0(Moby *, f32);
extern void func_L01_004ABD38(Moby *, vu0_q);

/* Remove the stored offset from the position, apply the rate and report the old position. */
void func_L01_004AC198(Moby *object)
{
    vu0_q previous = object->position;
    vu0_q origin = vu0_from_quad(previous);
    vu0_q offset = object->vars->offset;

    offset = vu0_scale_f(offset, vec_w(offset));
    object->position = vu0_sub_xyz(origin, offset);
    func_L01_005AB5E0(object, object->rate);
    func_L01_004ABD38(object, previous);
}
