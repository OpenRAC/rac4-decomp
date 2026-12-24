/* Not matching yet: SIZE ours 4352 / disc 4328 (tools/try_func.py func_L02_003C6480 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 w0;
    s32 w4;
    u8 pad8[0x1C];
    f32 f24;
    f32 f28;
    f32 f2C;
    u8 b30, b31, b32, pad33, b34, b35, b36;
    u8 pad37[0x15];
    f32 f4C;
    u8 pad50[0x14];
    s8 c64[6];
} WaterSurface;

#define C0(T, o) (*(T *)(D_00223578 + (o)))

#define SCALE_BY(v, s) __asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(s))
#define ADD_TO_X(v, s) __asm__("vaddx.x %0, %0, %1x" : "+j"(v) : "j"(s))
#define ADD_TO_Y(v, s) __asm__("vaddx.y %0, %0, %1x" : "+j"(v) : "j"(s))

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

extern u8 D_0021DE31;
extern s32 D_0021DDB8;
typedef struct {
    Vec pos;
    u8 pad10[0x10];
    Vec m[4];
} Camera;
extern Camera D_0022CD40;
typedef struct {
    u8 pad0[0xB0];
    f32 fB0, fB4;
    u8 padB8[0xD8];
    vu0_q f190, f1A0;
    u8 pad1B0[0x20];
    f32 f1D0, f1D4;
} View;
extern View D_0023C9C0;
extern s32 D_0023CA70[];
extern s32 D_0023CA74[];
f32 D_00220A48 = 0;
extern s32 D_00220A4C[];
extern s32 D_00220A50[];
extern s32 D_00220A54[];
extern f32 D_00223570;
extern f32 D_00223594;
extern f32 D_0022358C;
extern f32 D_00223598;
extern f32 D_0022359C;
extern f32 D_002235A0;
extern f32 D_002235A4;
extern s32 D_00222618;
extern u32 *D_00223210;
extern u8 *D_00223578;
extern s32 D_0022357C;
extern s32 D_00223580;
extern s32 D_00223584;
extern s32 D_00223588;
extern u16 D_00116200[];
extern u8 D_00116210[];
extern u8 D_00222590[8];
extern u8 D_0038CFB0[];

extern f32 func_004539F0(f32, f32);
extern void func_L02_003C6430(vu0_q *, vu0_q *, vu0_q *, f32);
extern void func_L02_003C63B8(vu0_q *, const vu0_q *, const vu0_q *, const vu0_q *, const vu0_q *);
extern void func_004E7878(s32, s32);
extern u64 func_00448F98(s32, s32);
extern void func_0044DE80(void *, s32, s64, s32);
extern void func_0044DF08(void *, s32, s64);
extern void func_L02_003C6110(void *, void *, void *, f32);
extern f32 func_L02_003C57C8(f32);
extern f32 func_L02_003C5878(f32);


static __inline__ vu0_q set_x(vu0_q v, vu0_q x) {
    __asm__("vaddx.x %0, $vf0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q set_y(vu0_q v, vu0_q y) {
    __asm__("vaddx.y %0, $vf0, %1x" : "+j"(v) : "j"(y));
    return v;
}

static __inline__ vu0_q set_xyz(vu0_q v, vu0_q other) {
    __asm__("vmove.xyz %0, %1" : "+j"(v) : "j"(other));
    return v;
}

static __inline__ vu0_q set_w1(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

static __inline__ vu0_q square_xyz(vu0_q v) {
    __asm__("vmul.xyz %0, %0, %0" : "+j"(v));
    return v;
}

static __inline__ vu0_q low_zero(vu0_q v) {
    vu0_q r;
    __asm__("pextlw %0, $0, %1" : "=r"(r) : "r"(v));
    return r;
}

static __inline__ vu0_q high_zero(vu0_q v) {
    vu0_q r;
    __asm__("pextuw %0, $0, %1" : "=r"(r) : "r"(v));
    return r;
}

/* Two quadwords with x and y of the first and the second. */
static __inline__ vu0_q join(u64 zw, vu0_q xy) {
    vu0_q v;
    __asm__("pcpyld %0, %1, %2" : "=r"(v) : "r"(zw), "r"(xy));
    return v;
}

static __inline__ void scale_by(vu0_q *v, vu0_q s) {
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(*v) : "j"(s));
}

static __inline__ void add_to_x(vu0_q *v, vu0_q x) {
    __asm__("vaddx.x %0, %0, %1x" : "+j"(*v) : "j"(x));
}

