/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0xC0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern vu0_q hoverbike_work[3];
extern u8 D_00223450[8];
extern vu0_q vector_from_angles(void *, f32, f32, f32);




/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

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

static __inline__ vu0_q cross(const vu0_q *a, const vu0_q *b) {
    return vu0_cross_xyz(*b, *a, *b);
}

static __inline__ vu0_q cross_up(const vu0_q *a) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    return vu0_cross_xyz(*a, up[0], *a);
}

static __inline__ void set_unit(vu0_q *dst, vu0_q v) {
    *dst = unit_of(v);
}

/* Builds the hoverbike's axes from its angles and sets the shared frame that faces its heading. */
void hoverbike_update_axes(Moby *moby) {
    vu0_q *rows = hoverbike_work;
    vu0_q *axes;

    euler_basis(moby, moby->angle);
    rows[0] = vector_from_angles(D_00223450, 1.0f, moby->angle[2], 0.0f);
    set_unit(&rows[1], cross_up(&rows[0]));
    axes = hoverbike_work;
    set_unit(&axes[2], cross(&axes[0], &axes[1]));
}
