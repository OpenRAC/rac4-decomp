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
    u8 pad000[0x50];
    f32 health;
    s32 max_health;
    u8 pad058[0x76 - 0x58];
    s16 f76;
    u8 pad078[0x224 - 0x78];
    u8 has_legs;
    u8 pad225[3];
    s32 legs;
    f32 heading;
    f32 f230;
    f32 f234;
    f32 f238;
    f32 f23C;
    f32 f240;
    u8 pad244[0x26E - 0x244];
    u8 shield_timer;
    u8 shield_slot;
    s16 f270;
    s16 sound_handle;
    s32 f274;
    u8 pad278[0x282 - 0x278];
    u8 shield_hit_time[2];
    u8 pad284[0x2B0 - 0x284];
    vu0_q velocity;
    u8 pad2C0[0x10];
    Limb limbs[2];
} GunTurretPvars;

typedef struct Moby {
    u8 pad00[0x34];
    u16 flags;
    u8 pad36[0xAC - 0x36];
    GunTurretPvars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern void moby_set_state(void *, s32, s32);
extern s32 walker_legs_create(Moby *);
extern void turret_update_orientation(Moby *, GunTurretPvars *);
extern void turret_set_collision(Moby *, s32);
extern void turret_delete_walker(Moby *, s32);
extern void turret_create_ground_base(Moby *);
extern void gun_turret_clear_fire_state(Moby *);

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


static __inline__ void limbs_rest(Limb *limbs, s32 angle, s32 pad) {
    Vu0AxisRegs regs;
    s32 state;
    s32 i;

    vu0_axis_angle(regs, state, angle, pad);
    for (i = 0; i < 2; i++) {
        vu0_q *out = &limbs[i].turn;
        s32 left;

        *out = vu0_axis_held(vu0_clear(), 1, &regs, state, &left);
        vu0_axis_left(state, left);
    }
}

/* Sets an object up again: upright pose, limbs at rest, counters cleared, then its place on the ground. */
void gun_turret_reset(Moby *moby) {
    GunTurretPvars *vars = moby->vars;
    s32 angle;
    s32 pad;
    f32 f;
    s32 i;

    moby_set_state(moby, 2, -1);
    moby->flags &= ~2;
    euler_basis(moby, moby->angle);
    vars->f234 = 0.0f;
    f = vars->max_health;
    qzero_f4(&vars->velocity);
    angle = vu0_load_word_apart(&vars->f234, &pad);
    vars->health = f;
    vars->heading = moby->angle[2];
    vars->f230 = 0.0f;
    vars->f238 = 0.0f;
    vars->f23C = 0.0f;
    vars->f240 = 0.0f;
    limbs_rest(vars->limbs, angle, pad);

    vars->sound_handle = -1;
    gun_turret_clear_fire_state(moby);
    vars->f270 = -1;
    vars->shield_timer = 0;
    vars->shield_slot = 0;
    for (i = 0; i < 2; i++) {
        vars->shield_hit_time[i] = 0;
    }
    vars->f76 = 0;
    if (vars->has_legs) {
        turret_delete_walker(moby, 0);
        vars->legs = walker_legs_create(moby);
    } else if (vars->f274 == 0) {
        turret_create_ground_base(moby);
    }
    turret_update_orientation(moby, vars);
    turret_set_collision(moby, 1);
}
