/* cflags: @divpad -mvu0-use-vf0-vf4 */
/* PAL near miss. BYTES 47/552 (14 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_00432AA8 nonmatching/pal/shared/func_L01_00432AA8.c --diff */
#include "common.h"
#include "vu0.h"

extern u8 *func_0046C1F0(s32, s32);
extern void func_00474368(u8 *, s32, s32);
extern void func_00477680__pal(vu0_q *, u8 *);

static inline vu0_q unit(vu0_q v)
{
    vu0_normalize(&v);
    return v;
}

static inline vu0_q cross(vu0_q a, vu0_q b)
{
    return vu0_cross_xyz(b, a, b);
}

static inline void cross_to(vu0_q *out, const vu0_q *a, vu0_q b)
{
    *out = vu0_cross_xyz(b, *a, b);
}

static inline void unit_to(vu0_q *out, vu0_q b)
{
    vu0_normalize(&b);
    *out = b;
}
static inline void unit_sum(vu0_q *out, vu0_q b)
{
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(b, b), vu0_ones(), acc);
    vu0_q v = b;
    vu0_normalize_sum(&v, sum);
    *out = v;
}

static inline void basis(vu0_q *m, vu0_q x, vu0_q up)
{
    m[0] = x;
    m[1] = cross(m[0], up);
    m[2] = cross(m[1], m[0]);
}

static inline void look(vu0_q *m, vu0_q x, vu0_q up)
{
    m[0] = unit(x);
    m[1] = cross(m[0], unit(up));
    m[2] = cross(m[1], m[0]);
}

static inline void unit_ref(vu0_q *out, const vu0_q *in)
{
    vu0_q v = *in;
    vu0_normalize(&v);
    *out = v;
}
static inline vu0_q unit_of(const vu0_q *in)
{
    vu0_q v = *in;
    vu0_normalize(&v);
    return v;
}
static inline void cross_ref(vu0_q *out, const vu0_q *a, vu0_q b) { *out = cross(*a, b); }
static inline void cross_pp(vu0_q *out, const vu0_q *a, const vu0_q *b) { *out = cross(*a, *b); }
static inline void set_q(vu0_q *out, vu0_q v) { *out = v; }

static inline void cross_to2(vu0_q *out, vu0_q a, vu0_q b) { *out = cross(a, b); }
static inline void cross_lazy(vu0_q *out, vu0_q a, const vu0_q *b)
{
    vu0_q v = *b;
    vu0_normalize(&v);
    *out = vu0_cross_xyz(v, a, v);
}
static inline void rows(vu0_q *m, const vu0_q *x, const vu0_q *up)
{
    unit_ref(&m[0], x);
    cross_to2(&m[1], m[0], unit_of(up));
    cross_to2(&m[2], m[1], m[0]);
}

static inline void cross_v(vu0_q *out, vu0_q a, vu0_q b)
{
    vu0_normalize(&b);
    *out = vu0_cross_xyz(b, a, b);
}
static inline void cross_v2(vu0_q *out, const vu0_q *a, vu0_q b)
{
    vu0_q x = *a;
    vu0_normalize(&b);
    *out = vu0_cross_xyz(b, x, b);
}
static inline void cross_v2x(vu0_q *out, const vu0_q *a, const vu0_q *b) { *out = cross(*a, *b); }

static inline void set_row(vu0_q *m, s32 i, vu0_q v) { m[i] = v; }
static inline void set_x(vu0_q *m, vu0_q v) { m[0] = v; }
static inline void set_y(vu0_q *m, vu0_q v) { m[1] = v; }
static inline void set_z(vu0_q *m, vu0_q v) { m[2] = v; }
static inline vu0_q cross_u(vu0_q a, vu0_q b)
{
    vu0_normalize(&b);
    return vu0_cross_xyz(b, a, b);
}
static inline vu0_q cross_u2(const vu0_q *p, vu0_q b)
{
    vu0_q a = *p;
    vu0_normalize(&b);
    return vu0_cross_xyz(b, a, b);
}

static inline void row_y(vu0_q *m, vu0_q a, vu0_q b)
{
    vu0_normalize(&b);
    m[1] = vu0_cross_xyz(b, a, b);
}
static inline void row_y2(vu0_q *m, vu0_q b)
{
    vu0_q a = m[0];
    vu0_normalize(&b);
    m[1] = vu0_cross_xyz(b, a, b);
}
static inline void row_y3(vu0_q *m, const vu0_q *p, vu0_q b)
{
    vu0_q a = *p;
    vu0_normalize(&b);
    m[1] = vu0_cross_xyz(b, a, b);
}
static inline void rows3(vu0_q *m, vu0_q a, vu0_q b)
{
    vu0_normalize(&a);
    m[0] = a;
    row_y(m, m[0], b);
    m[2] = cross(m[1], m[0]);
}

