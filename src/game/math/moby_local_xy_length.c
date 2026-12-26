/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"

extern vu0_q moby_inverse_rotate_vector(void *, vu0_q, const vu0_q *);

/* XY length after transforming the direction into the local basis. */
f32 moby_local_xy_length(void *object, vu0_q direction, const vu0_q *basis)
{
    vu0_q squared[1], distance[1];
    vu0_q v, sum;

    v = moby_inverse_rotate_vector(object, direction, basis);
    do {
        sum = vu0_sum_xy(vu0_square(v));
    } while (0);
    distance[0] = vu0_sqrt_x(squared, sum);
    return vu0_read_x(distance[0]);
}
