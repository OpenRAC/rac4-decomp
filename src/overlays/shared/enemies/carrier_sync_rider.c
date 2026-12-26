/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad000[0x10];
    vu0_q position;
    u8 pad020[0xC0 - 0x20];
    vu0_q basis[3];
    f32 angle[4];
    u8 pad100[0x170 - 0x100];
    struct Moby *rider;
} Moby;

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, a, b;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    a = sx * sy;
    b = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * (a) - cx * sz, cx * cz + a * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(b * cz + sx * sz, -cz * sx + b * sz), vu0_z_and_zero(cx * cy));
}

/* Puts the rider where the carrier is and turns it the same way. */
void carrier_sync_rider(Moby *moby, Moby *vars) {
    vars->rider->position = moby->position;
    *(vu0_q *)vars->rider->angle = *(vu0_q *)moby->angle;
    euler_basis(vars->rider, moby->angle);
}
