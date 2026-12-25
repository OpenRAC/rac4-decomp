/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct Moby {
    u8 pad000[0x10];
    vu0_q position;
    u8 state;
    u8 pad021[2];
    u8 f23;
    u8 pad024[0x48 - 0x24];
    f32 f48;
    u8 pad04C[0x55 - 0x4C];
    u8 f55;
    u8 pad056[0x69 - 0x56];
    u8 substate;
    u8 pad06A[0xAC - 0x6A];
    struct Vars *vars;
    u8 pad0B0[0xBE - 0xB0];
    u8 fBE;
    u8 pad0BF;
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    u8 pad00[0x34];
    s32 f34;
    u8 pad38[0x64 - 0x38];
    s32 f64;
    u8 pad68[0x7C - 0x68];
    s32 f7C;
    s32 f80;
    s32 f84;
    s32 f88;
    s32 f8C;
    f32 f90;
} Config;

typedef struct Vars {
    u8 pad000[0x148];
    s32 f148;
    s32 f14C;
    s32 f150;
    u8 pad154[0x166 - 0x154];
    u8 f166;
    u8 pad167[0x16A - 0x167];
    u8 f16A;
    u8 pad16B[0x170 - 0x16B];
    Moby *rider;
    Config *config;
    u8 pad178[0x188 - 0x178];
    s32 f188;
    u8 pad18C[0x190 - 0x18C];
    s32 f190;
    s32 f194;
    u8 pad198[0x1C8 - 0x198];
    s32 f1C8;
    u8 pad1CC[0x1D0 - 0x1CC];
    void *f1D0;
    u8 f1D4;
    u8 pad1D5[0x1DE - 0x1D5];
    u8 f1DE;
    u8 f1DF;
    u8 pad1E0[0xD70 - 0x1E0];
    vu0_q position;
    vu0_q angle;
} Vars;

typedef struct {
    u8 pad000[0x120];
    vu0_q f120;
} Walker;

extern s32 func_00453CE8(s32 *);
extern f32 func_00454328(f32, f32);
extern void func_0046C6B0(void *);
extern void func_00474148(void *, s32, s32, f32);
extern void func_00474368(void *, s32, s32);
extern Walker *func_00476ED0(void *);
extern s32 func_004E28D8(void *, s16);
extern s32 func_004E2EF0(s32, s32, void *);
extern s32 func_L01_0048BCD0(Moby *, Vars *);
extern void func_L01_0048BD38(Moby *, Vars *);
extern void func_L01_0048C0B0(Moby *, Vars *);
extern s32 func_L01_0048C438(Moby *, Vars *);
extern void func_L01_0048C5D0(Moby *, Vars *, f32 *, f32 *, f32 *);
extern void func_L01_0048C768(Moby *, Vars *);
extern f32 func_L01_0048CCA8(Moby *, Vars *, f32);
extern s32 func_L01_0048D000(Moby *, Vars *);
extern void func_L01_0048DC80(Moby *, Vars *, vu0_q *);
extern void func_L01_0048F480(Moby *, s32);
extern void func_L01_0048F5A0(Moby *, Vars *);
extern s32 func_L01_0048F610(Moby *, Vars *);
extern void rig_joints_aim(Moby *, Vars *);
extern void func_L01_0048FE80(Moby *, Vars *);
extern void func_L01_00490390(Moby *, Vars *);
extern void func_L01_00490428(Moby *, Vars *);
extern void func_L01_004905F8(Moby *, Vars *);
extern void func_L01_00490720(Moby *, Vars *, s32);
extern void func_L01_004907B0(Moby *, Vars *);
extern s32 func_L01_00553130(s32 *, void *, void *, void *, s32, s32, s32);
extern s32 func_L01_0056E308(void *);
extern void func_L01_00595F38(Moby *, s32);
extern s32 D_221280[2];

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

static __inline__ s32 entered_substate(Moby *moby) {
    if (!(moby->fBE & 2)) {
        moby->fBE |= 2;
        return 1;
    }
    return 0;
}

