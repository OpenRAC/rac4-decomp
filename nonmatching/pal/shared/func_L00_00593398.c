/* cflags: @divpad -mvu0-use-vf0-vf6 -ffast-math -fno-rerun-loop-opt */
/* PAL near miss. SIZE ours 1200 / disc 1208.
 * Check: python3 tools/check_func.py --version pal func_L00_00593398 nonmatching/pal/shared/func_L00_00593398.c --diff */
#include "common.h"
#include "vu0.h"

extern vu0_q D_L00_004AB7B0[];
extern s32 D_L00_004C2610[][6];
extern s32 D_L00_004C26A0[][6];
extern s32 D_L00_004C2730[][2];
extern vu0_q D_L00_003E4D90[];

vu0_q *D_L00_00222100 = D_L00_004AB7B0;
s32 D_L00_00223480 = 0;

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1], product, sum;
    s32 acc;

    product = vu0_mul(a, b);
    __asm__("vadday.x ACC, %1, %1y" : "=h"(acc) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(vu0_ones()), "j"(product), "h"(acc));
    saved[0] = sum;
    return vu0_read_x(saved[0]);
}

/* Whether two faces are next to each other in the list. */
static __inline__ s32 adjacent(s32 i, s32 j) {
    return abs(i - j) == 1;
}

/* The unit vector in a direction. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_normalize_slot(&v);
    return v;
}

/* How far two directions are apart, from 0 to 2. */
static __inline__ f32 apart(vu0_q a, vu0_q b) {
    return 1.0f - dot(unit(a), unit(b));
}

/* A corner of the cube. */
static __inline__ vu0_q corner_at(s32 x, s32 y, s32 z) {
    return pcpyld_asm(vu0_z_const(z), vu0_xy_const(x, y));
}

/* How far apart two points on the faces of a cube are, over the edges. */
f32 func_L00_00593398(vu0_q *a, vu0_q *b, vu0_q *c, s32 i, s32 j) {
    f32 result = 0.0f;
    s32 corner;

    if (!D_L00_00223480) {
        vu0_q *corner = D_L00_003E4D90;

        *corner++ = corner_at(0x3F800000, 0x3F800000, 0x3F800000);
        *corner++ = corner_at(0xBF800000, 0x3F800000, 0x3F800000);
        *corner++ = corner_at(0x3F800000, 0xBF800000, 0x3F800000);
        *corner++ = corner_at(0xBF800000, 0xBF800000, 0x3F800000);
        *corner++ = corner_at(0x3F800000, 0x3F800000, 0xBF800000);
        *corner++ = corner_at(0xBF800000, 0x3F800000, 0xBF800000);
        *corner++ = corner_at(0x3F800000, 0xBF800000, 0xBF800000);
        *corner++ = corner_at(0xBF800000, 0xBF800000, 0xBF800000);
        D_L00_00223480 = 1;
    }
    if (adjacent(i, j)) {
        vu0_q *faces = D_L00_00222100;
        f32 dist[2];
        s32 k;

        for (k = 0; k < 2; k++) {
            Vec v;
            vu0_q dir;
            s32 n = D_L00_004C2730[i][k];
            s32 axis;
            s32 same;
            f32 e;

            corner = D_L00_004C26A0[i][n];
            dir = *a;
            dir = vu0_sub_xyz(dir, D_L00_003E4D90[corner]);
            v.q = dir;
            axis = D_L00_004C2610[i][n];
            v.f[axis] = 0.0f;
            dir = v.q;
            dir = unit(dir);
            dist[k] = 1.0f - dot(dir, faces[i]);
            corner = D_L00_004C26A0[n][j];
            {
                vu0_q way = *b;

                way = vu0_sub_xyz(way, D_L00_003E4D90[corner]);
                v.q = way;
            }
            axis = D_L00_004C2610[n][j];
            v.f[axis] = 0.0f;
            dir = v.q;
            dir = unit(dir);
            same = dot(dir, faces[n]) >= 0.0f;
            e = 1.0f - dot(dir, faces[j]);
            if (same) {
                dist[k] -= e;
            } else {
                dist[k] += e;
            }
        }
        result = dist[1] < dist[0] ? dist[1] : dist[0];
    } else {
        Vec p, q;
        vu0_q u, w, at;
        s32 axis;

        corner = D_L00_004C26A0[i][j];
        axis = D_L00_004C2610[i][j];
        at = D_L00_003E4D90[corner];
        p.q = vu0_sub_xyz(at, *a);
        q.q = vu0_sub_xyz(*b, at);
        p.f[axis] = 0.0f;
        q.f[axis] = 0.0f;
        w = q.q;
        u = unit(p.q);
        result = 1.0f - dot(u, unit(w));
    }
    return result;
}
