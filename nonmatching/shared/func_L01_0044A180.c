/* Not matching yet: BYTES 149/2296 (99 words differ) (tools/try_func.py func_L01_0044A180 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 u;
    f32 v;
} TexCoord;

typedef struct {
    u8 pad0[0xF0];
    s16 fF0;
    u8 padF2[10];
    f32 fFC;
    u8 pad100[0x38];
    s16 f138;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern struct {
    vu0_q *value;
} D_00222B10;
extern struct {
    u32 *value;
} D_00222B14;
extern struct {
    TexCoord *value;
} D_00222B18;
extern vu0_q D_003A66D0[2];
extern vu0_q D_003A66F0[2];

vu0_q *D_002215D0 = D_003A66D0;
vu0_q *D_002215D4 = D_003A66F0;

extern f32 func_00453940(f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_004756D0(f32, f32, f32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044D938(void *, s32, s32, s32);

/* The unit vector of a vector without length: zero in x, y and z. */
static __inline__ vu0_q no_direction(void) {
    vu0_q zero;

    __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
    return zero;
}

/* Scales *unit to length 1, given the sum of its squares; a zero vector stays zero. */
static __inline__ void unit_from_sum(vu0_q *unit, vu0_q sum) {
    vu0_q saved[2];
    s32 bits, q;

    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        vu0_q r;
        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
        *unit = r;
    } else {
        *unit = saved[1] = no_direction();
    }
}

/* The sums below share one variable for ACC, so that two chains never mix. */
#define normalize(unit, acc)                                                                  \
    __extension__({                                                                           \
        vu0_q *at_ = (unit);                                                                  \
        unit_from_sum(at_, vu0_sum_acc(vu0_mul(*at_, *at_), vu0_ones(), acc));                \
    })

#define turn_point(v, m, origin, acc)                                                         \
    __extension__({                                                                           \
        vu0_q in_ = (v), out_;                                                                \
        const vu0_q *m_ = (m);                                                                \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m_[0]), "j"(in_));               \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m_[1]), "j"(in_));    \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m_[2]), "j"(in_));    \
        out_ = (origin);                                                                      \
        __asm__("vmaddw.xyzw %0, %0, $vf0w" : "+j"(out_) : "l"(acc));                         \
        out_;                                                                                 \
    })

/* A quaternion times the square root of 2. */
static __inline__ vu0_q root2_scaled(vu0_q q) {
    s32 word;
    vu0_q x;

    __asm__("lui %0, 0x3FB5" : "=r"(word));
    __asm__("ori %0, %0, 0x4F3" : "+r"(word));
    __asm__("qmtc2 %1, %0" : "=j"(x) : "r"(word));
    __asm__("vmulx.xyzw %0, %1, %2x" : "=j"(q) : "j"(q), "j"(x));
    return q;
}

/* The quaternion of a turn around an axis. */
#define axis_quat(quat, axis, angle, acc)                                                     \
    __extension__({                                                                           \
        vu0_q *quat_to_ = (quat);                                                             \
        const vu0_q *axis_at_ = (axis);                                                       \
        vu0_q unit_ = *axis_at_, lanes_of_;                                                   \
        f32 half_ = (angle);                                                                  \
        s32 vf15_;                                                                            \
        normalize(&unit_, acc);                                                               \
        lanes_of_ = vu0_c60_apart(half_ * 0.5f, vf15_);                                       \
        *quat_to_ = vu0_sub_y_w(vu0_scale_xyz(unit_, lanes_of_), vu0_clear(), lanes_of_);     \
    })

/* A vector turned around an axis. */
#define turn_about(to, in, axis, angle, acc)                                                  \
    __extension__({                                                                           \
        vu0_q *to_ = (to);                                                                    \
        vu0_q quat_, vec_ = (in);                                                             \
        axis_quat(&quat_, axis, angle, acc);                                                  \
        *to_ = vu0_spin_back(vec_, root2_scaled(quat_));                                      \
    })

/* A length along the third axis. */
static __inline__ vu0_q along(const vu0_q *axes, f32 length) {
    return vu0_scale_xyz(axes[2], vu0_float_x(length));
}

/* A colour from its four parts. */
static __inline__ u32 packed(s32 r, s32 g, s32 b, s32 a) {
    union {
        u32 word;
        u8 part[4];
    } c;

    c.part[0] = r;
    c.part[1] = g;
    c.part[2] = b;
    c.part[3] = a;
    return c.word;
}

