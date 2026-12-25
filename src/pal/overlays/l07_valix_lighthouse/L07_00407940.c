/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 parent;
} Vars;

typedef struct {
    u8 pad00[0x10];
    f32 spin[3];
} ParentVars;

typedef struct {
    u8 pad00[0xAC];
    void *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern u8 *D_002214F4;
extern f32 func_00454328(f32, f32);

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

/* Turns an object by its parent's rates, in degrees a second, about all three axes. */
void func_L07_00407940(Moby *moby) {
    ParentVars *from = ((Moby *)(D_002214F4 + (((Vars *)moby->vars)->parent << 8)))->vars;

    moby->angle[0] = func_00454328(moby->angle[0], from->spin[0] * 0.017453292f * 0.020000001f);
    moby->angle[1] = func_00454328(moby->angle[1], from->spin[1] * 0.017453292f * 0.020000001f);
    moby->angle[2] = func_00454328(moby->angle[2], from->spin[2] * 0.017453292f * 0.020000001f);
    euler_basis(moby, moby->angle);
}
