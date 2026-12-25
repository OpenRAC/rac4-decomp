/* Not matching yet: BYTES 152/1768 (77 words differ) (tools/try_func.py func_L04_00498088 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

register vu0_q vf21_ __asm__("vf21");

/* A joint of a walker: its place and its turn. */
typedef struct {
    vu0_q place;
    vu0_q turn;
    vu0_q pad20[2];
} Joint;

/* What the walker's driver asks for. */
typedef struct {
    u8 pad000[0x268];
    f32 f268;
    u8 pad26C[0x2D8 - 0x26C];
    s32 flags;
    u8 pad2DC[0x2F0 - 0x2DC];
    f32 f2F0;
} Pilot;

struct Moby;

typedef struct {
    u8 pad000[0x2D0];
    Pilot *pilot;
    u8 pad2D4[0x2E0 - 0x2D4];
    f32 f2E0;
    u8 pad2E4[4];
    f32 f2E8[2];
    struct Moby *parts[2];
    f32 f2F8[2];
    f32 f300[2];
    u8 pad308[0x3F8 - 0x308];
    f32 f3F8;
    f32 f3FC;
    u8 pad400[0x420 - 0x400];
} Vars;

typedef struct Moby {
    u8 pad00[0x23];
    u8 alpha;
    u8 pad24[0x31 - 0x24];
    u8 f31;
    u16 f32_;
    u16 flags;
    u8 pad36[0xAC - 0x36];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

/* The joints of the hips and of the two flames. */
s32 D_00221A50[2] = { 4, 5 };
s32 D_00221A58[2] = { 6, 7 };
extern f32 func_00453B10(f32, f32);
extern f32 func_00453B58(f32, f32);
extern void func_004534A0(vu0_q *, vu0_q *, vu0_q *);
extern Moby *func_0046B930(s32, s32);
extern void func_0046BDD0(Moby *);
extern void func_00479820(Moby *, Moby *, s32, s32);
extern void func_L00_00695700(vu0_q *, f32);

/* The rows of a moby's matrix from its three angles. */
static __inline__ void euler_moby(Moby *moby, const f32 *angle) {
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

/* The quaternion of a turn about one axis: 0 for x, 1 for y, 2 for z. The library leaves its scratch word in $vf21. */
static __inline__ vu0_q axis_turn(s32 axis, f32 angle, s32 *vf15_) {
    vu0_q turn;
    vu0_q half;

    __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(turn));
    __asm__("mfc1 %0, %1" : "=r"(half) : "f"(angle * 0.5f));
    __asm__("qmtc2.ni %1, $vf15" : "=h"(*vf15_) : "r"(half) : "vf15");
    __asm__("vcallms 0xC60\n\t.set noreorder\n\tbeq %3, $0, 1f\n\taddi %1, %3, -1\n\t"
            "beq %1, $0, 2f\n\tnop\n\tb 3f\n\tvaddx.z %0, %0, $vf15x\n"
            "2:\tb 3f\n\tvaddx.y %0, %0, $vf15x\n"
            "1:\tvaddx.x %0, %0, $vf15x\n"
            "3:\n\t.set reorder\n\tvsuby.w %0, %0, $vf15y"
            : "+j"(turn), "=&r"(vf21_), "=h"(*vf15_) : "r"(axis), "2"(*vf15_) : "vf15");
    return turn;
}

/* The turn the other way round. */
static __inline__ vu0_q w_turned(vu0_q q) {
    vu0_q zero = vu0_clear();

    __asm__("vsub.w %0, %1, %0" : "+j"(q) : "j"(zero));
    return q;
}

/* Copies a vector. */
static __inline__ void copy(vu0_q *to, vu0_q from) {
    *to = from;
}

/* Where a joint lies in a walker's data. */
static __inline__ s32 joint_offset(s32 index) {
    return index * sizeof(Joint) + 0x420;
}

/* One of a walker's joints. */
static __inline__ Joint *joint_of(Vars *vars, s32 index) {
    s32 offset = joint_offset(index);

    return (Joint *)((u8 *)vars + offset);
}

/* One turn after another. */
static __inline__ vu0_q product(vu0_q first, vu0_q second) {
    vu0_q a, b, out;

    copy(&a, first);
    copy(&b, second);
    func_004534A0(&out, &a, &b);
    return out;
}

static __inline__ void turn_both(Joint *joint, vu0_q first, vu0_q second) {
    joint->turn = product(first, joint->turn);
    joint->turn = product(second, joint->turn);
}

static __inline__ f32 clamped(f32 x, f32 low, f32 high) {
    return fmax_asm(fmin_asm(x, high), low);
}
static __inline__ f32 clamp2(f32 x, f32 low, f32 high) {
    x = fmin_asm(x, high);
    x = fmax_asm(x, low);
    return x;
}

/* The three rows of m in the space of basis. */
static __inline__ void turn_basis(vu0_q *basis, const vu0_q *m) {
    vu0_q x = basis[0], y = basis[1], z = basis[2];
    vu0_q a = m[0], b = m[1], c = m[2];
    s32 acc;

    basis[0] = vu0_turn_row(a, x, y, z, acc);
    basis[1] = vu0_turn_row(b, x, y, z, acc);
    basis[2] = vu0_turn_row(c, x, y, z, acc);
}

static __inline__ s32 faded(f32 push) {
    f32 part = (push - 0.058177646f) / 0.23271057f;

    part = fmin_asm(part, 1.0f);
    return part * 128.0f;
}

/* Moves the hips and the two flames of a walker by what its driver asks for. A flame is there only while its push is large
 * enough. */
void func_L04_00498088(Moby *moby) {
    f32 push[2];
    Vars *vars = moby->vars;
    Pilot *pilot = vars->pilot;
    vu0_q first, second;
    s32 vf15;
    f32 ahead, side, sway, swing;
    Joint *joint;
    s32 i;

    if (pilot->flags & 8) {
        for (i = 0; i < 2; i++) {
            if (vars->parts[i] != 0) {
                func_0046BDD0(vars->parts[i]);
                vars->parts[i] = 0;
            }
        }
        return;
    }
    euler_moby(moby, moby->angle);
    {
        f32 a, b;

        b = pilot->f268 * -1.7f;
        a = clamped(pilot->f2F0 * 1.6f + vars->f2E0 * 0.0f, -0.53333336f, 0.53333336f);
        first = axis_turn(1, a, &vf15);
        second = axis_turn(1, b, &vf15);
    }
    {
        Joint *left = joint_of(vars, D_00221A50[0]);

        left->turn = product(first, left->turn);
        left->turn = product(second, left->turn);
    }
    {
        Joint *left = joint_of(vars, D_00221A50[1]);

        left->turn = product(first, left->turn);
        left->turn = product(w_turned(second), left->turn);
    }
    ahead = pilot->f2F0 * 1.25f + vars->f2E0 * 10.0f;
    ahead = fmin_asm(ahead, 0.4166667f);
    ahead = fmax_asm(ahead, -0.4166667f);
    side = pilot->f268 * -2.0f;
    push[0] = func_00453B10(ahead, side);
    push[1] = func_00453B58(ahead, side);
    sway = (vars->f3F8 + vars->f3FC) * -0.6f;
    for (i = 0; i < 2; i++) {
        Moby *part;
        Joint *joint;
        vu0_q rest;

        vars->f300[i] = func_00453B10(vars->f300[i], push[i]);
        swing = func_00453B10(vars->f300[i], sway);
        joint = joint_of(vars, D_00221A58[i]);
        first = axis_turn(1, swing, &vf15);
        rest = axis_turn(0, vars->f2E8[i], &vf15);
        joint->turn = rest;
        joint->turn = product(first, rest);
        if (push[i] < 0.058177646f) {
            if (vars->parts[i] != 0) {
                func_0046BDD0(vars->parts[i]);
                vars->parts[i] = 0;
            }
        } else {
            vu0_q m[3];

            part = vars->parts[i];
            if (part == 0) {
                part = func_0046B930(0x213C, 0);
                vars->parts[i] = part;
                part->f32_ = moby->f32_;
                part->flags |= 0x800;
                part->f31 = 1;
                vars->f2F8[i] = 0;
            }
            func_00479820(moby, part, D_00221A58[i], i * 2);
            vars->f2F8[i] = func_00453B10(vars->f2F8[i], push[i] * 0.22f);
            func_L00_00695700(m, vars->f2F8[i]);
            turn_basis(part->basis, m);
            part->alpha = (s32)(({ f32 r_; __asm__("min.s %0, %1, %2" : "=f"(r_) : "f"((push[i] - 0.058177646f) / 0.23271057f), "f"(1.0f)); r_; }) * 128.0f);

        }
    }
}
