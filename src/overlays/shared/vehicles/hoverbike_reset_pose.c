/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x250];
    vu0_q velocity;
    u8 pad260[0x2DE - 0x260];
    u8 f2DE;
    u8 pad2DF;
    u8 f2E0;
    u8 pad2E1[0x2E8 - 0x2E1];
    f32 health;
    f32 f2EC;
    s32 f2F0;
} Body;

typedef struct {
    u8 pad000[0x54];
    s32 f54;
    u8 pad058[0x170 - 0x58];
    Body *body;
    u8 pad174[0x1B0 - 0x174];
    s32 f1B0, f1B4, f1B8, f1BC, f1C0, f1C4, f1C8;
    u8 f1CC;
    u8 pad1CD[2];
    u8 f1CF;
    u8 pad1D0[8];
    s32 f1D8, f1DC, f1E0, f1E4, f1E8, f1EC, f1F0, f1F4;
    u8 pad1F8[4];
    s32 f1FC;
    u8 f200;
    u8 pad201;
    u8 f202;
    u8 f203;
    s16 f204;
    s16 f206;
    s16 f208;
} Vars;

typedef struct Moby {
    u8 pad000[0x34];
    u16 flags;
    u8 pad036[0xAC - 0x36];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern void moby_set_state(Moby *, s32, s32);

/* Sets the rows of a moby to its three angles. */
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
    part->basis[0] = vu0_join(vu0_quad_floats_q(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats_q(cz * (a) - cx * sz, cx * cz + a * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats_q(b * cz + sx * sz, -cz * sx + b * sz), vu0_z_and_zero(cx * cy));
}

/* Turns a moby to its angles, clears its part's state and starts its second animation. */
void hoverbike_reset_pose(Moby *moby) {
    Vars *vars = moby->vars;
    Body *body;

    body = vars->body;
    moby->flags &= ~2;
    euler_basis(moby, moby->angle);
    qzero_r(&body->velocity);
    body->f2F0 = 0;
    body->health = body->f2EC = vars->f54;
    vars->f1C0 = 0;
    vars->f1B0 = 0;
    vars->f1B4 = 0;
    vars->f1B8 = 0;
    vars->f1BC = 0;
    vars->f1C4 = 0;
    vars->f1C8 = 0;
    vars->f1CC = 0;
    vars->f200 = 0;
    vars->f202 = 0;
    body->f2E0 = 0;
    body->f2DE = 0;
    vars->f1D8 = 0;
    vars->f1CF = 0;
    vars->f1E8 = 0;
    vars->f1EC = 0;
    vars->f1DC = 0;
    vars->f1E0 = 0;
    vars->f1E4 = 0;
    vars->f1F0 = 0;
    vars->f1F4 = 0;
    vars->f1FC = 0;
    vars->f204 = -1;
    vars->f206 = -1;
    vars->f208 = -1;
    vars->f203 = 2;
    moby_set_state(moby, 2, -1);
}
