/* Not matching yet: BYTES 11/624 (3 words differ) (tools/try_func.py func_L01_00407BC0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q f20, f30, f40;
} Rig;

typedef struct {
    vu0_q f0, f10, f20, f30;
    Rig *f40;
    u8 pad44[0x1C];
    vu0_q f60;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *fAC;
} Moby;

typedef struct {
    u8 pad0[0x590];
    vu0_q f590;
    u8 pad5A0[0x20];
    vu0_q f5C0;
    u8 pad5D0[0x1848 - 0x5D0];
    Moby *f1848;
    u8 pad184C[0x1A80 - 0x184C];
    vu0_q f1A80;
    u8 pad1A90[0x1AE0 - 0x1A90];
    s32 f1AE0;
    u8 pad1AE4[0x266D - 0x1AE4];
    u8 f266D;
    u8 pad266E[0x2CF0 - 0x266E];
    vu0_q f2CF0;
} Player;

extern vu0_q D_002301E0[2];
extern void func_L01_005A3348(Moby *, vu0_q, vu0_q, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Points the frame of a weapon from its muzzle at the target, the aim point or straight ahead. */
void func_L01_00407BC0(Moby *moby, Player *p, vu0_q pos) {
    Vars *vars = moby->fAC;
    vu0_q dir, axis, flip;

    vars->f30 = pos;
    if (p->f1848 != NULL) {
        func_L01_005A3348(p->f1848, pos, p->f5C0, 1.0f);
        p->f590 = p->f5C0;
        dir = p->f590;
    } else if (p->f266D == 0) {
        p->f5C0 = vars->f60;
        p->f590 = p->f5C0;
        dir = p->f590;
    } else {
        vu0_q aim = p->f1A80;

        if (length2(vu0_sub_xyz(aim, pos)) < 15.0f) {
            aim = vu0_add_xyz(D_002301E0[-2], vu0_scale_xyz(D_002301E0[0], vu0_const_x(0x40E00000)));
        }
        dir = unit_of(vu0_sub_xyz(aim, pos));
    }
    if (p->f1AE0 == 0 || dot(p->f2CF0, dir) <= 0.35f) {
        dir = vars->f40->f20;
    }
    vars->f0 = dir;
    axis = unit_of(cross(dir, vars->f40->f40));
    flip = vu0_from_quad(vu0_const_x(0xBF800000));
    vars->f10 = vu0_scale_xyz(axis, flip);
    vars->f20 = vu0_scale_xyz(unit_of(cross(vars->f10, vars->f0)), flip);
}