static __inline__ void add_to_y(vu0_q *v, vu0_q y) {
    __asm__("vaddx.y %0, %0, %1x" : "+j"(*v) : "j"(y));
}

static __inline__ void put_x(vu0_q *v, vu0_q x) {
    __asm__("vaddx.x %0, $vf0, %1x" : "+j"(*v) : "j"(x));
}

static __inline__ void put_w(vu0_q *v, vu0_q w) {
    __asm__("vmove.w %0, %1" : "+j"(*v) : "j"(w));
}

static __inline__ void take_from(vu0_q *v, vu0_q part) {
    __asm__("vsub.xyz %0, %0, %1" : "+j"(*v) : "j"(part));
}

static __inline__ void make_point(vu0_q *v) {
    __asm__("vmove.w %0, $vf0" : "+j"(*v));
}

static __inline__ void square(vu0_q *v) {
    __asm__("vmul.xyz %0, %0, %0" : "+j"(*v));
}

static __inline__ void flip(vu0_q *m) {
    m[1] = vu0_scale_xyz(m[1], vu0_const_x(0xBF800000));
}

static __inline__ u64 pair_lo(s32 lo, f32 hi) {
    u64 pair;
    s32 a;
    __asm__("pextlw %1, %2, %3" : "=r"(a), "=r"(pair) : "r"(hi), "r"(lo));
    return pair;
}

static __inline__ u64 pair_hi(f32 lo, s32 hi) {
    u64 pair;
    s32 a;
    __asm__("pextlw %1, %2, %3" : "=r"(a), "=r"(pair) : "r"(hi), "r"(lo));
    return pair;
}

static __inline__ void transpose(vu0_q *dst, const vu0_q *m) {
    vu0_q a = m[0], b = m[1], c = m[2];
    vu0_q hi = __builtin_pextuw(b, a);
    vu0_q lo2 = low_zero(c);
    vu0_q lo = __builtin_pextlw(b, a);
    vu0_q hi2 = high_zero(c);
    dst[0] = pcpyld_asm(lo2, lo);
    dst[1] = __builtin_pcpyud(lo, lo2);
    dst[2] = pcpyld_asm(hi2, hi);
}

static __inline__ f32 distance(vu0_q b, vu0_q a, vu0_q *saved) {
    vu0_q ones, product, sum;
    vu0_q d = vu0_sub_xyz(a, b);
    ones = vu0_ones();
    product = vu0_square(d);
    sum = vu0_sum_xyz(product, ones);
    sum = vu0_sqrt_slot_x(sum, &saved[0]);
    saved[1] = sum;
    return vu0_read_x(sum);
}

static __inline__ vu0_q project(vu0_q v, const vu0_q *m, vu0_q *slot) {
    vu0_q out;
    vu0_q r = vu0_turn4(v, m);
    slot[0] = r;
    __asm__("qmfc2 %0, %1" : "=r"(out) : "j"(r));
    return out;
}

static __inline__ vu0_q turn_over(vu0_q v, const vu0_q *m) {
    s32 acc;
    __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
    __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
    __asm__("vmaddw.xyzw %0, $vf0, %0w" : "+j"(v) : "l"(acc));
    return v;
}

