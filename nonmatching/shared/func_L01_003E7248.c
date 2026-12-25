/* Not matching yet: BYTES 213/968 (85 words differ) (tools/try_func.py func_L01_003E7248 --diff). Not part of the build. */
/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

/*
 * vu0_quat_rows(rows, q, state, acc): the matrix of the quaternion q by the
 * VU0 program at 0xD28, stored to rows and left in vf27, vf28 and vf29.
 * vu0_quat_turn_row(v, state, acc): v turned by the three rows while they
 * are still in those registers.
 * vu0_turn_acc(v, m, acc): vu0_turn with the caller's ACC variable.
 */
#define vu0_quat_rows(rows, q, state, acc)                                                         \
    {                                                                                              \
        s32 in_;                                                                                   \
        __asm__("vmove.xyzw $vf15, %1" : "=h"(in_) : "j"(q) : "vf15");                             \
        __asm__("vcallms 0xD28\n\tvnop"                                                            \
                : "=h"(state), "=l"(acc) : "0"(in_) : "vf27", "vf28", "vf29");                     \
        __asm__("sqc2 $vf27, %0" : "=m"((rows)[0]) : "h"(state) : "memory");                       \
        __asm__("sqc2 $vf28, %0" : "=m"((rows)[1]) : "h"(state) : "memory");                       \
        __asm__("sqc2 $vf29, %0" : "=m"((rows)[2]) : "h"(state) : "memory");                       \
    }

#define vu0_quat_turn_row(v, state, acc)                                                           \
    __extension__({                                                                                \
        vu0_q r_, v_ = (v);                                                                        \
        __asm__("vmulax.xyzw ACC, $vf27, %1x" : "=l"(acc) : "j"(v_), "h"(state));                  \
        __asm__("vmadday.xyzw ACC, $vf28, %2y" : "=l"(acc) : "0"(acc), "j"(v_), "h"(state));       \
        __asm__("vmaddz.xyzw %0, $vf29, %2z" : "=&j"(r_) : "l"(acc), "j"(v_), "h"(state));         \
        r_;                                                                                        \
    })

#define vu0_turn_acc(v, m, acc)                                                                    \
    __extension__({                                                                                \
        vu0_q r_, v_ = (v);                                                                        \
        const vu0_q *m_ = (m);                                                                     \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m_[0]), "j"(v_));                     \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m_[1]), "j"(v_));          \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m_[2]), "j"(v_));          \
        __asm__("vmaddw.xyzw %0, $vf0, %2w" : "=&j"(r_) : "l"(acc), "j"(v_));                      \
        r_;                                                                                        \
    })

typedef struct Target {
    u8 pad0[0xF0];
    f32 rot[3];
} Target;

typedef struct View {
    u8 pad0[0x390];
    vu0_q up;
} View;

typedef struct Owner {
    s32 f0;
    u8 pad4[0x2EF0 - 4];
    Target *f2EF0;
    u8 pad2EF4[0x2EFC - 0x2EF4];
    View *f2EFC;
} Owner;

typedef struct Shot {
    vu0_q start;
    u8 pad10[0x20 - 0x10];
    u8 f20;
    u8 f21;
    u8 f22;
    u8 pad23[0x38 - 0x23];
    s32 f38;
    Owner *f3C;
    u8 pad40[4];
    s32 f44;
    u8 pad48[0x50 - 0x48];
    vu0_q dir;
} Shot;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 f20;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[0x32 - 0x31];
    s16 f32_;
    u16 f34;
    u8 pad36[0x90 - 0x36];
    s32 f90;
    u8 pad94[0xAC - 0x94];
    Shot *vars;
    u8 padB0[0xB8 - 0xB0];
    Target *fB8;
    u8 padBC[4];
    vu0_q basis[3];
} Moby;

extern Moby *func_0046B930(s32, s32);
extern f32 func_00453928(f32);
extern f32 func_00453940(f32);

#define cross_acc(old, a, b, acc)                                              \
    __extension__({                                                            \
        vu0_q r_ = (old), a_ = (a), b_ = (b);                                  \
        __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a_), "j"(b_));     \
        __asm__("vopmsub.xyz %0, %2, %3" : "+j"(r_) : "l"(acc), "j"(b_), "j"(a_)); \
        r_;                                                                    \
    })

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


/* Turns the three rows of m by the quaternion q. */
static __inline__ void spin_basis(vu0_q *m, vu0_q q) {
    vu0_q rows[3];
    vu0_q x, y, z;
    s32 state, acc;

    vu0_quat_rows(rows, q, state, acc);
    x = m[0];
    y = m[1];
    z = m[2];
    m[0] = vu0_quat_turn_row(x, state, acc);
    m[1] = vu0_quat_turn_row(y, state, acc);
    m[2] = vu0_quat_turn_row(z, state, acc);
}

/* Makes the three rows of m from the third row and an up vector. */
static __inline__ void orient(vu0_q *m, vu0_q ahead, const vu0_q *up) {
    m[2] = ahead;
    m[1] = vu0_cross_xyz(m[2], *up, m[2]);
    m[0] = vu0_cross_xyz(m[1], m[2], m[1]);
}

/* Creates a shot at pos with its basis from the owner's target, turned so that the third row points against dir. */
Moby *func_L01_003E7248(vu0_q *pos, vu0_q *start, s32 a2, Owner *owner, vu0_q *dir, s32 t1, s32 t2, s32 t3, s32 a8) {
    Moby *moby = func_0046B930(0x108F, 0x80);
    Shot *vars;
    vu0_q *m;
    vu0_q unit, up, back, axis, x, y, z;
    f32 half;
    s32 acc;

    if (moby == 0) {
        return 0;
    }
    moby->f20 = 0;
    moby->f34 |= 0x100;
    moby->f32_ = 0xFF;
    moby->f30 = 0xFF;
    vars = moby->vars;
    moby->pos = *pos;
    vars->start = *start;
    vars->dir = *dir;
    vars->f38 = a2;
    vars->f20 = t1;
    vars->f21 = t2;
    vars->f22 = t3;
    vars->f3C = owner;
    vars->f44 = a8;
    moby->f90 = owner->f0;
    if (owner != 0) {
        moby->fB8 = owner->f2EF0;
        euler_basis(moby, owner->f2EF0->rot);
    } else {
        moby->fB8 = 0;
        z = vu0_rotated_axis();
        y = vu0_rotate_lanes(z);
        x = vu0_rotate_lanes(y);
        moby->basis[0] = x;
        moby->basis[2] = z;
        moby->basis[1] = y;
    }
    orient(moby->basis, vars->start, &owner->f2EFC->up);
    unit = *dir;
    vu0_normalize(&unit);
    m = moby->basis;
    up = m[2];
    back = vu0_scale_xyz(unit, vu0_const_x(0xBF800000));
    axis = cross_acc(up, back, up, acc);
    {
        vu0_q saved[2];
        vu0_q sum = vu0_sum_acc(vu0_mul(up, back), vu0_ones(), acc);

        saved[0] = sum;
        half = vu0_read_x(sum) * 0.5f;
    }
    axis = vu0_scale_xyz(axis, vu0_float_x(func_00453940(half)));
    axis = vu0_set_w(axis, vu0_w_float(func_00453928(half)));
    spin_basis(m, axis);
    return moby;
}
