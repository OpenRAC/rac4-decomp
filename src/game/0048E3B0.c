/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "vu0.h"

typedef struct {
    vu0_q f0, f10, f20;
    s32 f30;
    u8 pad34[8];
    u16 f3C, f3E;
    s16 f40;
    f32 f44;
} Query;

typedef struct {
    u16 f0, f2, f4, f6;
} Link;

typedef struct {
    s32 f0;
    u16 f4;
    s16 f6;
    u8 pad8[0x18];
} Region;

typedef struct {
    u8 pad0[0x3018];
    Region *f3018;
    s32 f301C;
    Link *f3020;
} Graph;

extern Graph *D_002214D8;
extern vu0_q *D_0026F640[];
extern f32 func_0048B470(vu0_q, vu0_q, s32, s32);
extern s32 func_0048EA40(s32);
extern void func_0048EA78(s32, vu0_q *);
extern s32 func_0048EAC0(s32);
extern s32 func_0048EB10(s32);
extern s32 func_0048EB48(s32);
extern u16 func_0048EC60(vu0_q *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;
    vu0_q *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Picks the next point on the way through the regions of the path graph; returns 0. */
s32 func_0048E3B0(Query *q) {
    u16 from, to;
    s32 i;
    Region *region;
    Link *link;

    if (D_002214D8 == NULL) {
        q->f0 = q->f20;
        return 0;
    }
    from = func_0048EC60(&q->f10);
    to = func_0048EC60(&q->f20);
    q->f30 = 0;
    if (func_0048EA40(from) & 1) {
        q->f30 = 2;
    }
    if (q->f40 != -1) {
        { vu0_q **table = D_0026F640; q->f0 = table[func_0048EAC0(from)][q->f40 + 1]; }
    } else if (from == to) {
        q->f0 = q->f20;
    } else if (q->f3E == to) {
        q->f0 = q->f20;
    } else {
        vu0_q point;

        func_0048EA78(q->f3E, &point);
        q->f0 = point;
    }
    if (func_0048EB10(q->f3C) == 0x100) {
    region = &D_002214D8->f3018[from];
    link = &D_002214D8->f3020[region->f4];
    for (i = 0; i < region->f6; i++, link++) {
        if (link->f0 == q->f3E && link->f2 == q->f3C) {
            if (link->f6 & 0x100) {
                q->f30 = 4;
            } else if (link->f6 & 0x200) {
                    f32 t = func_0048B470(q->f10, q->f0, func_0048EB48(q->f3C), 0);

                    if (0.0f <= t) {
                        vu0_q base = q->f10;
                        vu0_q step = vu0_sub_xyz(q->f0, base);

                        if (t * t * length2(step) < q->f44 * q->f44) {
                            q->f30 = 1;
                            step = vu0_scale_xyz(step, vu0_float_x(t));
                            q->f0 = vu0_add_xyz(step, q->f10);
                            step = unit_of(step);
                            step = vu0_add_xyz(step, q->f0);
                            q->f0 = step;
                        }
                    }
            }
            break;
        }
    }
    }
    return 0;
}