static __inline__ s32 entered_state(Moby *moby) {
    s32 first = !(moby->fBE & 1);

    if (first) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ void keep_sound(Vars *vars) {
    if (vars->config->f64 >= 0 && !func_004E28D8(vars->rider, vars->f1C8)) {
        vars->f1C8 = func_004E2EF0(vars->config->f64, 4, vars->rider);
    }
}

static __inline__ void save_angle(Vars *vars, const f32 *angle) {
    vars->angle = *(const vu0_q *)angle;
}

static __inline__ void place(Moby *moby, const vu0_q *position, const vu0_q *angle) {
    moby->position = *position;
    *(vu0_q *)moby->angle = *angle;
}

/* Updates a carrier that flies between waypoints with a rider on it: picks the rider's animation, waits, moves and attacks, then adds the hover motion and keeps the rider in place. */
void func_L01_0048B2D0(Moby *moby) {
    vu0_q saved;
    f32 lift, pitch, roll;
    Vars *vars = moby->vars;
    Walker *walker;
    s32 result;

    if (moby->state == 0) {
        func_L01_0048BD38(moby, vars);
        return;
    }
    if (func_L01_0048F610(moby, vars)) {
        return;
    }
    saved = moby->position;
    place(moby, &vars->position, &vars->angle);
    switch (moby->substate) {
    case 0:
    case 5:
        break;
    case 1:
        if (entered_substate(moby)) {
            func_00474148(vars->rider, vars->config->f7C, 0x8, 0.0f);
            vars->rider->f48 = 1.0f;
        }
        break;
    case 2:
        if (entered_substate(moby)) {
            func_00474148(vars->rider, vars->config->f80, 4, vars->config->f8C);
            vars->rider->f48 = vars->config->f90;
        }
        func_L01_0048FE80(moby, vars);
        break;
    case 3:
        if (entered_substate(moby)) {
            func_00474148(vars->rider, vars->config->f84, 0x8, 0.0f);
            vars->rider->f48 = 1.0f;
            if (vars->config->f88 >= 0) {
                func_004E2EF0(vars->config->f88, 0, vars->rider);
            }
        }
        if (vars->rider->f55 & 2) {
            func_L01_00595F38(moby, 1);
            func_00474148(vars->rider, vars->config->f7C, 0, 0.0f);
        }
        break;
    case 4:
        if (entered_substate(moby)) {
            func_L01_0048F5A0(moby, vars);
            return;
        }
        break;
    }
    switch (moby->state) {
    case 1:
        if (!func_L01_0048C438(moby, vars)) {
            return;
        }
        if (!func_L01_0048BCD0(moby, vars)) {
            func_0046C6B0(moby);
            return;
        }
        func_L01_00490720(moby, vars, 1);
        func_00474368(moby, 1, 1);
        vars->f188 = 0;
        func_L01_0048C768(moby, vars);
        vars->f1DE = 1;
        break;
    case 2:
        keep_sound(vars);
        result = func_L01_0048D000(moby, vars);
        if (result && vars->f188 == 0) {
            if (vars->f148 > 0) {
                func_00474368(moby, 3, -1);
                vars->f190 = vars->f148 + 60;
            } else {
                func_L01_0048C768(moby, vars);
            }
        } else if (result == 2) {
            Config *config = vars->config;

            if (vars->f1D0) {
                func_L01_00490390(moby, vars);
            }
            func_00474368(moby, 3, -1);
            vars->f190 = vars->f148 + 60;
            vars->f194 = vars->f166 % config->f34;
        }
        break;
    case 3:
        keep_sound(vars);
        if (func_00453CE8(&vars->f190)) {
            if (vars->f1D0 == 0 || vars->f1D4 || func_L01_0056E308(vars->f1D0)) {
                vars->f1D4 = 1;
                func_L01_0048C768(moby, vars);
            } else {
                func_L01_004905F8(moby, vars);
                if (!func_L01_0056E308(vars->f1D0)) {
                    vars->f190 = vars->f14C;
                } else {
                    vars->f1D4 = 1;
                    vars->f190 = vars->f150;
                }
            }
        }
        break;
    case 4:
        if (entered_state(moby)) {
            vars->f1DF = 0;
        }
        keep_sound(vars);
        result = func_L01_0048D000(moby, vars);
        if (vars->f16A) {
            if (result && vars->rider->f23 == 0) {
                func_L01_0048F480(moby, 1);
                return;
            }
            if (func_L01_0048CCA8(moby, vars, 16.0f) < 15.0f && !vars->f1DF) {
                func_L01_00553130(D_221280, vars->rider, &vars->rider->position, vars->rider->angle, 0, 0, 1);
                vars->f1DF = 1;
            }
        }
        break;
    case 5:
    case 6:
        break;
    }
    vars->position = moby->position;
    save_angle(vars, moby->angle);
    func_L01_0048C5D0(moby, vars, &lift, &pitch, &roll);
    moby->position = vu0_add_z(moby->position, vu0_load_x(lift));
    moby->angle[0] = func_00454328(moby->angle[0], pitch);
    moby->angle[1] = func_00454328(moby->angle[1], roll);
    euler_basis(moby, moby->angle);
    func_L01_0048DC80(moby, vars, &saved);
    func_L01_00490428(moby, vars);
    func_L01_004907B0(moby, vars);
    rig_joints_aim(moby, vars);
    if (vars->rider) {
        if (moby->state != 1) {
            func_L01_0048C0B0(moby, vars);
        }
        walker = func_00476ED0(vars->rider);
        if (walker) {
            walker->f120 = vu0_sub_xyz(moby->position, saved);
        }
        if (vars->f1DE) {
            vars->f1DE = 0;
            func_L01_00553130(D_221280, vars->rider, &vars->rider->position, vars->rider->angle, 0, 0, 0);
        }
    }
}
