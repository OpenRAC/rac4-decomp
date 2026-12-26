/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    f32 spin[3];
    u8 pad0C[4];
    f32 turn[3];
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x30 - 0x20];
    u8 update_dist;
    u8 pad31[0xAC - 0x31];
    Vars *vars;
    u8 padB0[0xB8 - 0xB0];
    struct Moby *owner;
    u8 padBC[0xC0 - 0xBC];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern Moby *moby_spawn(s32, s32);
extern f32 rand_angle(void);
extern void moby_set_state(Moby *, s32, s32);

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

/* Spawns an object at a point, turned like its owner, with six random phases. */
Moby *ring_pickup_spawn(Moby *owner, vu0_q position) {
    Moby *moby = moby_spawn(0x272F, 0x20);

    if (moby != 0) {
        Vars *vars;

        moby->position = position;
        *(vu0_q *)moby->angle = *(vu0_q *)owner->angle;
        euler_basis(moby, moby->angle);
        moby->update_dist = 0x40;
        moby->owner = owner;
        vars = moby->vars;
        vars->spin[0] = rand_angle();
        vars->spin[1] = rand_angle();
        vars->spin[2] = rand_angle();
        vars->turn[0] = rand_angle();
        vars->turn[1] = rand_angle();
        vars->turn[2] = rand_angle();
        moby_set_state(moby, 0, -1);
    }
    return moby;
}
