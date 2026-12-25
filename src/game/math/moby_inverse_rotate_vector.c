/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0xC0];
    vu0_q basis[4];
} Moby;

static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = vu0_axis_w();
}

/* Turns a vector back by a matrix, or by the object's own rows when none is given. */
vu0_q moby_inverse_rotate_vector(Moby *moby, vu0_q vector, const vu0_q *matrix) {
    vu0_q r;

    if (matrix == 0) {
        vu0_q inverse[4];

        copy_rows(inverse, moby->basis);
        vu0_transpose(inverse, inverse);
        r = vu0_turn(vector, inverse);
    } else {
        r = vu0_turn(vector, matrix);
    }
    return r;
}
