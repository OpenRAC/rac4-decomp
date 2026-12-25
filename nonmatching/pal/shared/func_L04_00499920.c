/* cflags: -ffast-math -mvu0-use-vf0-vf6 */
/* PAL near miss. BYTES 77/1768 (39 words differ).
 * Check: python3 tools/check_func.py --version pal func_L04_00499920 nonmatching/pal/shared/func_L04_00499920.c --diff */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x268];
    f32 turn;
    u8 pad26C[0x2D8 - 0x26C];
    s32 flags;
    u8 pad2DC[0x2F0 - 0x2DC];
    f32 throttle;
} Drive;

typedef struct {
    vu0_q place;
    vu0_q turn;
    vu0_q rest[2];
} Joint;

typedef struct {
    u8 pad000[0x2D0];
    Drive *drive;
    u8 pad2D4[0xC];
    f32 lean;
    u8 pad2E4[4];
    f32 roll[2];
    Moby *smoke[2];
    f32 spin[2];
    f32 angle[2];
    u8 pad308[0x3F8 - 0x308];
    f32 speedA;
    f32 speedB;
    u8 pad400[0x20];
    Joint joints[16];
} Vars;

struct Moby {
    u8 pad00[0x23];
    u8 alpha;
    u8 pad24[0x31 - 0x24];
    u8 f31;
    u16 f32;
    u16 flags;
    u8 pad36[0xAC - 0x36];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
    f32 angle[4];
};

s32 D_L04_00221B00[2] = {4, 5};
s32 D_L04_00221B08[2] = {6, 7};
extern void func_00453CB8(vu0_q *, vu0_q *, vu0_q *);
extern f32 func_00454328(f32, f32);
extern f32 func_00454370(f32, f32);
extern Moby *func_0046C1F0(s32, s32);
extern void func_0046C6B0(Moby *);
extern void func_0047A158(Moby *, Moby *, s32, s32);
extern void func_L00_00698EB8(vu0_q *, f32);

static __inline__ void euler_basis(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    moby->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    moby->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* The quaternion of a turn about an axis; state stands for $vf15 in all turns of the caller. */
static __inline__ vu0_q turn_about(s32 axis, f32 angle, s32 *state) {
    vu0_q turn, word, half, spare;

    __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(turn));
    __asm__("mfc1 %0, %1" : "=r"(half) : "f"(angle * 0.5f));
    __asm__("qmtc2.ni %1, $vf15" : "=h"(*state) : "r"(half) : "vf15");
    __asm__("vcallms 0xC60\n\t.set noreorder\n\tbeq %4, $0, 1f\n\taddi %2, %4, -1\n\t"
            "beq %2, $0, 2f\n\tnop\n\tb 3f\n\tvaddx.z %0, %0, $vf15x\n"
            "2:\tb 3f\n\tvaddx.y %0, %0, $vf15x\n"
            "1:\tvaddx.x %0, %0, $vf15x\n"
            "3:\n\t.set reorder\n\tvsuby.w %0, %0, $vf15y"
            : "+j"(turn), "=&r"(spare), "=r"(word), "=h"(*state) : "r"(axis), "3"(*state) : "vf15");
    vu0_vf21 = word;
    return turn;
}

