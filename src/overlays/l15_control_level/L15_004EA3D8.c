/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "vu0.h"

typedef struct TargetObject TargetObject;
typedef struct {
    u8 pad00[0x10];
    TargetObject *target;
} TargetVars;

struct TargetObject {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    TargetVars *vars;
};

f32 func_L15_004EA3D8(const TargetObject *self)
{
    vu0_q scratch[2], ones, delta, target, square, sum;
    TargetVars *vars;
    TargetObject *other;
    f32 distance;

    vars = self->vars;
    ones = vu0_ones();
    delta = self->position;
    other = vars->target;
    target = other->position;
    delta = vu0_sub_xyz(delta, target);
    do {
        square = vu0_square(delta);
    } while (0);
    sum = vu0_sum_xyz(square, ones);
    scratch[1] = vu0_length_x(&scratch[0], sum, square);
    distance = vu0_read_x(scratch[1]);
    return distance / 30.0f;
}
