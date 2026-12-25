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
} D_00222C10;
extern struct {
    u32 *value;
} D_00222C14;
extern struct {
    TexCoord *value;
} D_00222C18;
extern vu0_q D_003A66D0[2];
extern vu0_q D_003A66F0[2];

/* The two corners of the inner edge and of the outer edge of a strip. */
vu0_q *D_00221680__pal = D_003A66D0;
vu0_q *D_00221684 = D_003A66F0;

extern f32 func_00454158(f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00475FB0(f32, f32, f32);
extern void func_0044D960(void *, s32, s32, s32);
extern void func_0044DBE0(void *, s32);
extern void func_0044DFE0(void *, s32, s32, s32);

/*
 * Each step on a vector is a worker that takes addresses (.._to) and a front that takes values. The turns and sums of
 * the function share one variable for ACC (acc), so that two chains never mix; they are macros for that reason.
 */

/* A point turned by three axes and moved to an origin. */
#define turn_to(out, v, m, origin, acc)                                                       \
    __extension__({                                                                           \
        vu0_q *out_ = (out);                                                                  \
        const vu0_q *in_ = (v), *at_ = (origin);                                              \
        *out_ = vu0_turn_onto_acc(*in_, m, *at_, acc);                                        \
    })
#define turned(v, m, origin, acc)                                                             \
    __extension__({                                                                           \
        vu0_q point_ = (v), origin_ = (origin), turned_;                                      \
        turn_to(&turned_, &point_, m, &origin_, acc);                                         \
        turned_;                                                                              \
    })

/* x, y and z times the x of scale. */
static __inline__ void scale_to(vu0_q *out, const vu0_q *v, const vu0_q *scale) {
    *out = vu0_scale_xyz(*v, *scale);
}

static __inline__ vu0_q scaled(vu0_q v, vu0_q scale) {
    vu0_q r;

    scale_to(&r, &v, &scale);
    return r;
}

/* The zero vector. */
static __inline__ void clear_to(vu0_q *out) {
    *out = vu0_clear();
}

static __inline__ vu0_q cleared(void) {
    vu0_q r;

    clear_to(&r);
    return r;
}

/* v with the w of a quaternion: zero minus the y of lanes, the cosine. */
static __inline__ void set_w_to(vu0_q *out, const vu0_q *v, const vu0_q *zero, const vu0_q *lanes) {
    *out = vu0_sub_y_w(*v, *zero, *lanes);
}

static __inline__ vu0_q with_w(vu0_q v, vu0_q zero, vu0_q lanes) {
    vu0_q r;

    set_w_to(&r, &v, &zero, &lanes);
    return r;
}

/* The sine and cosine of half an angle, in x and y. */
static __inline__ void half_lanes_to(vu0_q *out, const f32 *angle) {
    s32 vf15;

    *out = vu0_c60_apart(*angle * 0.5f, vf15);
}

static __inline__ vu0_q half_lanes(f32 angle) {
    vu0_q r;

    half_lanes_to(&r, &angle);
    return r;
}

/* A quaternion times the root of 2, as the turn below wants it. */
static __inline__ void widen_to(vu0_q *out, const vu0_q *quat) {
    *out = vu0_scale_root2_apart(*quat);
}

static __inline__ vu0_q widened(vu0_q quat) {
    vu0_q r;

    widen_to(&r, &quat);
    return r;
}

/* v turned by a widened quaternion. */
static __inline__ void spin_to(vu0_q *out, const vu0_q *v, const vu0_q *quat) {
    *out = vu0_spin_back(*v, *quat);
}

static __inline__ vu0_q spun(vu0_q v, vu0_q quat) {
    vu0_q r;

    spin_to(&r, &v, &quat);
    return r;
}

/* The quaternion of a turn by an angle around a unit vector. */
static __inline__ vu0_q quat_of(vu0_q unit, f32 angle) {
    vu0_q lanes = half_lanes(angle);
    vu0_q v = scaled(unit, lanes);

    return with_w(v, cleared(), lanes);
}

static __inline__ void quat_of_to(vu0_q *out, const vu0_q *unit, const f32 *angle) {
    *out = quat_of(*unit, *angle);
}

/* Scales *unit to length 1; a zero vector stays zero. */
#define normalize(unit, acc)                                                                  \
    __extension__({                                                                           \
        vu0_q *unit_at_ = (unit);                                                             \
        vu0_normalize_sum(unit_at_, vu0_sum_acc(vu0_mul(*unit_at_, *unit_at_), vu0_ones(), acc)); \
    })

/* Sets *quat to the turn by an angle around *axis. */
#define axis_quat(quat, axis, angle, acc)                                                     \
    __extension__({                                                                           \
        vu0_q *quat_to_ = (quat);                                                             \
        const vu0_q *axis_at_ = (axis);                                                       \
        vu0_q unit_ = *axis_at_;                                                              \
        f32 angle_ = (angle);                                                                 \
        normalize(&unit_, acc);                                                               \
        quat_of_to(quat_to_, &unit_, &angle_);                                                \
    })

/* Sets *to to a vector turned by an angle around *axis. */
#define turn_about(to, in, axis, angle, acc)                                                  \
    __extension__({                                                                           \
        vu0_q *to_ = (to);                                                                    \
        vu0_q quat_, vec_ = (in);                                                             \
        axis_quat(&quat_, axis, angle, acc);                                                  \
        *to_ = spun(vec_, widened(quat_));                                                    \
    })

/* A length along the third of three axes. */
static __inline__ vu0_q along(const vu0_q *axes, f32 length) {
    return scaled(axes[2], vu0_float_x(length));
}

/* The z axis. */
static __inline__ vu0_q up_axis(void) {
    vu0_q xy = vu0_pair_const_q(0, 0);
    vu0_q zw = vu0_pair_const_q(0x3F800000, 0);

    return pcpyld_asm(zw, xy);
}

/* Colour and texture place of a corner. */
static __inline__ void set_corner(s32 n, u32 colour) {
    D_00222C14.value[n] = colour;
    D_00222C18.value[n].u = 0.0f;
    D_00222C18.value[n].v = 0.0f;
}

/* Draws the shape of a charge: four strips of two edges each, turned a quarter further each time, that pulse in size. */
void func_L01_0044B2A8(Moby *moby) {
    vu0_q m[3];
    vu0_q point;
    vu0_q axis;
    Vars *vars = moby->vars;
    f32 scale = 1.0f;
    f32 size;
    f32 pulse;
    s16 kind;
    u32 tone;
    u32 inner, outer;
    s32 i, j, k, n, acc;

    if (vec_z(vu0_neg_xyz(moby->basis[2])) > 0.0f) {
        scale = 2.0f;
    }
    size = scale * (vars->fF0 != 5 ? 0.3f : 0.5f);
    kind = vars->fF0;
    inner = 0xFF301010;
    outer = 0x80000000;
    /* FAKEMATCH: a second set of the same colour that leaves no code. Combine folds it, and outer is then a constant without
     * a REG_EQUAL note: GCC keeps it on the stack, as the disc does, and does not make it again in the loops. */
    if (kind == 0) {
        outer = 0x80000000;
    }
    if (kind != 5) {
        inner = 0xFF102030;
    }
    if (vars->f138 == -1 && kind != 5) {
        tone = inner;
        if (kind == 0) {
            tone = 0xFF103010;
        }
        /* FAKEMATCH: equal arms, no code: the test's use of kind != 5 lengthens the life of that value past the constant 5
         * beside it, so global-alloc gives the constant $a1 and the value $a2. */
        if (kind != 5) {
            inner = tone;
        } else {
            inner = tone;
        }
    }
    pulse = func_00454158(vars->fFC) * 0.5f + 0.5f;
    vars->fFC = func_00454328(vars->fFC, 0.12566371f);
    size *= func_00475FB0(0.8f, 1.1f, pulse);
    axis = up_axis();
    for (i = 0; i < 4; i++) {
        func_0044D960(&D_00222C10, 1, 1, 1);
        func_0044DBE0(&D_00222C10, 0x16);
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
            /* FAKEMATCH: a dead store, set again below: gcse numbers moby->basis in front of the first turn, which decides its
             * stack slot among the values kept over the loops. */
            vu0_q at = along(moby->basis, -size);

            point = D_00221680__pal[j];
            turn_about(&point, point, &axis, i * 90.0f * 0.017453292f, acc);
            set_corner(n, inner);
            at = turned(point, moby->basis, moby->position, acc);
            D_00222C10.value[n] = at;
            n++;
            point = D_00221684[j];
            turn_about(&point, point, &axis, i * 90.0f * 0.017453292f, acc);
            set_corner(n, outer);
            D_00222C10.value[n] = turned(point, moby->basis, moby->position, acc);
            D_00222C10.value[n] = vu0_add_xyz(D_00222C10.value[n], along(moby->basis, -size));
            n++;
        }
        for (k = 1; k >= 0; k--) {
            point = D_00221680__pal[k];
            turn_about(&point, point, &axis, i * 90.0f * 0.017453292f, acc);
            set_corner(n, inner);
            D_00222C10.value[n] = turned(point, m, moby->position, acc);
            n++;
            point = D_00221684[k];
            turn_about(&point, point, &axis, i * 90.0f * 0.017453292f, acc);
            set_corner(n, outer);
            D_00222C10.value[n] = turned(point, m, moby->position, acc);
            D_00222C10.value[n] = vu0_add_xyz(D_00222C10.value[n], along(moby->basis, -size));
            n++;
        }
        D_00222C14.value[n] = D_00222C14.value[0];
        D_00222C18.value[n].u = D_00222C18.value[0].u;
        D_00222C18.value[n].v = D_00222C18.value[0].v;
        D_00222C10.value[n] = D_00222C10.value[0];
        n++;
        D_00222C14.value[n] = D_00222C14.value[1];
        D_00222C18.value[n].u = D_00222C18.value[1].u;
        D_00222C18.value[n].v = D_00222C18.value[1].v;
        D_00222C10.value[n] = D_00222C10.value[1];
        n++;
        func_0044DFE0(&D_00222C10, n, 1, 1);
    }
}
