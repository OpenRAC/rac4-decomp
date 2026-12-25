/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0xC0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* Turns the basis to the object's angles and scales it: the first two axes by width, the third by height. */
void moby_set_width_height(Moby *moby, f32 width, f32 height) {
    euler_basis(moby, moby->angle);
    moby->basis[0] = vu0_scale_xyz(moby->basis[0], vu0_float_x(width));
    moby->basis[1] = vu0_scale_xyz(moby->basis[1], vu0_float_x(width));
    moby->basis[2] = vu0_scale_xyz(moby->basis[2], vu0_float_x(height));
}
