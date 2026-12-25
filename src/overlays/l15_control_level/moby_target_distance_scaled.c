/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "names/levels.h"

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

/* Returns the distance from the moby to the target moby in its pvars, divided by 30. */
f32 moby_target_distance_scaled(const TargetObject *moby)
{
    vu0_q scratch[2], ones, delta, target_position, square, sum;
    TargetVars *pvars;
    TargetObject *target_moby;
    f32 distance;

    pvars = moby->vars;
    ones = vu0_ones();
    delta = moby->position;
    target_moby = pvars->target;
    target_position = target_moby->position;
    delta = vu0_sub_xyz(delta, target_position);
    do {
        square = vu0_square(delta);
    } while (0);
    sum = vu0_sum_xyz(square, ones);
    scratch[1] = vu0_length_x(&scratch[0], sum, square);
    distance = vu0_read_x(scratch[1]);
    return distance / 30.0f;
}
