/* Not matching yet: BYTES 278/4768 (tools/try_func.py func_L00_005B8420 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf7 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"

/* A vector copied as a whole. */
typedef struct {
    vu0_q q;
} Quad;

typedef struct {
    f32 x, y;
} Vec2;

typedef struct {
    s32 flags;
    s32 f4;
    s32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    s32 f1C;
    f32 f20;
    u8 f24;
    u8 pad25[3];
    s32 f28;
    f32 f2C;
    f32 f30;
    s32 f34;
    s32 f38;
} Params;

/* Pointers to the vertex arrays. */
typedef struct {
    vu0_q *f0;
    u32 *f4;
} Quads;

typedef struct {
    Vec2 *f0;
    void *f4;
} Coords;

s32 D_0021E510 = 0;
extern Quads D_00222250;
extern Coords D_00222258;
extern vu0_q D_0022C9C0[];
extern s32 D_00223120;

extern s32 func_00453C68(s32, s32, f32);
extern f32 func_004756D0(f32, f32, f32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044D9E8(void *, s32, const void *, const void *, const void *, s32, s32);
extern void func_00448EA8(vu0_q, Vec2 *);
extern void func_004963C8(void *, void *, s32);
extern f32 func_L00_00695E78(s32 *, vu0_q, vu0_q, s32);
extern f32 func_L00_00695FD8(s32 *, s32, f32);

/* Rotation matrix rows from a quaternion, by the VU0 program at 0xD28, which uses ACC. */
static __inline__ s32 quat_matrix(vu0_q *m, vu0_q q, vu0_q *slot) {
    s32 out, acc;
    s32 in;
    __asm__("vmove.xyzw $vf15, %1" : "=h"(in) : "j"(q) : "vf15");
    __asm__("vcallms 0xD28\n\tvnop" : "=h"(out), "=l"(acc) : "h"(in) : "vf27", "vf28", "vf29");
    __asm__("sqc2 $vf27, %0" : "=m"(m[0]) : "h"(out));
    __asm__("sqc2 $vf28, %0" : "=m"(m[1]) : "m"(m[0]));
    __asm__("sqc2 $vf29, %0" : "=m"(m[2]) : "m"(m[1]));
    return acc;
}

static __inline__ vu0_q dot_xyz(vu0_q a, vu0_q b, vu0_q *saved) {
    vu0_q product = vu0_mul(a, b);
    vu0_q sum = vu0_sum_slot_xyz(product, vu0_ones(), &saved[0]);
    saved[0] = sum;
    return sum;
}

static __inline__ f32 length_xyz(vu0_q v, vu0_q *saved) {
    vu0_q sum = vu0_sum_slot_xyz(vu0_square(v), vu0_ones(), &saved[0]);
    vu0_q root = vu0_sqrt_slot_x(sum, &saved[0]);
    saved[1] = root;
    return vu0_read_x(root);
}

/* A vector by three rows and its own w: vu0_turn, the result may take v's register. */
static __inline__ vu0_q turn_rows(vu0_q v, const vu0_q *m) {
    vu0_q r;
    s32 acc;
    __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
    __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
    __asm__("vmaddw.xyzw %0, $vf0, %2w" : "=j"(r) : "l"(acc), "j"(v));
    return r;
}

/* vu0_turn4 behind another user of ACC, whose acc it takes. */
static __inline__ vu0_q turn4_after(vu0_q v, const vu0_q *m, s32 acc) {
    vu0_q r;
    __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v), "0"(acc));
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
    __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
    __asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r) : "l"(acc), "j"(m[3]), "j"(v));
    return r;
}

static __inline__ void normalize(vu0_q *dst, vu0_q *saved, vu0_q v) {
    vu0_q *unit = dst;
    vu0_q sum, r;
    s32 bits;
    s32 acc;
    *dst = v;
    sum = vu0_mul(v, v);
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(sum));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(vu0_ones()), "j"(sum), "l"(acc));
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=m"(saved[1]) : "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(*unit), "m"(saved[1]));
        *unit = r;
    } else {
        vu0_q zero;
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        saved[1] = zero;
        *dst = zero;
    }
}

