/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0xC0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    u8 pad000[0x2F4];
    s32 surface;
    f32 heading;
    u8 pad2FC[0x358 - 0x2FC];
    s32 aligned;
} Vars;

extern void moby_hang_on_parent_joint(Moby *, s32, f32);
extern void ridden_vehicle_orient_on_part(Moby *, Vars *, f32);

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

/* Turns an object to its heading: on the surface it stands on, along its own way, or flat from its angles. */
void ridden_vehicle_orient(Moby *moby, Vars *vars) {
    moby->angle[2] = vars->heading;
    if (vars->surface) {
        moby_hang_on_parent_joint(moby, vars->surface, vars->heading);
    } else if (vars->aligned) {
        ridden_vehicle_orient_on_part(moby, vars, vars->heading);
    } else {
        euler_basis(moby, moby->angle);
    }
}
