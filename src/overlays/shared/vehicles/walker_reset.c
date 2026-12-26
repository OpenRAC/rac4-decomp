/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    vu0_q turn;
    u8 pad10[0x30];
} Limb;

typedef struct {
    u8 pad000[0x250];
    vu0_q velocity;
    u8 pad260[0x2E0 - 0x260];
    u8 f2E0;
    u8 pad2E1[7];
    f32 health;
    f32 max_health;
    s32 f2F0;
} Body;

typedef struct {
    u8 pad000[0x54];
    s32 max_health;
    u8 pad058[0x76 - 0x58];
    s16 f76;
    u8 pad078[0x2E0 - 0x78];
    Body *vehicle;
    u8 pad2E4[0x2F0 - 0x2E4];
    u8 has_legs;
    u8 pad2F1[2];
    u8 f2F3;
    s32 legs;
    f32 body_yaw;
    f32 f2FC;
    f32 f300;
    f32 f304;
    f32 f308;
    f32 f30C;
    u8 pad310[0x33C - 0x310];
    u8 f33C;
    u8 pad33D[7];
    s32 f344;
    s32 f348;
    u8 f34C;
    u8 f34D;
    u8 f34E;
    u8 f34F;
    s16 f350;
    s16 f352;
    u8 pad354[2];
    s16 f356;
    s32 shell;
    u8 f35C[2];
    u8 pad35E[0x3E0 - 0x35E];
    Limb limbs[2];
} Vars;

typedef struct Moby {
    u8 pad00[0x34];
    u16 flags;
    u8 pad36[0xAC - 0x36];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern void moby_set_state(void *, s32, s32);
extern void ridden_vehicle_orient(Moby *, Vars *);
extern void ridden_vehicle_set_collision(Moby *, s32);
extern void ridden_vehicle_release_attached(Moby *, s32);
extern void walker_spawn_shell(Moby *);
extern void walker_reset_weapons(Moby *);
extern s32 walker_legs_create(Moby *);

/* Builds a three-row rotation basis from three angles about x, y and z. */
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


/* Turns both limbs to rest: the quaternion of a turn about y. */
static __inline__ void limbs_rest(Limb *limbs, s32 angle) {
    Vu0AxisRegs regs;
    s32 state;
    s32 i;

    /* FAKEMATCH: a pin. The allocator gives the word the free $2; the disc skips it and has the word in $3 (450 plain forms: 2 words off). */
    register s32 word __asm__("$3") = angle;
    vu0_axis_angle(regs, state, word, word);
    for (i = 0; i < 2; i++) {
        vu0_q *out = &limbs[i].turn;
        s32 left;

        *out = vu0_axis_held(vu0_clear(), 1, &regs, state, &left);
        vu0_axis_left(state, left);
    }
}

/* Sets an object and its body up again: upright pose, limbs at rest, counters cleared, then its place on the ground. */
void walker_reset(Moby *moby) {
    Vars *vars = moby->vars;
    Body *vehicle = vars->vehicle;
    s32 angle;
    s32 size;
    s32 i;

    moby_set_state(moby, 2, -1);
    moby->flags &= ~2;
    euler_basis(moby, moby->angle);
    qzero_f4(&vehicle->velocity);
    vehicle->f2F0 = 0;
    vehicle->f2E0 = 0;
    vehicle->health = vehicle->max_health = vars->max_health;
    vars->f300 = 0.0f;
    vars->body_yaw = moby->angle[2];
    vars->f2FC = 0.0f;
    vars->f304 = 0.0f;
    vars->f308 = 0.0f;
    vars->f30C = 0.0f;
    angle = vu0_word(vars->f300);
    limbs_rest(vars->limbs, angle);

    vars->f352 = -1;
    size = 0x40;
    walker_reset_weapons(moby);
    vars->f2F3 = size;
    vars->f33C = size;
    vars->f344 = 0;
    vars->f348 = 0;
    vars->f34C = 0;
    vars->f34D = 0;
    vars->f350 = -1;
    vars->f34E = 0;
    vars->f34F = 0;
    vars->f356 = -1;
    for (i = 0; i < 2; i++) {
        vars->f35C[i] = 0;
    }
    vars->f76 = 0;
    if (vars->has_legs) {
        ridden_vehicle_release_attached(moby, 0);
        vars->legs = walker_legs_create(moby);
    } else if (vars->shell == 0) {
        walker_spawn_shell(moby);
    }
    ridden_vehicle_orient(moby, vars);
    ridden_vehicle_set_collision(moby, 1);
}
