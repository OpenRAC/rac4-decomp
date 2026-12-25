/* cflags: -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_axis_held.h"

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
    Joint joints[8];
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

/* One of a walker's joints. */
static __inline__ Joint *joint_of(Vars *vars, s32 index) {
    return &vars->joints[index];
}

/* Copies a vector. */
static __inline__ void copy(vu0_q *to, vu0_q from) {
    *to = from;
}

/* Holds a value between two bounds. */
static __inline__ f32 clamped(f32 x, f32 low, f32 high) {
    x = x > high ? high : x;
    return x < low ? low : x;
}

/* A value times a factor. */
static __inline__ void scale_to(f32 *out, f32 x, f32 scale) {
    *out = x * scale;
}

/* Sets a flag. */
static __inline__ void raise_flag(s32 *flag) {
    *flag = 1;
}

/* The turn the other way round. */
static __inline__ vu0_q turned_back(vu0_q q) {
    vu0_q cleared = vu0_clear();

    __asm__("vsub.w %0, %1, %0" : "+j"(q) : "j"(cleared));
    return q;
}

/* One row of a matrix. */
static __inline__ void set_row(vu0_q *row, const f32 *x, const f32 *y, const f32 *z) {
    *row = vu0_join(vu0_quad_floats(*x, *y), vu0_z_and_zero(*z));
}

/* One row of a matrix, with its last word. */
static __inline__ void set_row_with(vu0_q *row, const f32 *x, const f32 *y, const f32 *z, f32 w) {
    *row = vu0_join(vu0_quad_floats(*x, *y), vu0_quad_floats(*z, w));
}

/* The rows of a matrix from three angles. */
static __inline__ void euler_rows(vu0_q *rows, const f32 *angle, f32 zero) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    f32 x, y, z;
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
    x = cy * cz;
    y = cy * sz;
    z = -sy;
    set_row_with(&rows[0], &x, &y, &z, zero);
    x = cz * sxsy - cx * sz;
    y = cx * cz + sxsy * sz;
    z = cy * sx;
    set_row(&rows[1], &x, &y, &z);
    x = cxsy * cz + sx * sz;
    y = -cz * sx + cxsy * sz;
    z = cx * cy;
    set_row(&rows[2], &x, &y, &z);
}

/* One turn after another. */
static __inline__ vu0_q product(vu0_q first, vu0_q second) {
    vu0_q a, b, out;

    copy(&a, first);
    copy(&b, second);
    func_004534A0(&out, &a, &b);
    return out;
}

/* A turn round one axis. The line of its asm counts (gcse hashes it, and the stack slots follow the hash): not above line 90. */
static __inline__ void turn_to(vu0_q *turn, s32 axis, const f32 *angle, s32 *vf15) {
    *turn = vu0_turn_axis_direct(axis, *angle, *vf15);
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

/*
 * Moves the hips and the two flames of a walker by what its driver asks for. A flame is there only while its push is large enough.
 */
void func_L04_00498088(Moby *moby) {
    f32 push[2];
    Vars *vars = moby->vars;
    Pilot *pilot = vars->pilot;
    vu0_q first, second;
    s32 vf15;
    f32 ahead, side, sway, swing, lean, turn;
    Joint *left;
    s32 i, hip, upright;
    /*
     * FAKEMATCH: the zero of the first product and of the matrix's last column. Local-alloc ranks it by its three references and gives it
     * $f11; the disc has it behind the constants of the block, in $f17.
     */
    register f32 zero __asm__("$f17");

    raise_flag(&upright);
    if (pilot->flags & 8) {
        for (i = 0; i < 2; i++) {
            if (vars->parts[i] != 0) {
                func_0046BDD0(vars->parts[i]);
                vars->parts[i] = 0;
            }
        }
        return;
    }
    zero = 0.0f;
    euler_rows(moby->basis, moby->angle, zero);
    /*
     * FAKEMATCH: a test that leaves no code. The flag is still in memory while cse1 runs and cse2 folds the test, so its labels stand between
     * the set of the zero and the product `vars->f2E0 * zero` in both passes, and neither folds the product, which the disc keeps. The
     * compiler's own min.s and max.s need -ffast-math, and with it a product with a zero that cse sees is gone.
     */
    if (upright) {
        hip = D_00221A50[0];
    } else {
        hip = D_00221A50[1];
    }
    lean = pilot->f2F0 * 1.6f;
    turn = pilot->f268 * -1.7f;
    lean += vars->f2E0 * zero;
    lean = clamped(lean, -0.53333336f, 0.53333336f);
    turn_to(&first, 1, &lean, &vf15);
    turn_to(&second, 1, &turn, &vf15);
    left = joint_of(vars, hip);
    left->turn = product(first, left->turn);
    left->turn = product(second, left->turn);
    left = joint_of(vars, D_00221A50[1]);
    left->turn = product(first, left->turn);
    left->turn = product(turned_back(second), left->turn);
    ahead = pilot->f2F0 * 1.25f + vars->f2E0 * 10.0f;
    ahead = clamped(ahead, -0.4166667f, 0.4166667f);
    scale_to(&side, pilot->f268, -2.0f);
    push[0] = func_00453B10(ahead, side);
    push[1] = func_00453B58(ahead, side);
    sway = (vars->f3F8 + vars->f3FC) * -0.6f;
    for (i = 0; i < 2; i++) {
        Moby *part;
Joint *joint;        vu0_q rest;

        vars->f300[i] = func_00453B10(vars->f300[i], push[i]);
        swing = func_00453B10(vars->f300[i], sway);
        joint = joint_of(vars, D_00221A58[i]);
        turn_to(&first, 1, &swing, &vf15);
        turn_to(&rest, 0, &vars->f2E8[i], &vf15);
        joint->turn = rest;
        joint->turn = product(first, rest);
        if (push[i] < 0.058177646f) {
            if (vars->parts[i] != 0) {
                func_0046BDD0(vars->parts[i]);
                vars->parts[i] = 0;
            }
        } else {
            vu0_q m[3];
            f32 fade, span;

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
            fade = push[i] - 0.058177646f;
            span = 0.23271057f;
            fade = fade / span;
            fade = fade > 1.0f ? 1.0f : fade;
            part->alpha = (s32)(fade * 128.0f);
        }
    }
}
