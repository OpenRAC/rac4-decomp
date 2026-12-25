/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x30 - 0x20];
    u8 f30;
    u8 f31;
    s16 f32_;
    u8 pad34[0xC0 - 0x34];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct Vars {
    u8 pad000[0x6A];
    s16 f6A;
    s16 f6C;
    u8 pad06E[0x100 - 0x6E];
    u8 f100;
    u8 pad101[0x134 - 0x101];
    s32 f134;
    s32 f138;
    s32 f13C;
    f32 f140;
    u8 pad144[0x170 - 0x144];
    s32 f170;
    s32 f174;
    s32 f178;
    s32 f17C;
    s32 f180;
    s32 f184;
    s32 f188;
    s32 f18C;
    s32 f190;
    s32 f194;
    f32 f198;
    s32 f19C;
    f32 f1A0;
    f32 f1A4;
    f32 f1A8;
    f32 f1AC;
    s32 f1B0;
    s32 f1B4;
    f32 f1B8;
    f32 f1BC;
    s32 f1C0;
    s32 f1C4;
    s32 f1C8;
    s32 f1CC;
    s32 f1D0;
    u8 f1D4;
    u8 f1D5;
    u8 pad1D6[0x1DE - 0x1D6];
    u8 f1DE;
    u8 pad1DF[0xD90 - 0x1DF];
    vu0_q fD90;
    u8 padDA0[0xDE0 - 0xDA0];
    vu0_q fDE0;
} Vars;

extern Moby *level_splines[];
f32 func_00454208(f32, f32);
f32 func_00472EB8(f32, f32);
void func_00474368(void *, s32, s32);
void func_0047C570(void *, s32);
void func_L01_0048C410(void *arg0, vu0_q arg1, vu0_q *arg2);
void func_L01_0048C4C8();
void path_compute_segment_lengths(s32, s32);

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

static __inline__ vu0_q length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved);
    return root;
}

static __inline__ vu0_q offset(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

static __inline__ void turn_to(Vars *vars, vu0_q position, vu0_q angle) {
    vu0_q rotation[1];

    rotation[0] = angle;
    func_L01_0048C410(vars, position, rotation);
}

/* Initializes a carrier: resolves its path references, turns it toward its first target,
   randomizes the hover phases and picks its starting state. */
void func_L01_0048BD38(Moby *moby, Vars *vars) {
    s32 turn = 0;

    func_L01_0048C4C8(moby, vars);
    vars->fDE0 = moby->position;
    if (vars->f138 != -1) {
        path_compute_segment_lengths(vars->f134, 0);
        turn = 1;
    }
    path_compute_segment_lengths(vars->f13C, 0);
    moby->f30 = 0xFF;
    if (moby->f32_ < 0x80) {
        moby->f32_ = 0x80;
    }
    if (vars->f13C != -1 && turn == 0) {
        vu0_q direction = offset(moby->position, level_splines[vars->f13C]->position);


        qzero_r(moby->angle);
        moby->angle[1] = -func_00454208(vu0_read_x(length_xy(direction)), vec_z(direction));
        moby->angle[2] = func_00454208(vec_x(direction), vec_y(direction));
        euler_basis(moby, moby->angle);
    }
    turn_to(vars, moby->position, *(vu0_q *)moby->angle);
    vars->f18C = 0;
    vars->f188 = 0;
    vars->f1C8 = -1;
    vars->f1A0 = func_00472EB8(-0.3f, 0.3f);
    vars->f1A4 = func_00472EB8(0.0f, 3.1415927f);
    vars->f1A8 = func_00472EB8(0.0f, 3.1415927f);
    vars->f1AC = 1.0f;
    vars->f1BC = vars->f140;
    vars->f1B8 = vars->f140 * 0.20000002f;
    vars->f198 = 0.0f;
    vars->f1C4 = -1;
    vars->f180 = 0;
    vars->f1C0 = 0;
    vars->f170 = 0;
    vars->f174 = 0;
    vars->f178 = 0;
    vars->f17C = 0;
    vars->f1D0 = 0;
    vars->f1D5 = 0;
    vars->f1D4 = 0;
    vars->f1DE = 0;
    vars->f6C = 3;
    vars->f6A = 7;
    qzero_r(&vars->fD90);
    func_0047C570(moby, 8);
    if (vars->f100 != 0) {
        func_00474368(moby, 6, 5);
    } else {
        func_00474368(moby, 1, 0);
    }
}
