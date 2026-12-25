/* cflags: @divpad -G16 -fno-strict-aliasing -ffast-math -fno-rerun-loop-opt -mvu0-use-vf0-vf8 */
/* PAL near miss. MATCH, only with the code marked FAKEMATCH.
 * Check: python3 tools/check_func.py --version pal func_L01_00558158 nonmatching/pal/shared/func_L01_00558158.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    s32 color;
    f32 x, y, z;
    f32 u, v;
    f32 stepU, stepV;
    f32 glow;
    f32 start;
    f32 bend;
} Ring;

typedef struct {
    vu0_q *points;
    s32 *colors;
    TexCoord *coords;
    vu0_q *work;
} DrawContext;

extern DrawContext D_L00_00222350;
extern vu0_q D_L00_0022CAC0[4];

extern void func_0044D960(void *, s32, s32, s32);
extern void func_0044DBE0(void *, s32);
extern void func_0044DFE0(void *, s32, s32, s32);
extern s32 func_00454480(s32, s32, f32);
extern void func_004FF228(vu0_q *, f32);

/* A point turned and moved by a matrix. */
static __inline__ vu0_q placed(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* Stores a ring's corner, turned and moved by a matrix. */
static __inline__ void put_corner(vu0_q *out, const vu0_q *corner, const vu0_q *m) {
    *out = placed(*corner, m);
}

/* A vector scaled to length 1. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* Turns a vector by a matrix in place. */
static __inline__ void spin(vu0_q *v, const vu0_q *m) {
    *v = vu0_turn_self(*v, m);
}

/* The scalar product of two vectors. */
static __inline__ f32 dot(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[1], sum;
    s32 acc;

    sum = vu0_sum_acc(vu0_mul(*a, *b), vu0_ones(), acc);
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* A vector scaled to length 1, as an expression: the place it is stored to is worked out first. */
#define UNIT(value) __extension__({ vu0_q v_ = (value); vu0_normalize(&v_); v_; })

/* The bits of a ring's colour that its far side keeps. */
static __inline__ s32 faint(const Ring *ring, s32 kind) {
    switch (kind) {
    case 0:
    case 1:
    case 5:
    case 9:
        return ring->color & ~0xFFFFFF;
    default:
        return ring->color & 0xFFFFFF;
    }
}

/* Two pairs of floats as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* The scalar product of two vectors, as an output. */
static __inline__ void dot_to(f32 *out, const vu0_q *a, const vu0_q *b) {
    *out = dot(a, b);
}

/* Where a ring's glow starts and how fast it grows. */
static __inline__ void glow_of(f32 *start, f32 *rate, const Ring *ring) {
    *start = ring->start;
    *rate = ring->glow;
}

/* A vector times a number. */
static __inline__ void scale_to(vu0_q *out, const vu0_q *v, const f32 *scale) {
    *out = vu0_scale_xyz(*v, vu0_float_x(*scale));
}

/* Copies a vector. */
static __inline__ void copy_place(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Two vectors multiplied, all four lanes. */
static __inline__ void multiply(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_mul(*a, *b);
}

/* How much two unit vectors point the same way, whatever the sign. */
static __inline__ void facing(f32 *much, const vu0_q *a, const vu0_q *b) {
    f32 product;

    dot_to(&product, a, b);
    *much = fabs_asm(product);
}

/* The strength of a ring's glow where its surface faces the camera by much. */
static __inline__ void glow_at(f32 *glow, const Ring *ring, const f32 *much) {
    f32 start, rate;

    glow_of(&start, &rate, ring);
    *glow = (*much - start) * rate;
}

/* The way from the camera to a place. */
static __inline__ void sight_to(vu0_q *sight, const vu0_q *at, const vu0_q *eye) {
    *sight = vu0_sub_xyz(*at, *eye);
}

/* The length of some steps. */
static __inline__ void way_of(f32 *way, const f32 *step, f32 count) {
    *way = *step * count;
}

/* A texture coordinate some steps on. */
static __inline__ void coord_at(f32 *out, const f32 *place, const f32 *step, f32 t) {
    f32 way;

    way_of(&way, step, t);
    *out = *place + way;
}

/* A counter as a float. */
static __inline__ void float_of(f32 *out, s32 value) {
    *out = value;
}

/* The factor of a ring's bend. */
static __inline__ void bend_of(f32 *bend, const Ring *ring) {
    *bend = ring->bend - 1.0f;
}

/* Draws a tube: rings of points round the first axis of a matrix, joined two by two into strips. Where a ring glows, a
 * corner's colour depends on how far the surface there turns away from the camera. */
void func_L01_00558158(void *unused, const vu0_q *m, Ring *rings, s32 count, s32 texture, f32 u, f32 v, s32 kind,
                       s32 sides, s32 last) {
    TexCoord place, step;
    vu0_q turn[3];
    s32 most;
    s32 total;
    vu0_q size;
    vu0_q *points, *ways;
    vu0_q across, rim, sight, corner;
    f32 part, much, glow;
    Ring *next;
    vu0_q *far;
    s32 i, j, k, dim;

    if (count < 2) {
        return;
    }
    most = 64;
    sides = most < sides ? most : sides;
    if (sides < 3) {
        return;
    }
    part = 1.0f / sides;
    total = (sides + 1) * 2;
    points = D_L00_00222350.work;
    ways = points + 128;
    func_004FF228(turn, part * -6.2831855f);
    across = join(vu0_pair_const_q(0, 0x3F800000), vu0_pair_const_q(0x3F800000, 0));
    func_0044DBE0(&D_L00_00222350, texture);
    func_0044D960(&D_L00_00222350, kind, 1, 1);
    {
        vu0_q *near;
        vu0_q first, second;

        next = &rings[1];
        near = points;
        far = points + 64;

        dim = faint(rings, kind);
        second = join(vu0_load_pair(next->x, next->y), vu0_load_pair(next->z, 1.0f));
        size = second;
        rim = join(vu0_pair_const_q(0x3F800000, 0), vu0_pair_const_q(0x3F800000, 0x3F800000));
        first = join(vu0_load_pair(rings->x, rings->y), vu0_load_pair(rings->z, 1.0f));
        place.u = rings->u + u;
        place.v = rings->v + v;
        step.u = rings->stepU * part;
        step.v = rings->stepV * part;
        for (i = 0, j = 0; j < total; j += 2, i++) {
            f32 t = i;

            D_L00_00222350.coords[j].u = place.u + step.u * t;
            D_L00_00222350.coords[j].v = place.v + step.v * t;
            corner = vu0_mul_xyz(rim, first);
            put_corner(&near[i], &corner, m);
            D_L00_00222350.points[j] = near[i];
            corner = vu0_mul_xyz(rim, second);
            put_corner(&far[i], &corner, m);
            if (rings->glow != 0.0f || next->glow != 0.0f) {
                ways[i] = UNIT(vu0_sub_xyz(near[i], far[i]));
            }
            if (rings->glow != 0.0f) {
                vu0_q normal, side;
                s32 acc;

                corner = vu0_mul(rim, across);
                corner = placed(corner, m);
                side = vu0_cross_acc(m[0], corner, m[0], acc);
                normal = unit(vu0_cross_acc(ways[i], side, ways[i], acc));
                {
                    vu0_q at = near[i], eye = D_L00_0022CAC0[0];

                    sight = vu0_sub_xyz(at, eye);
                }
                if (rings->bend != 0.0f) {
                    much = dot(&sight, &ways[i]);
                    much *= rings->bend - 1.0f;
                    sight = vu0_add_xyz(sight, vu0_scale_xyz(ways[i], vu0_float_x(much)));
                }
                vu0_normalize(&sight);
                much = fabs_asm(dot(&normal, &sight));
                glow = (much - rings->start) * rings->glow;
                glow = glow > 1.0f ? 1.0f : glow;
                glow = glow < 0.0f ? 0.0f : glow;
                D_L00_00222350.colors[j] = func_00454480(dim, rings->color, glow);
            } else {
                D_L00_00222350.colors[j] = rings->color;
            }
            spin(&rim, turn);
        }
    }
    /* FAKEMATCH: the helpers below that write through a pointer, and the locals they write to (su, sv, spot, gap, same, outward,
     * turned, bend, shift, faced, strength), are here for their number. The loop pass moves a constant out of the inner loop
     * only if the loop is short enough: it must count 297 instructions or more, as here, and the plain wording of the first
     * loop gives 252. The original has more copies there; which ones is not known. */
    for (k = 1; k < count; k++) {
        Ring *ring;
        vu0_q *near;
        vu0_q *edges;
        vu0_q *before;

        ring = &rings[k];
        near = points + (k & 1) * 64;
        edges = ways + (k & 1) * 64;
        next = k < count - 1 ? ring + 1 : NULL;
        far = points + ((k & 1) ^ 1) * 64;
        before = ways + ((k & 1) ^ 1) * 64;

        dim = faint(ring, kind);
        rim = join(vu0_pair_const_q(0x3F800000, 0), vu0_pair_const_q(0x3F800000, 0x3F800000));
        if (next != NULL) {
            size = join(vu0_load_pair(next->x, next->y), vu0_load_pair(next->z, 1.0f));
        }
        place.u = ring->u + u;
        place.v = ring->v + v;
        step.u = ring->stepU * part;
        step.v = ring->stepV * part;
        for (i = 0, j = k & 1; j < total; j += 2, i++) {
            f32 t;

            float_of(&t, i);
            {
                f32 su, sv;

                coord_at(&su, &place.u, &step.u, t);
                D_L00_00222350.coords[j].u = su;
                coord_at(&sv, &place.v, &step.v, t);
                D_L00_00222350.coords[j].v = sv;
            }
            {
                vu0_q spot;

                copy_place(&spot, &near[i]);
                D_L00_00222350.points[j] = spot;
            }
            if (next != NULL) {
                corner = vu0_mul_xyz(rim, size);
                put_corner(&far[i], &corner, m);
                if (ring->glow != 0.0f || next->glow != 0.0f) {
                    vu0_q gap;

                    sight_to(&gap, &near[i], &far[i]);
                    edges[i] = UNIT(gap);
                }
            }
            if (ring->glow != 0.0f) {
                vu0_q normal, side, edge;
                s32 acc;

                if (next != NULL) {
                    edge = vu0_lerp_acc(before[i], edges[i], vu0_const_x(0x3F000000), acc);
                } else {
                    vu0_q same;

                    copy_place(&same, &before[i]);
                    edge = same;
                }
                {
                    vu0_q outward, turned;

                    multiply(&outward, &rim, &across);
                    corner = outward;
                    put_corner(&turned, &corner, m);
                    corner = turned;
                }
                side = vu0_cross_acc(m[0], corner, m[0], acc);
                normal = unit(vu0_cross_acc(edge, side, edge, acc));
                {
                    vu0_q at = near[i], eye = D_L00_0022CAC0[0];

                    sight_to(&sight, &at, &eye);
                }
                if (ring->bend != 0.0f) {
                    vu0_normalize(&edge);
                    much = dot(&sight, &edge);
                    {
                        f32 bend;

                        bend_of(&bend, ring);
                        much *= bend;
                    }
                    {
                        vu0_q shift;

                        scale_to(&shift, &edge, &much);
                        sight = vu0_add_xyz(sight, shift);
                    }
                }
                vu0_normalize(&sight);
                {
                    f32 faced;

                    facing(&faced, &normal, &sight);
                    much = faced;
                }
                {
                    f32 strength;

                    glow_at(&strength, ring, &much);
                    glow = strength;
                }
                glow = glow > 1.0f ? 1.0f : glow;
                glow = glow < 0.0f ? 0.0f : glow;
                D_L00_00222350.colors[j] = func_00454480(dim, ring->color, glow);
            } else {
                D_L00_00222350.colors[j] = ring->color;
            }
            spin(&rim, turn);
        }
        func_0044DFE0(&D_L00_00222350, total, 1, last);
    }
}