/* A bare mul.s: -ffast-math folds a product with 0.0f, the disc keeps it. */
static __inline__ f32 fmul_asm(f32 a, f32 b) {
    f32 r;

    __asm__("mul.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* A number within two limits. */
static __inline__ f32 clamp(f32 v, f32 low, f32 high) {
    v = v > high ? high : v;
    v = v < low ? low : v;
    return v;
}

/* The product of two quaternions. */
static __inline__ vu0_q quat_product(vu0_q *a, vu0_q *b) {
    vu0_q product;

    func_00453CB8(&product, a, b);
    return product;
}

static __inline__ vu0_q quat_mul(vu0_q a, vu0_q b) {
    vu0_q left = a;
    vu0_q right = b;

    return quat_product(&left, &right);
}

/* The quaternion with the w lane of b taken from that of a. */
static __inline__ vu0_q sub_w(vu0_q a, vu0_q b) {
    __asm__("vsub.w %0, %1, %0" : "+j"(b) : "j"(a));
    return b;
}

/* Turns three rows by three others. */
static __inline__ void turn_rows(vu0_q *out, const vu0_q *in, const vu0_q *by) {
    vu0_q a = in[0], b = in[1], c = in[2];
    vu0_q x = by[0], y = by[1], z = by[2];
    s32 acc;

    out[0] = vu0_turn_row(a, x, y, z, acc);
    out[1] = vu0_turn_row(b, x, y, z, acc);
    out[2] = vu0_turn_row(c, x, y, z, acc);
}

void func_L04_00499920(Moby *moby) {
    Vars *vars = moby->vars;
    Drive *drive = vars->drive;
    s32 i;
    f32 aim[2];
    f32 steer, lean, run;
    s32 vf15;
    vu0_q turn, bend;

    if (drive->flags & 8) {
        for (i = 0; i < 2; i++) {
            if (vars->smoke[i] != NULL) {
                func_0046C6B0(vars->smoke[i]);
                vars->smoke[i] = NULL;
            }
        }
        return;
    }
    euler_basis(moby, moby->angle);
    steer = clamp(drive->throttle * 1.6f + fmul_asm(vars->lean, 0.0f), -0.64000005f, 0.64000005f);
    turn = turn_about(1, steer, &vf15);
    bend = turn_about(1, drive->turn * -1.7f, &vf15);
    {
        Joint *joint = &vars->joints[D_L04_00221B00[0]];

        joint->turn = quat_mul(turn, joint->turn);
        joint->turn = quat_mul(bend, joint->turn);
    }
    {
        Joint *joint = &vars->joints[D_L04_00221B00[1]];

        joint->turn = quat_mul(turn, joint->turn);
        joint->turn = quat_mul(sub_w(vu0_clear(), bend), joint->turn);
    }
    steer = clamp(drive->throttle * 1.25f + vars->lean * 10.0f, -0.50000006f, 0.50000006f);
    lean = drive->turn * -2.0f;
    aim[0] = func_00454328(steer, lean);
    aim[1] = func_00454370(steer, lean);
    run = (vars->speedA + vars->speedB) * -0.6f;
    for (i = 0; i < 2; i++) {
        Joint *joint;

        vars->angle[i] = func_00454328(vars->angle[i], aim[i]);
        turn = turn_about(1, func_00454328(vars->angle[i], run), &vf15);
        joint = &vars->joints[D_L04_00221B08[i]];
        joint->turn = turn_about(0, vars->roll[i], &vf15);
        joint->turn = quat_mul(turn, joint->turn);
        if (aim[i] < 0.06981318f) {
            if (vars->smoke[i] != NULL) {
                func_0046C6B0(vars->smoke[i]);
                vars->smoke[i] = NULL;
            }
        } else {
            Moby *smoke = vars->smoke[i];
            vu0_q m[3];
            f32 level;
            f32 rise;
            f32 span;

            if (smoke == NULL) {
                smoke = func_0046C1F0(0x213C, 0);
                vars->smoke[i] = smoke;
                smoke->f32 = moby->f32;
                smoke->f31 = 1;
                smoke->flags |= 0x800;
                vars->spin[i] = 0.0f;
            }
            func_0047A158(moby, smoke, D_L04_00221B08[i], i * 2);
            vars->spin[i] = func_00454328(vars->spin[i], aim[i] * 0.22f);
            func_L00_00698EB8(m, vars->spin[i]);
            turn_rows(smoke->basis, m, smoke->basis);
            rise = aim[i] - 0.06981318f;
            span = 0.2792527f;
            level = rise / span;
            level = level > 1.0f ? 1.0f : level;
            smoke->alpha = (s32)(level * 128.0f);
        }
    }
}
