/* cflags: @divpad -mvu0-use-vf0-vf14 */
/* PAL near miss. SIZE ours 6120 / disc 6152.
 * Check: python3 tools/check_func.py --version pal func_L00_005E47C0 nonmatching/pal/shared/func_L00_005E47C0.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q r[4];
} Matrix;

typedef struct Particle {
    vu0_q f0;
    struct Particle *f10;
    u16 f14;
    u16 f16;
    u16 f18;
    s8 f1A;
    s8 f1B;
    s8 f1C;
    u8 pad1D[3];
} Particle;

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    Matrix f0;
    Matrix f40;
    Matrix f80;
    Matrix fC0;
    vu0_q f100;
    vu0_q f110;
    Vec4 f120;
    Vec4 f130;
    vu0_q f140;
    Vec4 f150;
    vu0_q f160;
    f32 f170;
    f32 f174;
    s32 f178;
    s32 f17C;
    Particle f180[490];
    Particle *f3EC0;
    Particle *f3EC4;
    f32 f3EC8;
    f32 f3ECC;
    f32 f3ED0;
    f32 f3ED4;
    f32 f3ED8;
    f32 f3EDC;
    u16 f3EE0;
    u8 pad3EE2[0xE];
    vu0_q f3EF0;
    vu0_q f3F00;
    f32 f3F10;
    f32 f3F14;
    f32 f3F18;
    f32 f3F1C;
    f32 f3F20;
    f32 f3F24;
    u8 pad3F28[8];
} Snow;

typedef struct {
    Matrix f0;
    u8 pad40[0x80];
    Matrix fC0;
    u8 pad100[0x40];
    vu0_q f140;
} View;

typedef struct {
    u8 pad0[0xA0];
    f32 fA0;
    u8 padA4[0xEC];
    vu0_q f190[2];
    u8 pad1B0[0x60];
    f32 f210;
    f32 f214;
} Display;

extern Snow D_L00_00270FC0;
extern u8 D_L00_00274EF0[8][8];
extern View D_00229B80;
extern Display D_L01_0023FF40;
extern vu0_q D_L00_00223160;
extern s32 D_0021DE40;
extern s32 D_00221F20;
extern f32 sqrtf(f32);
extern void func_00453E20(void *, s32, s32);
extern void func_L00_0067D328(s32);
extern void func_L00_005E4310(void);

#define Q(v) (*(vu0_q *)&(v))
static inline f32 z_of(vu0_q v) { return ((f32 *)&v)[2]; }
#define Z(v) z_of(v)

typedef struct {
    vu0_q q[14];
} Planes;

static inline void copy_matrix(Matrix *dst, const Matrix *src) {
    *dst = *src;
}

static inline void next_random(void) {
    vu0_q v;
    __asm__("vrinit R, %0w" : : "j"(D_L00_00270FC0.f160));
    __asm__("vrxor R, %0x" : : "j"(D_L00_00270FC0.f160));
    v = D_L00_00270FC0.f160;
    __asm__("vmr32.xyz %0, %0" : "+j"(v));
    D_L00_00270FC0.f160 = v;
    __asm__("vrnext.w %0, R" : "+j"(v));
    D_L00_00270FC0.f160 = v;
}

static inline void transpose(Matrix *m) {
    vu0_q a = m->r[0], b = m->r[1], c = m->r[2], d = m->r[3];
    vu0_q ab = __builtin_pextlw(b, a);
    vu0_q cd = __builtin_pextlw(d, c);
    vu0_q ab2 = __builtin_pextuw(b, a);
    vu0_q cd2 = __builtin_pextuw(d, c);
    m->r[0] = pcpyld_asm(cd, ab);
    m->r[1] = __builtin_pcpyud(ab, cd);
    m->r[2] = pcpyld_asm(cd2, ab2);
    m->r[3] = __builtin_pcpyud(ab2, cd2);
}

#define turn(q, m)                                                                                \
    __extension__({                                                                               \
        vu0_q v_ = q;                                                                             \
        __asm__("vmulax.xyz ACC, %1, %2x" : "=f"(acc) : "j"((m)->r[0]), "j"(v_));                 \
        __asm__("vmadday.xyz ACC, %2, %3y" : "=f"(acc) : "0"(acc), "j"((m)->r[1]), "j"(v_));      \
        __asm__("vmaddz.xyz %0, %2, %0z" : "+j"(v_) : "f"(acc), "j"((m)->r[2]));                  \
        v_;                                                                                       \
    })

static inline u64 pair_fw(f32 lo, s32 hi) {
    u64 r;
    s32 a, b;
    __asm__("pextlw %0, %3, %4" : "=r"(r), "=r"(a), "=r"(b) : "r"(hi), "r"(lo));
    return r;
}

static inline u64 pair_wf(s32 lo, f32 hi) {
    u64 r;
    s32 a, b;
    __asm__("pextlw %0, %3, %4" : "=r"(r), "=r"(a), "=r"(b) : "r"(hi), "r"(lo));
    return r;
}

static inline u64 pair(f32 lo, f32 hi) {
    u64 r;
    s32 a, b;
    __asm__("pextlw %0, %3, %4" : "=r"(r), "=r"(a), "=r"(b) : "r"(hi), "r"(lo));
    return r;
}

static inline vu0_q vec4(f32 x, f32 y, f32 z, f32 w) {
    return vu0_pack(pair(x, y), pair(z, w));
}

static inline f32 sqrt_s(f32 x) { f32 r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }
static inline u64 zero_pair(void) {
    return vu0_pair_const(0, 0);
}

#define MAKE_PLANES(p, tx, ty, near, far, m) \
    { \
    r = 1.0f / sqrt_s(tx * tx + 1.0f); \
    (p)[0] = turn(vu0_pack(pair_fw(r, 0), pair_fw(r * tx, 0)), m); \
    (p)[1] = turn(vu0_pack(pair_fw(-r, 0), pair_fw(r * tx, 0)), m); \
    r = 1.0f / sqrt_s(ty * ty + 1.0f); \
    (p)[2] = turn(vu0_pack(pair_wf(0, r), pair_fw(r * ty, 0)), m); \
    (p)[3] = turn(vu0_pack(pair_wf(0, -r), pair_fw(r * ty, 0)), m); \
    (p)[4] = turn(vu0_pack(zero_pair(), pair(1.0f, -near)), m); \
    (p)[5] = turn(vu0_pack(zero_pair(), pair_wf(0xBF800000, far)), m); \
    }

static inline u64 one_zero(void) {
    return vu0_pair_const(0x3F800000, 0);
}

static inline u64 zero_one(void) {
    return vu0_pair_const(0, 0x3F800000);
}

#define turn4(q, m)                                                                               \
    __extension__({                                                                               \
        vu0_q v_ = q;                                                                             \
        vu0_q r_;                                                                                 \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=f"(acc) : "j"((m)->r[0]), "j"(v_));                \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=f"(acc) : "0"(acc), "j"((m)->r[1]), "j"(v_));     \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=f"(acc) : "0"(acc), "j"((m)->r[2]), "j"(v_));     \
        __asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r_) : "f"(acc), "j"((m)->r[3]), "j"(v_));        \
        r_;                                                                                       \
    })

static inline vu0_q abs_xyz(vu0_q v) {
    __asm__("vabs.xyz %0, %0" : "+j"(v));
    return v;
}

static inline f32 adda_y(vu0_q v) {
    f32 acc;
    __asm__("vadday.xyzw ACC, %1, %1y" : "=f"(acc) : "j"(v));
    return acc;
}

static inline f32 adda_yx(vu0_q v) {
    f32 acc;
    __asm__("vadday.x ACC, %1, %1y" : "=f"(acc) : "j"(v));
    return acc;
}

static inline vu0_q madd_z(f32 acc, vu0_q ones, vu0_q v) {
    vu0_q sum;
    __asm__("vmaddz.x %0, %2, %3z" : "=j"(sum) : "f"(acc), "j"(ones), "j"(v));
    return sum;
}

static inline vu0_q ones_abs(void) {
    vu0_q v;
    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(v));
    return v;
}

static inline vu0_q ones_dot(void) {
    vu0_q v;
    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(v));
    return v;
}

#define sum_abs(q) \
    __extension__({ \
        vu0_q w_ = abs_xyz(q); \
        vu0_q o_ = ones_abs(); \
        vu0_q saved_[1]; \
        acc = adda_y(w_); \
        __asm__("vmaddz.x %0, %2, %3z" : "=j"(w_) : "f"(acc), "j"(o_), "j"(w_)); \
        saved_[0] = w_; \
        vu0_read_x(w_); \
    })

#define dot3(a, b) \
    __extension__({ \
        vu0_q w_ = vu0_mul(a, b); \
        vu0_q o_ = ones_dot(); \
        vu0_q saved_[1]; \
        acc = adda_yx(w_); \
        __asm__("vmaddz.x %0, %2, %3z" : "=j"(w_) : "f"(acc), "j"(o_), "j"(w_)); \
        saved_[0] = w_; \
        vu0_read_x(w_); \
    })


static inline f32 dot4(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q v = vu0_mul(a, b);
    __asm__("vadday.x ACC, %0, %0y\n\tvmaddaz.x ACC, %1, %0z\n\tvmaddw.x %0, %1, %0w" : "+j"(v) : "j"(vu0_ones()));
    saved[0] = v;
    return vu0_read_x(v);
}

static inline vu0_q add_w(vu0_q v, f32 d) {
    vu0_q x = vu0_float_x(d);
    __asm__("vaddx.w %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static inline vu0_q sub_w(vu0_q v, f32 d) {
    vu0_q x = vu0_float_x(d);
    __asm__("vsubx.w %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static inline s32 not_less(f32 a, f32 b) {
    s32 r = a >= b;
    return (u8)r;
}

static inline f32 elapsed(void) {
    return (f32)(D_L00_00270FC0.f17C - D_L00_00270FC0.f178) * 0.016666668f;
}

#define WRAP(axis, get, D)                                                              \
    if (get(D_L00_00270FC0.f120) < 0.0f) {                                              \
        vu0_q v = Q(D_L00_00270FC0.f120);                                                   \
        vu0_q x = vu0_load_x(D_L00_00270FC0.f3ECC);                                         \
        __asm__("vaddx." axis " %0, %0, %1x" : "+j"(v) : "j"(x));                       \
        Q(D_L00_00270FC0.f120) = v;                                                         \
    } else if (not_less(get(D_L00_00270FC0.f120), D_L00_00270FC0.f3ECC)) {                  \
        vu0_q v = Q(D_L00_00270FC0.f120);                                                   \
        vu0_q x = vu0_float_x(D_L00_00270FC0.f3ECC);                                        \
        __asm__("vsubx." axis " %0, %0, %1x" : "+j"(v) : "j"(x));                       \
        Q(D_L00_00270FC0.f120) = v;                                                         \
    }
#define GETX(v) vu0_read_x(Q(v))
#define GETY(v) vec_y(Q(v))
#define GETZ(v) vec_z(Q(v))

static inline vu0_q set_x(vu0_q v, f32 a) {
    vu0_q x = vu0_float_x(a);
    __asm__("vaddx.x %0, $vf0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static inline vu0_q set_y(vu0_q v, f32 a) {
    vu0_q x = vu0_float_x(a);
    __asm__("vaddx.y %0, $vf0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static inline vu0_q vmax3(vu0_q a, vu0_q b) {
    __asm__("vmax.xyz %0, %0, %1" : "+j"(a) : "j"(b));
    return a;
}

static inline vu0_q vmin3(vu0_q a, vu0_q b) {
    __asm__("vmini.xyz %0, %0, %1" : "+j"(a) : "j"(b));
    return a;
}

static inline f32 round_down(f32 d, f32 size, f32 scale) {
    s32 n = (s32)(d * scale);

    if (d < 0.0f) {
        return size * (f32)(n - 1);
    }
    return size * (f32)n;
}

static inline f32 snap(f32 v, f32 origin) {
    return origin + round_down(v - origin, D_L00_00270FC0.f3ECC, D_L00_00270FC0.f3ED4);
}

static inline void translation(Matrix *m, vu0_q pos) {
    m->r[0] = vu0_pack(one_zero(), zero_pair());
    m->r[1] = vu0_pack(zero_one(), zero_pair());
    m->r[2] = vu0_pack(zero_pair(), one_zero());
    m->r[3] = vu0_pack(pair(-vec_x(pos), -vec_y(pos)), pair_fw(-vec_z(pos), 0x3F800000));
}

#define VIEW_MATRIX(m, pos, view)          \
    translation(m, pos);                   \
    (m)->r[0] = turn4((m)->r[0], view);    \
    (m)->r[1] = turn4((m)->r[1], view);    \
    (m)->r[2] = turn4((m)->r[2], view);    \
    (m)->r[3] = turn4((m)->r[3], view);

static inline void spline_matrix(Matrix *m, f32 a) {
    m->r[0] = vec4(-a, 2.0f - a, a - 2.0f, a);
    m->r[1] = vec4(a + a, a - 3.0f, 3.0f - (a + a), -a);
    m->r[2] = vu0_pack(pair_fw(-a, 0), pair_fw(a, 0));
    m->r[3] = vu0_pack(zero_one(), zero_pair());
}

#define NEAR_MASK(mask, v)                         \
    mask = 0;                                      \
    for (j2 = 0; j2 < 14; j2++) {                  \
        if (dot4(v, planes[j2]) < 0.0f) {  \
            mask |= 1 << j2;                       \
        }                                          \
    }

#define EMIT(X, Y, Z)                              \
    *(f32 *)vp = X; vp += 4;                       \
    *(f32 *)vp = Y; vp += 4;                       \
    *(f32 *)vp = Z; vp += 4;                       \
    *(s32 *)vp = p->f18; vp += 4;                  \
    *(vu0_q *)vp = p->f0; vp += 16;                \
    if (n >= 250) {                                \
        tag[3] = addr | (n << 16) | 0x6C000000;    \
        addr += n;                                 \
        n = 0;                                     \
        tag = (s32 *)vp;                           \
        vp += 16;                                  \
        tag[0] = 0;                                \
        tag[1] = 0;                                \
        tag[2] = 0;                                \
        tag[3] = 0x6C000000;                       \
    }

/* Moves the falling particles around the camera, finds the ones in view and builds their drawing packet. */
void func_L00_005E47C0(void) {
    vu0_q planes[14];
    Matrix inv;
    f32 acc;
    f32 r, x, y, z, w, gx, gy, bx, by, bz;
    s32 i, j, k, j2;
    s32 cell0, cell1, cell2;
    s32 *start, *tag, *countp;
    s32 pkt, vp;
    s32 n, addr;
    u32 count;
    Particle *p, **link;

    D_L00_00270FC0.f140 = vu0_scale_xyz(D_L00_00223160, vu0_scalar(0x44800000));
    D_L00_00270FC0.f140 = vu0_sub_z(D_L00_00270FC0.f140, vu0_load_x(D_L00_00270FC0.f3F1C));
    D_L00_00270FC0.f140 = vu0_set_w(D_L00_00270FC0.f140, vu0_w_bits(0));
    D_L00_00270FC0.f178 = D_L00_00270FC0.f17C;
    D_L00_00270FC0.f17C = D_0021DE40;
    D_L00_00270FC0.f170 = D_L00_00270FC0.f174;
    D_L00_00270FC0.f174 += (f32)(D_L00_00270FC0.f17C - D_L00_00270FC0.f178) / (D_L00_00270FC0.f3F24 * 60.0f);
    if (D_L00_00270FC0.f170 >= 1.0f) {
        D_L00_00270FC0.f170 -= 1.0f;
        D_L00_00270FC0.f174 -= 1.0f;
        next_random();
    }

    copy_matrix(&D_L00_00270FC0.f0, &D_L00_00270FC0.f40);
    copy_matrix(&D_L00_00270FC0.f40, &D_00229B80.f0);
    copy_matrix(&D_L00_00270FC0.f80, &D_L00_00270FC0.fC0);
    copy_matrix(&D_L00_00270FC0.fC0, &D_00229B80.fC0);
    D_L00_00270FC0.f100 = vu0_add_xyz(D_L00_00270FC0.f110, vu0_scale_xyz(D_L00_00270FC0.f140, vu0_float_x((f32)(D_L00_00270FC0.f17C - D_L00_00270FC0.f178) * 0.016666668f)));
    D_L00_00270FC0.f110 = vu0_scale_xyz(D_00229B80.f140, vu0_scalar(0x44800000));

    x = vec_x(Q(D_L00_00270FC0.f150));
    y = vec_y(Q(D_L00_00270FC0.f150));
    z = vec_z(Q(D_L00_00270FC0.f150));
    w = vec_w(Q(D_L00_00270FC0.f150));
    gx = x * 2048.0f / D_L01_0023FF40.f210;
    gy = y * 2048.0f / D_L01_0023FF40.f214;
    n = 13;
    do {
        n--;
    } while (n != -1);
    copy_matrix(&inv, &D_L00_00270FC0.f40);
    vu0_transpose(inv.r, inv.r);
    MAKE_PLANES(&planes[0], x, y, z, w, &inv);
    MAKE_PLANES(&planes[6], gx, gy, z, w, &inv);
    for (i = 5; i >= 0; i--) {
        f32 d = D_L00_00270FC0.f3EC8 * 0.5f * sum_abs(planes[5 - i]);
        planes[5 - i] = add_w(planes[5 - i], d);
    }
    for (i = 5; i >= 0; i--) {
        f32 d = D_L00_00270FC0.f3EC8 * 0.5f * sum_abs(planes[11 - i]);
        planes[11 - i] = sub_w(planes[11 - i], d);
    }
    planes[12] = Q(D_L00_00270FC0.f3EF0);
    planes[13] = Q(D_L00_00270FC0.f3EF0);
    planes[12] = add_w(planes[12], D_L00_00270FC0.f3EC8 * 0.5f * sum_abs(Q(D_L00_00270FC0.f3EF0)));
    planes[13] = sub_w(planes[13], D_L00_00270FC0.f3EC8 * 0.5f * sum_abs(Q(D_L00_00270FC0.f3EF0)));
    planes[12] = add_w(planes[12], dot3(D_L00_00270FC0.f100, Q(D_L00_00270FC0.f3EF0)));
    planes[13] = add_w(planes[13], dot3(D_L00_00270FC0.f100, Q(D_L00_00270FC0.f3EF0)));
    Q(D_L00_00270FC0.f120) = vu0_add_xyz(Q(D_L00_00270FC0.f120), vu0_scale_xyz(D_L00_00270FC0.f140, vu0_float_x((f32)(D_L00_00270FC0.f17C - D_L00_00270FC0.f178) * 0.016666668f)));
    WRAP("x", GETX, 0)
    WRAP("y", GETY, 1)
    WRAP("z", GETZ, 2)

    {
    Vec4 corner;
    vu0_q center;
    vu0_q lo, hi, min, max, dir;

    min = vu0_pack(vu0_pair_const(0x4E6E6B28, 0x4E6E6B28), vu0_pair_const(0x4E6E6B28, 0x3F800000));
    max = vu0_pack(vu0_pair_const(0xCE6E6B28, 0xCE6E6B28), vu0_pair_const(0xCE6E6B28, 0x3F800000));
    Q(corner) = vu0_set_w(Q(corner), vu0_w_bits(0x3F800000));
    for (i = 0; i < 2; i++) {
        Q(corner) = vu0_set_z(Q(corner), vu0_float_x(i ? z : w));
        for (j = 0; j < 2; j++) {
            f32 cz = corner.z;
            Q(corner) = set_y(Q(corner), j == 0 ? -y * cz : y * cz);
            for (k = 0; k < 2; k++) {
                vu0_q v;
                f32 cz = corner.z;
                Q(corner) = set_x(Q(corner), k == 0 ? -x * cz : x * cz);
                v = turn(Q(corner), &inv);
                min = vmin3(min, v);
                max = vmax3(max, v);
            }
        }
    }

    {
    s32 size[3];
    Matrix previous;
    Matrix current;
    Matrix m;

    lo = Q(D_L00_00270FC0.f110);
    hi = lo;
    lo = vu0_add_xyz(lo, min);
    hi = vu0_add_xyz(hi, max);
    center = lo;
    center = vu0_add_xyz(center, hi);
    center = vu0_scale_xyz(center, vu0_const_x(0x3F000000));
    center = vu0_sub_xyz(center, vu0_scale_xyz(vu0_pack(vu0_pair_const(0x3FC00000, 0x3FC00000), vu0_pair_const(0x3FC00000, 0)), vu0_float_x(D_L00_00270FC0.f3ECC)));
    bx = snap(vec_x(lo), ((Vec4 *)&Q(D_L00_00270FC0.f120))->x);
    by = snap(vec_y(lo), ((Vec4 *)&Q(D_L00_00270FC0.f120))->y);
    bz = snap(vec_z(lo), ((Vec4 *)&Q(D_L00_00270FC0.f120))->z);
    Q(D_L00_00270FC0.f130) = vu0_pack(pair(bx, by), pair_fw(bz, 0x3F800000));
    dir = Q(D_L00_00270FC0.f130);
    cell0 = (s32)((vec_x(lo) - vec_x(dir)) * D_L00_00270FC0.f3ED0);
    cell1 = (s32)((vec_y(lo) - vec_y(dir)) * D_L00_00270FC0.f3ED0);
    cell2 = (s32)((vec_z(lo) - vec_z(dir)) * D_L00_00270FC0.f3ED0);
    size[0] = (s32)((vec_x(hi) - vec_x(dir)) * D_L00_00270FC0.f3ED0) - cell0 + 1;
    size[1] = (s32)((vec_y(hi) - vec_y(dir)) * D_L00_00270FC0.f3ED0) - cell1 + 1;
    size[2] = (s32)((vec_z(hi) - vec_z(dir)) * D_L00_00270FC0.f3ED0) - cell2 + 1;
    func_00453E20(D_L00_00274EF0, 0, size[0] * 8);
    func_L00_0067D328(0xB);
    link = &D_L00_00270FC0.f3EC0;
    func_L00_005E4310();

    start = (s32 *)D_00221F20;
    *(s32 *)D_00221F20 = 0x10000000;
    *(s32 *)(D_00221F20 + 4) = 0;
    *(s32 *)(D_00221F20 + 8) = 0x1000404;
    *(s32 *)(D_00221F20 + 12) = 0x6C000000;
    tag = start;
    D_00221F20 += 16;
    vp = D_00221F20;
    VIEW_MATRIX(&previous, D_L00_00270FC0.f100, &D_L00_00270FC0.f80)
    *(Matrix *)vp = previous;
    vp += 0x40;
    VIEW_MATRIX(&current, D_L00_00270FC0.f110, &D_L00_00270FC0.fC0)
    *(Matrix *)vp = current;
    vp += 0x40;
    *(u64 *)vp = 0x90AE400000008001ULL; vp += 8;
    *(s32 *)vp = 0x34343431; vp += 4;
    *(s32 *)vp = 4; vp += 4;
    *(f32 *)vp = D_L00_00270FC0.f3F20; vp += 4;
    countp = (s32 *)vp; vp += 4;
    *(f32 *)vp = D_L00_00270FC0.f3F10; vp += 4;
    *(f32 *)vp = D_L00_00270FC0.f3F14; vp += 4;
    *(vu0_q *)vp = Q(D_L01_0023FF40.f190[0]);
    *(f32 *)(vp + 12) = D_L00_00270FC0.f3EC8;
    vp += 16;
    *(vu0_q *)vp = Q(D_L01_0023FF40.f190[1]);
    *(f32 *)(vp + 12) = (D_L00_00270FC0.f150.w + D_L00_00270FC0.f3EC8 * 0.6f) / D_L01_0023FF40.fA0;
    vp += 16;
    *(vu0_q *)vp = D_L00_00270FC0.f3F00;
    vp += 16;
    *(vu0_q *)vp = D_L00_00270FC0.f3EF0;
    vp += 16;
    {
        vu0_q r[1];
        vu0_q u;
        f32 t;

        spline_matrix(&m, D_L00_00270FC0.f3ED8);
        t = D_L00_00270FC0.f170;
        u = vu0_pack(pair(t * t * t, t * t), pair_fw(t, 0x3F800000));
        u = turn4(u, &m);
        r[0] = u;
        *(vu0_q *)vp = vu0_scale(u, vu0_float_x(D_L00_00270FC0.f3F20 / D_L00_00270FC0.f3EC8));
        vp += 16;
        t = D_L00_00270FC0.f174;
        u = vu0_pack(pair(t * t * t, t * t), pair_fw(t, 0x3F800000));
        u = turn4(u, &m);
        r[0] = u;
        *(vu0_q *)vp = vu0_scale(u, vu0_float_x(D_L00_00270FC0.f3F20 / D_L00_00270FC0.f3EC8));
        vp += 16;

    }
    *(vu0_q *)vp = D_L00_00270FC0.f160;
    vp += 16;

    count = 0;
    addr = 0;
    n = ((vp - (s32)start) >> 4) - 1;
    while ((p = *link) != NULL) {
        s32 ix, iy, iz, nx, ny, nz;
        s32 mask;
        f32 px, py, pz;
        vu0_q v;

        ix = p->f1A;
        iy = p->f1B;
        iz = p->f1C;
        p->f14 = p->f16;
        px = vec_x(Q(D_L00_00270FC0.f130)) + D_L00_00270FC0.f3EC8 * ((f32)ix + 0.5f);
        py = vec_y(Q(D_L00_00270FC0.f130)) + D_L00_00270FC0.f3EC8 * ((f32)iy + 0.5f);
        pz = vec_z(Q(D_L00_00270FC0.f130)) + D_L00_00270FC0.f3EC8 * ((f32)iz + 0.5f);
        nx = (s32)((px - vec_x(center)) * D_L00_00270FC0.f3ED4) - 1;
        ny = (s32)((py - vec_y(center)) * D_L00_00270FC0.f3ED4) - 1;
        nz = (s32)((pz - vec_z(center)) * D_L00_00270FC0.f3ED4) - 1;
        ix = ix - cell0 - nx * 8;
        iy = iy - cell1 - ny * 8;
        iz = iz - cell2 - nz * 8;
        px -= D_L00_00270FC0.f3ECC * (f32)nx;
        py -= D_L00_00270FC0.f3ECC * (f32)ny;
        pz -= D_L00_00270FC0.f3ECC * (f32)nz;
        v = vu0_sub_xyz(vu0_pack(pair(px, py), pair_fw(pz, 0x3F800000)), D_L00_00270FC0.f110);
        NEAR_MASK(mask, v)
        p->f16 = mask;
        if (ix >= 0 && ix < 8 && iy >= 0 && iy < 8 && iz >= 0 && iz < 8) {
            D_L00_00274EF0[ix][iy] |= 1 << iz;
        }
        if (D_L00_00270FC0.f3EE0 & (p->f14 & p->f16)) {
            *link = p->f10;
            p->f10 = D_L00_00270FC0.f3EC4;
            D_L00_00270FC0.f3EC4 = p;
        } else {
            n += 2;
            count++;
            EMIT(px, py, pz)
            if (count >= 490) {
                goto done;
            }
            link = &p->f10;
        }
    }
    if (count < 490) {
        f32 ox = D_L00_00270FC0.f130.x + D_L00_00270FC0.f3EC8 * ((f32)cell0 + 0.5f);

        for (i = 0; i < size[0]; i++) {
            f32 oy = D_L00_00270FC0.f130.y + D_L00_00270FC0.f3EC8 * ((f32)cell1 + 0.5f);
            f32 px = ox + D_L00_00270FC0.f3EC8 * (f32)i;

            for (j = 0; j < size[1]; j++) {
                if (D_L00_00274EF0[i][j] + 1 != 1 << size[2]) {
                    f32 oz = D_L00_00270FC0.f130.z + D_L00_00270FC0.f3EC8 * ((f32)cell2 + 0.5f);
                    f32 py = oy + D_L00_00270FC0.f3EC8 * (f32)j;

                    for (k = 0; k < size[2]; k++) {
                        if (!((D_L00_00274EF0[i][j] >> k) & 1)) {
                            f32 pz = oz + D_L00_00270FC0.f3EC8 * (f32)k;
                            s32 mask;
                            vu0_q v = vu0_sub_xyz(vu0_pack(pair(px, py), pair_fw(pz, 0x3F800000)), D_L00_00270FC0.f110);

                            NEAR_MASK(mask, v)
                            if (!(mask & D_L00_00270FC0.f3EE0)) {
                                p = D_L00_00270FC0.f3EC4;
                                D_L00_00270FC0.f3EC4 = p->f10;
                                p->f1A = cell0 + i;
                                p->f1B = cell1 + j;
                                p->f1C = cell2 + k;
                                p->f16 = mask;
                                p->f14 = 0xFFFF;
                                p->f18 = (s32)D_L00_00270FC0.f3F18;
                                p->f10 = D_L00_00270FC0.f3EC0;
                                D_L00_00270FC0.f3EC0 = p;
                                n += 2;
                                count++;
                                EMIT(px, py, pz)
                                if (count >= 490) {
                                    goto done;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
done:
    *countp = count;
    if (n > 0) {
        tag[3] = addr | (n << 16) | 0x6C000000;
        D_00221F20 = vp;
    } else {
        D_00221F20 = (s32)tag;
    }
    *(s32 *)D_00221F20 = 0x14000000;
    *(s32 *)(D_00221F20 + 4) = 0x11000000;
    *(s32 *)(D_00221F20 + 8) = 0x10000000;
    *(s32 *)(D_00221F20 + 12) = 0;
    n = (D_00221F20 - (s32)start) >> 4;
    D_00221F20 += 16;
    start[0] = n + 0x10000000;
    if (count == 0) {
        D_00221F20 = (s32)start;
    }
    }
    }
}