/* The z axis. */
static __inline__ vu0_q up_axis(void) {
    return pcpyld_asm(vu0_pair_const_q(0x3F800000, 0), vu0_pair_const_q(0, 0));
}

/* Draws the shape of a charge: four strips of two edges each, turned a quarter further each time, that pulse in size. */
void func_L01_0044A180(Moby *moby) {
    vu0_q m[3];
    vu0_q point;
    vu0_q axis;
    Vars *vars = moby->vars;
    f32 scale = 1.0f;
    f32 size;
    f32 pulse;
    s16 kind;
    u32 inner, outer;
    s32 i, j, k, n, acc;

    if (vec_z(vu0_neg_xyz(moby->basis[2])) > 0.0f) {
        scale = 2.0f;
    }
    size = scale * (vars->fF0 != 5 ? 0.3f : 0.5f);
    kind = vars->fF0;
    inner = 0xFF301010;
    if (kind != 5) {
        inner = 0xFF102030;
    }
    outer = packed(0, 0, 0, 0x80);
    if (vars->f138 == -1 && kind != 5) {
        if (kind == 0) {
            inner = 0xFF103010;
        }
    }
    pulse = func_00453940(vars->fFC) * 0.5f + 0.5f;
    vars->fFC = func_00453B10(vars->fFC, 0.104719765f);
    size *= func_004756D0(0.8f, 1.1f, pulse);
    axis = up_axis();
    for (i = 0; i < 4; i++) {
        func_0044D2B8(&D_00222B10, 1, 1, 1);
        func_0044D538(&D_00222B10, 0x16);
        m[0] = moby->basis[0];
        m[1] = moby->basis[1];
        m[2] = moby->basis[2];
        if (i == 0 || i == 2) {
            m[1] = vu0_neg_xyz(m[1]);
        } else {
            m[0] = vu0_neg_xyz(m[0]);
        }
        n = 0;
        for (j = 0; j < 2; j++) {
            point = D_002215D0[j];
            turn_about(&point, point, &axis, i * 90.0f * 0.017453292f, acc);
            D_00222B14.value[n] = inner;
            D_00222B18.value[n].u = 0.0f;
            D_00222B18.value[n].v = 0.0f;
            D_00222B10.value[n] = turn_point(point, moby->basis, moby->position, acc);
            n++;
            point = D_002215D4[j];
            turn_about(&point, point, &axis, i * 90.0f * 0.017453292f, acc);
            D_00222B14.value[n] = outer;
            D_00222B18.value[n].u = 0.0f;
            D_00222B18.value[n].v = 0.0f;
            D_00222B10.value[n] = turn_point(point, moby->basis, moby->position, acc);
            D_00222B10.value[n] = vu0_add_xyz(D_00222B10.value[n], along(moby->basis, -size));
            n++;
        }
        for (k = 1; k >= 0; k--) {
            point = D_002215D0[k];
            turn_about(&point, point, &axis, i * 90.0f * 0.017453292f, acc);
            D_00222B14.value[n] = inner;
            D_00222B18.value[n].u = 0.0f;
            D_00222B18.value[n].v = 0.0f;
            D_00222B10.value[n] = turn_point(point, m, moby->position, acc);
            n++;
            point = D_002215D4[k];
            turn_about(&point, point, &axis, i * 90.0f * 0.017453292f, acc);
            D_00222B14.value[n] = outer;
            D_00222B18.value[n].u = 0.0f;
            D_00222B18.value[n].v = 0.0f;
            D_00222B10.value[n] = turn_point(point, m, moby->position, acc);
            D_00222B10.value[n] = vu0_add_xyz(D_00222B10.value[n], along(moby->basis, -size));
            n++;
        }
        D_00222B14.value[n] = D_00222B14.value[0];
        D_00222B18.value[n].u = D_00222B18.value[0].u;
        D_00222B18.value[n].v = D_00222B18.value[0].v;
        D_00222B10.value[n] = D_00222B10.value[0];
        n++;
        D_00222B14.value[n] = D_00222B14.value[1];
        D_00222B18.value[n].u = D_00222B18.value[1].u;
        D_00222B18.value[n].v = D_00222B18.value[1].v;
        D_00222B10.value[n] = D_00222B10.value[1];
        n++;
        func_0044D938(&D_00222B10, n, 1, 1);
    }
}
