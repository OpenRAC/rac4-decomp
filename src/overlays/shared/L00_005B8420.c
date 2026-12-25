/* cflags: -mvu0-use-vf0-vf7 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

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

s32 D_0021E510 = -1;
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

/* The dot product of a and b in x; saved keeps it. */
static __inline__ vu0_q dot_xyz(vu0_q a, vu0_q b, vu0_q *saved) {
    vu0_q product = vu0_mul(a, b);
    vu0_q sum = vu0_sum_lo_xyz(product, vu0_ones());
    saved[0] = sum;
    return sum;
}

/* v times scale. */
static __inline__ vu0_q scaled(vu0_q v, f32 scale) {
    return vu0_scale_xyz(v, vu0_float_x(scale));
}

/* The length of v; saved keeps its square and the length. */
static __inline__ f32 length_xyz(vu0_q v, vu0_q *saved) {
    vu0_q sum = vu0_sum_lo_xyz(vu0_square(v), vu0_ones());
    vu0_q root = vu0_sqrt_slot_x(sum, &saved[0]);
    saved[1] = root;
    return vu0_read_x(root);
}

/* v at length 1 to *dst. */
static __inline__ void unit_to(vu0_q *dst, vu0_q *saved, vu0_q v) {
    s32 acc;
    vu0_q *unit = dst;

    *dst = v;
    v = vu0_sum_acc(vu0_mul(*unit, *unit), vu0_ones(), acc);
    vu0_normalize_sum_in(unit, saved, v);
}

static __inline__ vu0_q quat_from(vu0_q axis, vu0_q sc, vu0_q zero) {
    return vu0_sub_y_w(vu0_scale_xyz(axis, sc), zero, sc);
}

/* Quaternion of a turn of 2 * half radians about a unit axis. */
#define axis_quat(axis, half, vf15) quat_from(axis, vu0_c60_apart(half, vf15), vu0_clear())

/* A quadword from its two halves. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/*
 * Draws a round shell about the matrix m as strips of quads, row by row from one pole to the other. Each vertex gets a
 * colour and a texture offset by the angle between its normal and the line of sight; the last p->f28 rows fade
 * towards a second pair of colours. t moves the texture noise.
 */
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
    f32 dist;
    f32 dot;
    f32 a;
    f32 done;
    f32 s;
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
    unit_to(&axis0, saved, m[2]);
    q = axis_quat(axis0, step * 0.5f, vf15);
    vu0_quat_rows_held(m0, q, acc);
    axis1 = m[1];
    vu0_normalize_sum_in(&axis1, saved, vu0_sum_acc(vu0_mul(axis1, axis1), vu0_ones(), acc));
    q = axis_quat(axis1, step * 0.5f, vf15);
    vu0_quat_rows_held(m1, q, acc);
    if (mode != 0) {
        d = vu0_sub_xyz(m[3], D_0022C9C0[0]);
    } else {
        d = vu0_sub_xyz(D_0022C9C0[0], m[3]);
    }
    axis2 = m[2];
    vu0_normalize_sum_in(&axis2, saved, vu0_sum_acc(vu0_mul(axis2, axis2), vu0_ones(), acc));
    v = dot_xyz(d, axis2, saved);
    perp = vu0_sub_xyz(d, vu0_scale_xyz(axis2, v));
    size = func_L00_00695E78(&D_00223120, m[0], perp, 0);
    v = dot_xyz(perp, m[1], saved);
    if (vu0_read_x(v) < 0.0f) {
        size = -size;
    }
    turn = (s32)(size / step);
    size = (f32)turn * step;
    unit_to(&axis3, saved, m[2]);
    dir = join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3F800000, 0));
    q = axis_quat(axis3, size * 0.5f, vf15);
    vu0_quat_rows_held(m2, q, acc);
    saved[0] = vu0_turn4_row(dir, m[0], m[1], m[2], m[3], acc);
    dir = saved[0];
    func_0044D2B8(&D_00222250, 2, 2, 1);
    pos = dir;
    func_0044D538(&D_00222250, D_0021E510);
    pos = vu0_add_xyz(pos, m[3]);
    func_00448EA8(pos, uv);
    unit_to(&axis4, saved, dir);
    d = vu0_sub_xyz(pos, D_0022C9C0[0]);
    v = axis4;
    dist = length_xyz(d, saved);
    d = scaled(d, 1.0f / dist);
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
        dir = vu0_turn4_row(dir, m1[0], m1[1], m1[2], vu0_unit_r(), acc);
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
        q = vu0_turn4_row(dir, m2[0], m2[1], m2[2], vu0_unit_r(), acc);
        for (k = side; k < count; k += 2) {
            vu0_q *normal = &buf[k];

            unit_to(&axis5, saved, q);
            *normal = axis5;
            D_00222250.f0[k] = vu0_add_xyz(q, m[3]);
            q = vu0_turn_self(q, m0);
        }
        func_004963C8(D_00222250.f0, uv, count);
        for (k = side; k < count - 2; k += 2) {
            d = vu0_sub_xyz(D_00222250.f0[k], D_0022C9C0[0]);
            dist = length_xyz(d, saved);
            nd = scaled(d, 1.0f / dist);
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
    dir = vu0_turn4_row(dir, m1[0], m1[1], m1[2], vu0_unit_r(), acc);
    {
    vu0_q pos2;
    pos2 = dir;
    pos2 = vu0_add_xyz(pos2, m[3]);
    func_00448EA8(pos2, uv);
    unit_to(&axis6, saved, dir);
    d = vu0_sub_xyz(pos2, D_0022C9C0[0]);
    v = axis6;
    dist = length_xyz(d, saved);
    d = scaled(d, 1.0f / dist);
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
