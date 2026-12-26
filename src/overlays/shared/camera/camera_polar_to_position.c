/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

/* A vector from three floats, with 0 in w. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The place at a distance around centre: polar holds the angle in the plane, the angle up from it and the distance. */
void camera_polar_to_position(vu0_q *out, const f32 *polar, const vu0_q *centre) {
    f32 pair[2];
    f32 s, c, flat;
    s32 vf15;

    vu0_sin_cos(polar[0], pair, vf15);
    s = pair[0];
    c = pair[1];
    vu0_sin_cos(polar[1], pair, vf15);
    flat = polar[2] * pair[1];
    *out = make_row(flat * c, flat * s, polar[2] * pair[0]);
    *out = vu0_add_xyz(*out, *centre);
}
