/* Not matching yet: BYTES 4/712 (tools/try_func.py func_L01_004EB4D0 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q turn;
    u8 pad10[0x30];
} Limb;

typedef struct {
    u8 pad000[0x250];
    vu0_q f250;
    u8 pad260[0x2E0 - 0x260];
    u8 f2E0;
    u8 pad2E1[7];
    f32 f2E8;
    f32 f2EC;
    s32 f2F0;
} Body;

typedef struct {
    u8 pad000[0x54];
    s32 f54;
    u8 pad058[0x76 - 0x58];
    s16 f76;
    u8 pad078[0x2E0 - 0x78];
    Body *body;
    u8 pad2E4[0x2F0 - 0x2E4];
    u8 f2F0;
    u8 pad2F1[2];
    u8 f2F3;
    s32 f2F4;
    f32 f2F8;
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
    s32 f358;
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

extern void func_00473A88(void *, s32, s32);
extern void func_L01_004E7800(Moby *, Vars *);
extern void func_L01_004E7980(Moby *, s32);
extern void func_L01_004E7A20(Moby *, s32);
extern void func_L01_004E7A90(Moby *);
extern void func_L01_004EB408(Moby *);
extern s32 func_L01_004EF620(Moby *);

typedef struct {
    f32 vf15;
    f32 vf21;
} AxisRegs;

static __inline__ vu0_q axis_turn(vu0_q q, s32 axis, AxisRegs *regs, s32 state, s32 *left) {
    s32 a, b;

    __asm__ __volatile__("vcallms 0xC60\n\t.set noreorder\n\tbeq %4, $0, 1f\n\taddi %3, %4, -1\n\t"
            "beq %3, $0, 2f\n\tnop\n\tb 3f\n\tvaddx.z %0, %0, $vf15x\n"
            "2:\tb 3f\n\tvaddx.y %0, %0, $vf15x\n"
            "1:\tvaddx.x %0, %0, $vf15x\n"
            "3:\t.set reorder"
            : "+j"(q), "=&r"(a), "=&r"(b), "=&r"(*left) : "r"(axis), "m"(*regs), "h"(state) : "vf15");
    __asm__("vsuby.w %0, %0, $vf15y" : "+j"(q) : "h"(state));
    return q;
}

static __inline__ s32 load_word(const f32 *p, s32 *pad) {
    f32 x;
    s32 w;
    __asm__("lwc1 %0, %3\n\tmfc1 %1, %0" : "=&f"(x), "=r"(w), "=r"(*pad) : "m"(*p));
    return w;
}

static __inline__ s32 word2(f32 v, s32 *pad) {
    s32 w;
    __asm__("mfc1 %0, %2" : "=r"(w), "=r"(*pad) : "f"(v));
    return w;
}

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
    AxisRegs regs;
    s32 state;
    s32 i;

    __asm__("qmtc2.ni %2, $vf15" : "=m"(regs), "=h"(state) : "r"(angle), "r"(pad) : "vf15");
    for (i = 0; i < 2; i++) {
        vu0_q *out = &limbs[i].turn;
        s32 left;

        *out = axis_turn(vu0_clear(), 1, &regs, state, &left);
        __asm__("qmtc2.ni %1, $vf21" : "=h"(state) : "r"(left) : "vf21");
    }
}

/* Sets an object and its body up again: upright pose, limbs at rest, counters cleared, then its place on the ground. */
void func_L01_004EB4D0(Moby *moby) {
    Vars *vars = moby->vars;
    Body *body = vars->body;
    s32 angle;
    s32 pad;
    s32 size;
    s32 i;

    func_00473A88(moby, 2, -1);
    moby->flags &= ~2;
    euler_basis(moby, moby->angle);
    qzero_f4(&body->f250);
    body->f2F0 = 0;
    body->f2E0 = 0;
    body->f2E8 = body->f2EC = vars->f54;
    vars->f300 = 0.0f;
    vars->f2F8 = moby->angle[2];
    vars->f2FC = 0.0f;
    vars->f304 = 0.0f;
    vars->f308 = 0.0f;
    vars->f30C = 0.0f;
    angle = word2(vars->f300, &pad);
    limbs_rest(vars->limbs, angle, pad);

    vars->f352 = -1;
    size = 0x40;
    func_L01_004EB408(moby);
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
    if (vars->f2F0) {
        func_L01_004E7A20(moby, 0);
        vars->f2F4 = func_L01_004EF620(moby);
    } else if (vars->f358 == 0) {
        func_L01_004E7A90(moby);
    }
    func_L01_004E7800(moby, vars);
    func_L01_004E7980(moby, 1);
}
