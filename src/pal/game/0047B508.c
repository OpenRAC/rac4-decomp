/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "vu0.h"

extern vu0_q func_0047B378(void *, vu0_q, const vu0_q *);

/* XY length after transforming the direction into the local basis. */
f32 func_0047B508(void *object, vu0_q direction, const vu0_q *basis)
{
    vu0_q squared[1], distance[1];
    vu0_q v, sum;

    v = func_0047B378(object, direction, basis);
    do {
        sum = vu0_sum_xy(vu0_square(v));
    } while (0);
    distance[0] = vu0_sqrt_x(squared, sum);
    return vu0_read_x(distance[0]);
}