static __inline__ void normalize_after(vu0_q *dst, vu0_q *saved, vu0_q v, s32 acc) {
    vu0_q *unit = dst;
    vu0_q sum, r;
    s32 bits;
    *dst = v;
    sum = vu0_mul(v, v);
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(sum), "0"(acc));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(vu0_ones()), "j"(sum), "l"(acc));
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=m"(saved[1]) : "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(*unit), "m"(saved[1]));
        *unit = r;
    } else {
        vu0_q zero;
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        saved[1] = zero;
        *dst = zero;
    }
}

/* Quaternion for a turn of 2 * half radians about the unit axis. */
#define axis_quat(axis, half, zero, vf15) quat_from(axis, vu0_from_quad(vu0_call_c60(half, vf15)), zero)
static __inline__ vu0_q quat_from(vu0_q axis, vu0_q sc, vu0_q zero) {
    return vu0_sub_y_w(vu0_scale_xyz(axis, sc), zero, sc);
}

/* Draws a ribbon around the matrix axis as strips of quads. */
void func_L00_005B8420(void *unused, vu0_q *m, Params *p, s32 n, f32 t) {
    s32 lo[2] __attribute__((aligned(16)));
    s32 hi[2] __attribute__((aligned(16)));
    vu0_q m0[3];
    vu0_q m1[3];
    vu0_q m2[3];
    vu0_q saved[2];
    vu0_q axis0;
    vu0_q axis1;
    vu0_q axis2;
    vu0_q axis3;
    vu0_q axis4;
    vu0_q axis5;
    vu0_q axis6;
    s32 mode;
    s32 count;
    s32 half;
    s32 start;
    s32 tex;
    s32 c1;
    s32 c2;
    s32 cm;
    s32 turn;
    vu0_q dir;
    Vec2 *uv;
    vu0_q *buf;
    vu0_q pos;
    s32 vf15;
    s32 acc;
    vu0_q q;
    vu0_q perp;
    vu0_q v;
    vu0_q d;
    vu0_q nd;
    s32 fade;
    s32 side;
    s32 color;
    s32 i;
    s32 k;
    s32 first;
    s32 last;
    f32 alpha0;
    f32 alpha1;
    f32 phase;
    f32 step;
    f32 spin;
    f32 bias;
    f32 gain;
    f32 rate;
    f32 inv;
    f32 dist;
    f32 dot;
    f32 a;
    f32 done;
    f32 s;
    f32 angle;
    f32 size;

    if (p->flags & 1) {
        return;
    }
    if (p->flags / 2 + 1 < n) {
        start = n - p->f28;
        fade = p->f28;
        n = p->flags / 2 + 1;
    } else if (n == 0) {
        n = p->flags / 2 + 1;
        start = n - p->f28;
        fade = p->f28;
    } else {
        start = n - p->f28;
        fade = p->f28;
    }
    mode = p->f24;
    half = p->flags / 2;
    count = (p->flags + 1) * 2;
    if (!(count < 0x97)) {
        return;
    }
    buf = (vu0_q *)D_00222258.f4;
    c1 = p->f8;
    c2 = p->f4;
    uv = (Vec2 *)((u8 *)buf + ((p->flags + 1) << 5));
    cm = c1 & 0xFFFFFF;
    alpha0 = p->f10;
    alpha1 = p->fC;
    if (fade != 0) {
        rate = 1.0f / (f32)fade;
        if (start <= 0) {
            done = (f32)(-start + 1) * rate;

            c1 = func_00453C68(c1, p->f38, done);
            cm = c1 & 0xFFFFFF;
            c2 = func_00453C68(p->f4, p->f34, done);
            alpha0 = func_004756D0(p->f10, p->f2C, done);
            alpha1 = func_004756D0(p->fC, p->f30, done);
        }
    } else {
        rate = 0.0f;
    }
    step = 6.2831853f / (f32)p->flags;
    phase = t - (f32)(s32)t;
    t = phase;
    bias = p->f14;
    gain = p->f18;
    tex = p->f1C;
    spin = p->f20;
    normalize(&axis0, saved, m[2]);
    acc = quat_matrix(m0, axis_quat(axis0, step * 0.5f, vu0_clear(), vf15), saved);
    normalize_after(&axis1, saved, m[1], acc);
    acc = quat_matrix(m1, axis_quat(axis1, step * 0.5f, vu0_clear(), vf15), saved);
    if (mode != 0) {
        d = vu0_sub_xyz(m[3], D_0022C9C0[0]);
    } else {
        d = vu0_sub_xyz(D_0022C9C0[0], m[3]);
    }
    normalize_after(&axis2, saved, m[2], acc);
    v = dot_xyz(d, axis2, saved);
    perp = vu0_sub_xyz(d, vu0_scale_xyz(axis2, v));
    size = func_L00_00695E78(&D_00223120, m[0], perp, 0);
    v = dot_xyz(perp, m[1], saved);
    if (vu0_read_x(v) < 0.0f) {
        size = -size;
    }
    turn = (s32)(size / step);
    angle = (f32)turn * step;
    normalize(&axis3, saved, m[2]);
    dir = vu0_pack(vu0_xy_zero(), vu0_pair_const(0x3F800000, 0));
    acc = quat_matrix(m2, axis_quat(axis3, angle * 0.5f, vu0_clear(), vf15), saved);
    saved[0] = turn4_after(dir, m, acc);
    dir = saved[0];
    func_0044D2B8(&D_00222250, 2, 2, 1);
    pos = dir;
    func_0044D538(&D_00222250, D_0021E510);
    pos = vu0_add_xyz(pos, m[3]);
    func_00448EA8(pos, uv);
    normalize(&axis4, saved, dir);
    d = vu0_sub_xyz(pos, D_0022C9C0[0]);
    v = axis4;
    dist = length_xyz(d, saved);
    d = vu0_scale_xyz(d, vu0_float_x(1.0f / dist));
    v = dot_xyz(v, d, saved);
    dot = vu0_read_x(v);
    if (dot > 0.0f ? (mode ^ 1) != 0 : mode != 0) {
        dot = fabs_asm(dot);
    a = (dot - bias) * gain;
        a = a < 1.0f ? a : 1.0f;
        a = a > 0.0f ? a : 0.0f;
        color = func_00453C68(c1, c2, a);
        s = func_004756D0(alpha0, alpha1, a);
        s *= 1.0f / (dist + 1.0f);
        uv->x += s * func_L00_00695FD8(&D_00223120, tex, phase);
        uv->y += s * func_L00_00695FD8(&D_00223120, tex, -phase);
        lo[0] = 0;
        hi[0] = count;
    } else {
        hi[0] = -1;
        lo[0] = count;
        color = cm;
    }
    for (k = 0; k < count; k += 2) {
        ((Quad *)D_00222250.f0)[k] = *(Quad *)&pos;
        D_00222250.f4[k] = color;
        D_00222258.f0[k] = *uv;
    }

    for (i = 0, side = 0; i < n; i++) {
        s32 wrap;

        side ^= 1;
        dir = turn_rows(dir, m1);
        lo[side] = count;
        hi[side] = -1;
        phase = t + (f32)(p->flags * i + i + turn) * spin;
        if (!(i < start)) {
            done = (f32)(i - start + 1) * rate;

            c1 = func_00453C68(p->f8, p->f38, done);
            c2 = func_00453C68(p->f4, p->f34, done);
            cm = c1 & 0xFFFFFF;
            alpha0 = func_004756D0(p->f10, p->f2C, done);
            alpha1 = func_004756D0(p->fC, p->f30, done);
        }
        if (i == half) {
            break;
        }
        q = turn_rows(dir, m2);
        for (k = side; k < count; k += 2) {
            vu0_q *normal = &buf[k];

            normalize(&axis5, saved, q);
            *normal = axis5;
            D_00222250.f0[k] = vu0_add_xyz(q, m[3]);
            q = turn_rows(q, m0);
        }
        func_004963C8(D_00222250.f0, uv, count);
        for (k = side; k < count - 2; k += 2) {
            d = vu0_sub_xyz(D_00222250.f0[k], D_0022C9C0[0]);
            dist = length_xyz(d, saved);
            nd = vu0_scale_xyz(d, vu0_float_x(1.0f / dist));
            v = dot_xyz(buf[k], nd, saved);
            dot = vu0_read_x(v);
            if (dot > 0.0f ? (mode ^ 1) != 0 : mode != 0) {
                dot = fabs_asm(dot);
    a = (dot - bias) * gain;
                a = a < 1.0f ? a : 1.0f;
                a = a > 0.0f ? a : 0.0f;
                D_00222250.f4[k] = func_00453C68(c1, c2, a);
                s = func_004756D0(alpha0, alpha1, a);
                s *= 1.0f / (dist + 1.0f);
                D_00222258.f0[k].x = uv[k].x + s * func_L00_00695FD8(&D_00223120, tex, phase);
                D_00222258.f0[k].y = uv[k].y + s * func_L00_00695FD8(&D_00223120, tex, -phase);
                lo[side] = k < lo[side] ? k : lo[side];
                hi[side] = hi[side] < k ? k : hi[side];
            } else {
                D_00222250.f4[k] = cm;
                D_00222258.f0[k] = uv[k];
            }
            phase += spin;
        }
        wrap = lo[side];
        if (wrap == side) {
            D_00222250.f0[k] = D_00222250.f0[side];
            D_00222250.f4[k] = D_00222250.f4[side];
            D_00222258.f0[k] = D_00222258.f0[side];
            hi[side] = hi[side] < k ? k : hi[side];
        }
        first = lo[1] < lo[0] ? lo[1] : lo[0];
        last = hi[0] < hi[1] ? hi[1] : hi[0];
        if (!(last < first)) {
            s32 end = last + 2;

            first -= 2;
            first = -1 < first ? first : 0;
            if (!(end < count - 1)) end = count - 1;
            func_0044D9E8(&D_00222250, end - first + 1, &D_00222250.f0[first], &D_00222250.f4[first], &D_00222258.f0[first], 1, 1);
        }
    }
    if (i != half) {
        return;
    }
    if (!(i < n)) {
        return;
    }
    side ^= 1;
    phase = t + (f32)(p->flags * i + i) * spin;
    if (!(i < start)) {
        done = (f32)(i - start + 1) * rate;

        c1 = func_00453C68(p->f8, p->f38, done);
        c2 = func_00453C68(p->f4, p->f34, done);
        cm = c1 & 0xFFFFFF;
        alpha0 = func_004756D0(p->f10, p->f2C, done);
        alpha1 = func_004756D0(p->fC, p->f30, done);
    }
    dir = turn_rows(dir, m1);
    {
    vu0_q pos2;
    pos2 = dir;
    pos2 = vu0_add_xyz(pos2, m[3]);
    func_00448EA8(pos2, uv);
    normalize(&axis6, saved, dir);
    d = vu0_sub_xyz(pos2, D_0022C9C0[0]);
    v = axis6;
    dist = length_xyz(d, saved);
    d = vu0_scale_xyz(d, vu0_float_x(1.0f / dist));
    v = dot_xyz(v, d, saved);
    dot = vu0_read_x(v);
    if (dot > 0.0f ? (mode ^ 1) != 0 : mode != 0) {
        dot = fabs_asm(dot);
    a = (dot - bias) * gain;
        a = a < 1.0f ? a : 1.0f;
        a = a > 0.0f ? a : 0.0f;
        color = func_00453C68(c1, c2, a);
        s = func_004756D0(alpha0, alpha1, a);
        s *= 1.0f / (dist + 1.0f);
        uv->x += s * func_L00_00695FD8(&D_00223120, tex, phase);
        uv->y += s * func_L00_00695FD8(&D_00223120, tex, -phase);
        lo[side] = side;
        hi[side] = ~side & count;
    } else {
        hi[0] = -1;
        lo[0] = count;
        color = cm;
    }
    for (k = side; k < count; k += 2) {
        ((Quad *)D_00222250.f0)[k] = *(Quad *)&pos2;
        D_00222250.f4[k] = color;
        D_00222258.f0[k] = *uv;
    }
    }
    first = lo[1] < lo[0] ? lo[1] : lo[0];
    last = hi[0] < hi[1] ? hi[1] : hi[0];
    if (!(last < first)) {
        s32 end = last + 2;

        first -= 2;
        first = -1 < first ? first : 0;
        if (!(end < count - 1)) end = count - 1;
        func_0044D9E8(&D_00222250, end - first + 1, &D_00222250.f0[first], &D_00222250.f4[first], &D_00222258.f0[first], 1, 1);
    }
}
