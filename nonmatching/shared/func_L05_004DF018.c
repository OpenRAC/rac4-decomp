/* Not matching yet: BYTES 28/368 (tools/try_func.py func_L05_004DF018 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x144];
    Moby *rider;
} Vars;

struct Moby {
    u8 pad00[0xAC];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
};

typedef struct {
    vu0_q *axis;
} AxisRef;
AxisRef D_002222A0 = { 0 };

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

static __inline__ void turn_to_acc(vu0_q v, const vu0_q *m) {
    __asm__("vmulax.xyzw ACC, %0, %1x" : : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyzw ACC, %0, %1y" : : "j"(m[1]), "j"(v));
    __asm__("vmaddaz.xyzw ACC, %0, %1z" : : "j"(m[2]), "j"(v));
}

/* Brings an object's basis up to its angles and turns its rider the same way. */
void func_L05_004DF018(Moby *moby) {
    Moby *rider = moby->vars->rider;

    if (rider != 0) {
        vu0_q angle = *(vu0_q *)moby->angle;

        euler_basis(moby, moby->angle);
        turn_to_acc(*D_002222A0.axis, moby->basis);
        *(vu0_q *)rider->angle = angle;
    }
}
