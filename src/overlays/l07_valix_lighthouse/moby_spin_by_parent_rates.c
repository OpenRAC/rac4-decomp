/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_07.h"
#include "names/levels.h"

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

extern u8 *moby_array;
extern f32 angle_add(f32, f32);

/* Builds the three basis rows of the object from three Euler angles in radians. */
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
void moby_spin_by_parent_rates(Moby *moby) {
    ParentVars *parent_vars = ((Moby *)(moby_array + (((Vars *)moby->vars)->parent << 8)))->vars;

    moby->angle[0] = angle_add(moby->angle[0], parent_vars->spin[0] * 0.017453292f * 0.016666668f);
    moby->angle[1] = angle_add(moby->angle[1], parent_vars->spin[1] * 0.017453292f * 0.016666668f);
    moby->angle[2] = angle_add(moby->angle[2], parent_vars->spin[2] * 0.017453292f * 0.016666668f);
    euler_basis(moby, moby->angle);
}