static inline void row_z1(vu0_q *m, vu0_q a, vu0_q b)
{
    vu0_q v = b;
    vu0_normalize(&v);
    m[1] = vu0_cross_xyz(v, a, v);
}
static inline void row_z2(vu0_q *m, vu0_q a, vu0_q b)
{
    vu0_q x = a, v = b;
    vu0_normalize(&v);
    m[1] = vu0_cross_xyz(v, x, v);
}

static inline void row_w1(vu0_q *m, vu0_q b)
{
    vu0_q side[1];
    vu0_q a = m[0];
    side[0] = b;
    vu0_normalize(side);
    m[1] = vu0_cross_xyz(side[0], a, side[0]);
}
static inline void row_w2(vu0_q *m, vu0_q b)
{
    vu0_q a = m[0], v;
    v = b;
    vu0_normalize(&v);
    m[1] = vu0_cross_xyz(v, a, v);
}
static inline void row_w3(vu0_q *m, vu0_q a, vu0_q b)
{
    vu0_normalize_sum(&b, vu0_sum_xyz(vu0_mul(b, b), vu0_ones()));
    m[1] = vu0_cross_xyz(b, a, b);
}

static inline u8 *attach(u8 *moby, u8 *owner, s32 joint, s32 flags, f32 scale)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *o;
    f32 f;

    *(u8 **)(moby + 0xB8) = owner;
    moby[0x30] = 0xFF;
    *(s16 *)(moby + 0x32) = 0xFF;
    vars[8] = joint;
    o = *(u8 **)(moby + 0xB8);
    if (o != NULL && o[0x20] != 0xFE && o[0x20] != 0xFD) {
        f = *(f32 *)(o + 0x70) / *(f32 *)(*(u8 **)(o + 0x24) + 0x24);
    } else {
        f = 1.0f;
    }
    *(f32 *)(moby + 0x70) = scale * f * 0.4f;
    *(s32 *)(vars + 0) = flags;
    return vars;
}

static inline void row_a(vu0_q *m, vu0_q a, vu0_q b)
{
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(b, b), vu0_ones(), acc);
    vu0_q v = b;
    vu0_normalize_sum(&v, sum);
    m[1] = vu0_cross_xyz(v, a, v);
}
static inline void row_b(vu0_q *m, vu0_q a, vu0_q b)
{
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(b, b), vu0_ones(), acc);
    vu0_normalize_sum(&b, sum);
    m[1] = vu0_cross_xyz(b, a, b);
}
static inline void row_c(vu0_q *m, vu0_q a, vu0_q b)
{
    vu0_q sum = vu0_sum_xyz(vu0_mul(b, b), vu0_ones());
    vu0_q v = b;
    vu0_normalize_sum(&v, sum);
    m[1] = vu0_cross_xyz(v, a, v);
}
static inline void row_d(vu0_q *m, vu0_q b)
{
    s32 acc;
    vu0_q a = m[0];
    vu0_q sum = vu0_sum_acc(vu0_mul(b, b), vu0_ones(), acc);
    vu0_q v = b;
    vu0_normalize_sum(&v, sum);
    m[1] = vu0_cross_xyz(v, a, v);
}

u8 *func_L01_00432AA8(u8 *owner, vu0_q direction, vu0_q up, s32 flags, f32 scale)
{
    vu0_q mtx[4];
    u8 *moby = func_0046C1F0(0x200F, 0x10);
    u8 *vars;
    u8 *o;
    f32 f;
    vu0_q *m;
    vu0_q side, front;

    if (moby == NULL || moby[0x20] == 0xFE || moby[0x20] == 0xFD) {
        return NULL;
    }
    vars = attach(moby, NULL, -1, flags, scale);
    func_00474368(moby, 0, -1);
    *(s16 *)(vars + 4) = 0x25;
    *(s8 *)(vars + 9) = -1;
    unit_to(&mtx[0], direction);
    row_a(mtx, mtx[0], up);
    mtx[2] = cross(mtx[1], mtx[0]);
    func_00477680__pal(mtx, moby + 0xF0);
    m = (vu0_q *)(moby + 0xC0);
    m[0] = mtx[0];
    m[1] = mtx[1];
    m[2] = mtx[2];
    return moby;
}
