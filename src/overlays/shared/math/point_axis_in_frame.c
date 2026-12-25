/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0xC0];
    vu0_q basis[4];
} Moby;

static __inline__ void transpose_copy(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = vu0_axis_w();
    vu0_transpose(out, out);
}

/* One coordinate of a point as seen from another point in a turned frame. */
f32 point_axis_in_frame(vu0_q origin, const vu0_q *frame, vu0_q point, s32 axis) {
    vu0_q transposed[4];
    vu0_q r[2];

    transpose_copy(transposed, frame);
    r[0] = vu0_turn4(vu0_sub_xyz(point, origin), transposed);
    r[1] = r[0];
    return ((f32 *)&r[1])[axis];
}
