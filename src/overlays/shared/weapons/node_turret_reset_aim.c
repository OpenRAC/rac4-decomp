/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x1B8];
    f32 f1B8;
    u8 pad1BC[0x1D8 - 0x1BC];
    f32 f1D8;
    u8 pad1DC[0x230 - 0x1DC];
    f32 f230;
    u8 pad234[0x250 - 0x234];
    f32 f250;
    u8 pad254[0x300 - 0x254];
    f32 f300;
    f32 f304;
    u8 pad308[0x35C - 0x308];
    f32 start_heading;
} NodeTurretVars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    NodeTurretVars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern void node_turret_update_joints(Moby *, NodeTurretVars *);

/* Builds the moby's three basis rows from three angles. */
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

/* Puts an object upright at its starting heading and clears its tilt. */
void node_turret_reset_aim(Moby *moby) {
    NodeTurretVars *vars = moby->vars;

    if (vars != 0) {
        f32 heading;

        *(vu0_q *)moby->angle = 0;
        heading = vars->start_heading;
        moby->angle[2] = heading;
        euler_basis(moby, moby->angle);
        vars->f304 = 0.0f;
        vars->f300 = heading;
        vars->f1D8 = heading;
        vars->f250 = vars->f304;
        vars->f230 = vars->f304;
        vars->f1B8 = heading;
        if (moby->state) {
            node_turret_update_joints(moby, vars);
        }
    }
}
