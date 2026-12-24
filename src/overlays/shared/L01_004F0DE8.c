/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    s32 f00;
    u8 pad04[0x24];
    s32 f28;
} Sinking;

typedef struct {
    u8 pad00[0x250];
    vu0_q f250;
    u8 pad260[0x2C8 - 0x260];
    Sinking sinking;
} Vehicle;

typedef struct {
    u8 pad00[8];
    Vehicle *(*get)(void *);
} VehicleOps;

typedef struct {
    u8 pad00[0x4C];
    VehicleOps *ops;
    u8 pad50[0xC8 - 0x50];
    u16 surface[4];
    u8 padD0[0x270 - 0xD0];
    vu0_q wheels[4];
    u8 landed[4];
    f32 ground[4];
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[8];
    void *owner;
    u8 padBC[4];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern s32 func_004534D0(void *);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern s32 func_004E1F90(s32, s32, void *);
extern void func_L01_004F0A70(Moby *, vu0_q *, s32, s32, s32);
extern void func_L01_004F29E0(Moby *, Vars *, s32);
extern f32 func_L01_004F3028(vu0_q, s32 *, f32);
extern s32 func_L01_004F3128(Vars *, s32, s32 *);
extern void func_L01_006B31B0(void *);
extern void func_L01_006B3270(void *);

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

static __inline__ void scale_by(vu0_q *v, f32 k) {
    *v = vu0_scale_xyz(*v, vu0_float_x(k));
}

static __inline__ void move_by(vu0_q *v, vu0_q offset) {
    *v = vu0_add_xyz(*v, offset);
}

static __inline__ s32 near_ground(f32 a, f32 b, f32 slack) {
    return a <= b + slack;
}

/* Lets a wrecked vehicle sink: it tilts slowly, its wheels fall to the ground, and splashes come up around it. */
void func_L01_004F0DE8(Moby *moby) {
    vu0_q point;
    s32 surface;
    vu0_q side, front, up;
    Vars *vars = moby->vars;
    f32 rate = 0.025000002f;
    Vehicle *vehicle = vars->ops->get(moby->owner);
    s32 i;

    func_L01_006B31B0(moby->owner);
    if (vehicle->sinking.f00 == 0xB4) {
        func_004E1F90(4, 0, moby->owner);
        func_004E1F90(4, 0, moby);
    }
    if (vehicle->sinking.f00 >= 0x79 && vehicle->sinking.f00 % 6 == 0) {
        vu0_q *basis = moby->basis;

        side = basis[0];
        scale_by(&side, func_004725D8(-1.5f, 1.5f));
        front = basis[1];
        scale_by(&front, func_004725D8(-1.5f, 1.5f));
        up = basis[2];
        move_by(&side, front);
        scale_by(&up, func_004725D8(-3.0f, -2.0f));
        move_by(&side, up);
        point = side;
        func_L01_004F0A70(moby, &point, 3, func_00472590(5, 10), 2);
    }
    moby->angle[0] += 0.0023271057f;
    moby->angle[1] += 0.0017453293f;
    euler_basis(moby, moby->angle);
    moby->position = vu0_sub_z(moby->position, vu0_const_x(0x3CCCCCCE));
    vehicle->sinking.f28 = 0;
    qzero_r(&vehicle->f250);
    func_004534D0(&vehicle->sinking);
    for (i = 0; i < 4; i++) {
        if (func_L01_004F3128(vars, i, 0)) {
            vars->wheels[i] = vu0_sub_z(vars->wheels[i], vu0_float_x(rate + rate));
        } else if (vars->landed[i] == 0) {
            u8 hit;
            f32 *ground;

            vars->wheels[i] = vu0_sub_z(vars->wheels[i], vu0_lit_x(0.13333334f));
            ground = &vars->ground[i];
            *ground = func_L01_004F3028(vars->wheels[i], &surface, 1.5f);
            hit = near_ground(vu0_lane_z(vars->wheels[i]), *ground, 0.001f);
            if (hit) {
                vars->landed[i] = 1;
                vars->surface[i] = surface;
            } else if (func_L01_004F3128(vars, i, &surface)) {
                vars->surface[i] = surface;
            }
        }
    }
    func_L01_004F29E0(moby, vars, 0);
    func_L01_006B3270(moby->owner);
}