/* Draws the visible stretch of a water surface: finds it from the camera, then queues its materials, waves and matrices. */
void func_L02_003C6480(u8 *moby) {
    vu0_q m[3];
    union { vu0_q q[2]; f32 f[2]; } saved;
    Vec v50, v30, v110, v60, v70, vD0, v90, vB0;
    vu0_q vE0;
    u64 a, b;
    WaterSurface *surface;
    f32 cur, time, ang, n0, n1, inv, d, ox, nx, q, u1, t, lim;
    f32 s0, c0;
    s32 vf15;
    s32 ok, i;
    u32 k;
    u8 *p;
    Camera *cam;
    Vec *rows;
    vu0_q *mtx;
    View *view, *late;
    vu0_q minus, v100, dir, up, side;

    surface = *(WaterSurface **)(moby + 0xAC);
    if (D_0021DE31) {
        flip(&D_0022CD40.m[0].q);
    }
    cur = surface->f4C;
    cam = &D_0022CD40;
    lim = cam->pos.f[2];
    time = (f32)D_0021DDB8 * 0.016666668f;
    ok = lim <= cur + 0.5f;
    if ((u8)ok) {
        cur = lim - 0.5f;
    }
    rows = cam->m;
    ang = func_004539F0(cam->m[2].f[2], cam->m[1].f[2]);
    n1 = cam->m[0].f[0];
    n0 = -cam->m[0].f[1];
    inv = 1.0f / sqrt_asm(n1 * n1 + n0 * n0);
    n1 = n1 * inv;
    n0 = n0 * inv;
    transpose(m, &rows->q);
    ang = ang * 1.2732395f;
    ang = ang + 8.0f;
    put_x(&dir, vu0_const_x(0x3F800000));
    k = (s32)ang & 7;
    put_w(&dir, vu0_w_bits(0));
    switch (k) {
    case 0:
    case 1:
        view = &D_0023C9C0;
        dir = set_y(dir, vu0_float_x(-view->fB0));
        dir = vu0_set_z(dir, vu0_float_x(-view->fB4));
        break;
    case 2:
    case 3:
        view = &D_0023C9C0;
        dir = set_y(dir, vu0_float_x(-view->fB0));
        dir = vu0_set_z(dir, vu0_load_x(view->fB4));
        break;
    case 4:
    case 5:
        view = &D_0023C9C0;
        dir = set_y(dir, vu0_load_x(view->fB0));
        dir = vu0_set_z(dir, vu0_load_x(view->fB4));
        break;
    case 6:
    case 7:
        view = &D_0023C9C0;
        dir = set_y(dir, vu0_load_x(view->fB0));
        dir = vu0_set_z(dir, vu0_float_x(-view->fB4));
        break;
    }
    v30.q = vu0_turn(dir, &D_0022CD40.m[0].q);
    if (0.0f <= vec_z(v30.q)) {
        return;
    }
    side = vu0_turn(vu0_set_z(v30.q, vu0_const_x(0)), m);
    if (vec_x(side) >= 0.0f) {
        cur += D_00223594;
    } else {
        cur -= D_00223594;
    }
    func_L02_003C6430(&v50.q, &D_0022CD40.pos.q, &v30.q, cur);
    put_w(&up, vu0_w_bits(0));
    switch (k) {
    case 0:
    case 3:
        up = set_xyz(up, join(vu0_pair_const(0, 0), vu0_load_pair(D_0023CA70, D_00220A4C)));
        break;
    case 1:
    case 6:
        up = set_xyz(up, join(vu0_pair_const(0xBF800000, 0), vu0_load_pair(D_0023CA74, D_00220A50)));
        break;
    case 2:
    case 5:
        up = set_xyz(up, join(vu0_pair_const(0x3F800000, 0), vu0_load_pair(D_0023CA74, D_00220A50)));
        break;
    case 4:
    case 7:
        up = set_xyz(up, join(vu0_pair_const(0, 0), vu0_load_pair(D_0023CA70, D_00220A54)));
        break;
    }
    v70.q = vu0_turn(up, &D_0022CD40.m[0].q);
    v110.q = vu0_pack(vu0_pair_floats(n0, n1), vu0_pair_const(0, 0));
    func_L02_003C63B8(&v60.q, &v50.q, &v110.q, &D_0022CD40.pos.q, &v70.q);
    d = distance(v60.q, v50.q, saved.q);
    vD0.q = vu0_add_xyz(v50.q, v60.q);
    vD0.q = vu0_scale_xyz(vD0.q, vu0_const_x(0x3F000000));
    {
        vu0_q rel = vu0_sub_xyz(vD0.q, D_0022CD40.pos.q);
        v100 = rel;
        v100 = turn_over(v100, m);
        ox = vu0_read_x(v100);
        v100 = rel;
        ADD_TO_X(v100, vu0_float_x(n1 * 650.0f));
        ADD_TO_Y(v100, vu0_float_x(-n0 * 650.0f));
        v100 = turn_over(v100, m);
        nx = vu0_read_x(v100);
    }
    q = d * nx / ox;
    if (d < 32.0f) {
        d = 32.0f;
    }
    D_00223570 = (q - d) * D_00220A48 / ((nx - ox) * d);
    if (vec_x(side) >= 0.0f) {
        vD0.q = vu0_sub_z(vD0.q, vu0_load_x(D_00223594));
    } else {
        vD0.q = vu0_add_z(vD0.q, vu0_load_x(D_00223594));
    }
    v90.q = vu0_scale_xyz(v110.q, vu0_float_x(d * 0.015625f));
    switch (k) {
    case 0:
    case 7:
        rows = D_0022CD40.m;
        vB0.q = vu0_pack(pair_lo(*(s32 *)&rows[1].f[1], -rows[1].f[0]), vu0_pair_const(0, 0));
        break;
    case 1:
    case 2:
        rows = D_0022CD40.m;
        vB0.q = vu0_pack(pair_hi(-rows[2].f[1], *(s32 *)&rows[2].f[0]), vu0_pair_const(0, 0));
        break;
    case 3:
    case 4:
        rows = D_0022CD40.m;
        vB0.q = vu0_pack(pair_hi(-rows[1].f[1], *(s32 *)&rows[1].f[0]), vu0_pair_const(0, 0));
        break;
    case 5:
    case 6:
        rows = D_0022CD40.m;
        vB0.q = vu0_pack(pair_lo(*(s32 *)&rows[2].f[1], -rows[2].f[0]), vu0_pair_const(0, 0));
        break;
    }
    {
        vu0_q sq = vB0.q;
        square(&sq);
        inv = 1.0f / sqrt_asm(vec_x(sq) + vec_y(sq));
    }
    vE0 = vD0.q;
    vE0 = vu0_sub_xyz(vE0, D_0022CD40.pos.q);
    vE0 = set_w1(vE0);
    {
        vu0_q s6, s4, s3;
        vu0_q unit = vu0_const_x(0x44800000);
        v100 = vE0;
        SCALE_BY(v100, unit);
        s6 = project(v100, (vu0_q *)&D_0022CD40 - 4, saved.q);
        vB0.q = vu0_scale_xyz(vB0.q, vu0_float_x(inv * D_00220A48));
        v100 = v90.q;
        SCALE_BY(v100, unit);
        s4 = project(v100, (vu0_q *)&D_0022CD40 - 4, saved.q);
        v100 = vB0.q;
        SCALE_BY(v100, unit);
        s3 = project(v100, (vu0_q *)&D_0022CD40 - 4, saved.q);

        if (D_00222618 != 10) {
            func_004E7878(D_00116200[0], (s32)D_00116210);
            D_00222618 = 10;
        }
        D_00223210[0] = D_0022357C | 0x30000000;
        a = 0;
        b = 0;
        D_00223210[1] = (u32)D_0038CFB0;
        D_00223210[2] = 0x13000000;
        D_00223210[3] = D_0022357C | 0x50000000;
        D_00223210 += 4;
        if (surface->w0 >= 0) {
            a = func_00448F98(surface->w0 + 0x62, 1);
            if (D_00223580 > 0) {
                u64 lo = D_00223584;
                u64 hi = D_00223588;
                lo |= func_00448F98(surface->c64[0] + 0x62, 1) & 0x3FFF;
                if (D_00223580 > 1) {
                    lo |= (func_00448F98(surface->c64[1] + 0x62, 1) & 0x3FFF) << 20;
                    if (D_00223580 > 2) {
                        lo |= (func_00448F98(surface->c64[2] + 0x62, 1) & 0x3FFF) << 40;
                        if (D_00223580 > 3) {
                            hi |= func_00448F98(surface->c64[3] + 0x62, 1) & 0x3FFF;
                            if (D_00223580 > 4) {
                                hi |= (func_00448F98(surface->c64[4] + 0x62, 1) & 0x3FFF) << 20;
                                if (D_00223580 > 5) {
                                    hi |= (func_00448F98(surface->c64[5] + 0x62, 1) & 0x3FFF) << 40;
                                }
                            }
                            func_0044DE80(D_00222590, 0x36, hi, 0);
                        }
                    }
                }
                func_0044DE80(D_00222590, 0x34, lo, 0);
            }
        }
        if (surface->w4 >= 0) {
            b = func_00448F98(surface->w4 + 0x62, 1);
        }
        D_00223210[0] = 0x1000002B;
        D_00223210[1] = 0;
        D_00223210[2] = 0x1000404;
        D_00223210[3] = 0x6C2B0000;
        {
            u32 *w = D_00223210;
            D_00223210 = w + 0xB0;
            D_00223578 = (u8 *)(w + 4);
            w[0xB0] = 0x10000000;
        }
        D_00223210[1] = 0;
        D_00223210[2] = 0x14000000;
        D_00223210[3] = 0x11000000;
        D_00223210 += 4;
        func_L02_003C6110(&vD0.q, &v90.q, &vB0.q, time);
        C0(f32, 0x160) = surface->b30;
        C0(f32, 0x164) = surface->b31;
        C0(f32, 0x168) = surface->b32;
        C0(f32, 0x16C) = 0.0f;
        C0(vu0_q, 0x100) = s6;
        C0(vu0_q, 0x110) = s4;
        C0(vu0_q, 0x120) = s3;
    }
    u1 = 1.0f / surface->f24;
    t = surface->f28 * 0.017453292f;
    vu0_sin_cos(func_L02_003C57C8(t), saved.f, vf15);
    s0 = surface->f2C * saved.f[0];
    c0 = surface->f2C * saved.f[1];
    C0(f32, 0x130) = func_L02_003C5878((-vD0.f[1] + time * s0) * u1);
    C0(f32, 0x134) = func_L02_003C5878((vD0.f[0] - time * c0) * u1);
    C0(f32, 0x138) = 1.0f;
    minus = vu0_const_x(0xBF800000);
    vE0 = vu0_scale_xyz(vE0, minus);
    C0(f32, 0x140) = -v90.f[1] * u1;
    C0(f32, 0x144) = v90.f[0] * u1;
    C0(f32, 0x150) = -vB0.f[1] * u1;
    C0(f32, 0x154) = vB0.f[0] * u1;
    C0(f32, 0x118) = D_00223570;
    C0(f32, 0x13C) = 0.0f;
    C0(f32, 0x15C) = 1.0f;
    mtx = (vu0_q *)&D_0022CD40 - 4;
    C0(vu0_q, 0x180) = vu0_scale(mtx[2], vu0_const_x(0x44800000));
    C0(vu0_q, 0x190) = D_0023C9C0.f190;
    late = &D_0023C9C0;
    C0(f32, 0x190) *= late->f1D0;
    C0(f32, 0x194) *= late->f1D4;
    C0(vu0_q, 0x1A0) = late->f1A0;
    C0(s32, 0x1B0) = 0x21;
    C0(s32, 0x1B4) = 0x32;
    C0(s32, 0x1B8) = 0x32;
    C0(s32, 0x1BC) = 5;
    C0(f32, 0x268) = D_00223598;
    C0(f32, 0x26C) = D_0022359C;
    C0(f32, 0x19C) = D_002235A0;
    C0(f32, 0x1AC) = D_002235A4;
    C0(s32, 0x1C0) = 0x8000;
    C0(s32, 0x1C4) = surface->w0 >= 0 ? 0x303E4000 : 0x30364000;
    C0(s32, 0x1C8) = 0x412;
    C0(s32, 0x1CC) = 0;
    C0(vu0_q, 0x210) = vE0;
    C0(vu0_q, 0x220) = vu0_scale_xyz(v90.q, minus);
    C0(vu0_q, 0x230) = vu0_scale_xyz(vB0.q, minus);
    C0(f32, 0x22C) = n1 * D_0022358C;
    C0(f32, 0x21C) = -n0 * D_0022358C;
    C0(f32, 0x228) = 1.0f;
    C0(s32, 0x240) = surface->b34;
    C0(s32, 0x244) = surface->b35;
    C0(s32, 0x248) = surface->b36;
    C0(s32, 0x250) = 0x8000;
    C0(s32, 0x254) = surface->w4 >= 0 ? 0x313E4000 : 0x31364000;
    C0(s32, 0x258) = 0x412;
    C0(s32, 0x25C) = 0;
    switch (k) {
    case 0:
    case 7:
        C0(s32, 0x270) = 0x32;
        C0(s32, 0x274) = 0x31;
        C0(s32, 0x278) = 8;
        break;
    case 1:
    case 2:
        C0(s32, 0x270) = 0x34;
        C0(s32, 0x274) = 0x38;
        C0(s32, 0x278) = 2;
        break;
    case 3:
    case 4:
        C0(s32, 0x270) = 0x31;
        C0(s32, 0x274) = 0x32;
        C0(s32, 0x278) = 4;
        break;
    case 5:
    case 6:
        C0(s32, 0x270) = 0x38;
        C0(s32, 0x274) = 0x34;
        C0(s32, 0x278) = 1;
        break;
    }
    if (D_0021DE31) {
        s32 x = C0(s32, 0x274);
        s32 y = C0(s32, 0x270);
        C0(s32, 0x270) = x;
        C0(s32, 0x274) = y;
    }
    C0(s32, 0x280) = 1;
    C0(s32, 0x284) = 0x10000000;
    C0(s32, 0x288) = 0xE;
    C0(s32, 0x28C) = 0;
    C0(u64, 0x290) = a;
    C0(s32, 0x298) = 6;
    C0(u64, 0x2A0) = b;
    C0(s32, 0x2A8) = 7;
    if (D_0021DE31) {
        flip(&D_0022CD40.m[0].q);
    }
    p = D_0038CFB0 + 0x10;
    for (i = 1; i < D_0022357C; i++) {
        func_0044DF08(D_00222590, *(s32 *)(p + 8), *(s64 *)p);
        p += 0x10;
    }
    func_0044DF08(D_00222590, 6, a);
}
