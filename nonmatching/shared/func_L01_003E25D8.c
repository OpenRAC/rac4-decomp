/* Not matching yet: BYTES 11/748 (10 words differ) (tools/try_func.py func_L01_003E25D8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "vu0.h"

typedef struct {
    vu0_q corner[4];
    u32 color[4];
    f32 uv[4][2];
    u64 f70;
    u64 f78;
    u64 f80;
    u64 f88;
} Quad;

typedef struct {
    vu0_q row[3];
} Rows;

typedef struct {
    s16 vertex;
    s16 uv;
} Corner;

typedef struct {
    s32 alpha;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern u64 func_00448F98(s32, s32);
extern void func_0044DB58(void *, Quad *, vu0_q *, s32);
extern vu0_q D_002301C0;
extern Corner D_003A2B60[50][4];
extern f32 D_003A2E80[][2];
extern s32 D_00222B10;
vu0_q *D_00220D70 = 0;
vu0_q *D_00220D74 = 0;
vu0_q *D_00220D78 = 0;

static __inline__ void normalize_in(vu0_q *unit) {
    vu0_q saved[2], sum;
    s32 bits, acc, q;
    sum = vu0_reduce_scheduled_xyz(vu0_mul(*unit, *unit), vu0_ones());
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
    if (bits) {
        vu0_q r;
        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
        *unit = r;
    } else {
        vu0_q zero;
        zero = vu0_clear_xyz(sum);
        *unit = saved[1] = zero;
    }
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    normalize_in(p);
    return r;
}

/* The scalar product of two vectors. */
static __inline__ vu0_q dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return saved[0];
}

/* A point turned and moved by a matrix. */
static __inline__ vu0_q transform(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    vu0_q t = vu0_turn4(v, m);
    r[0] = t;
    return t;
}

static __inline__ void put_unit(vu0_q *out, const f32 *v) {
    *out = vu0_scale_xyz(*(const vu0_q *)v, vu0_const_x(0x3F800000));
}

static __inline__ void place(vu0_q *m, const vu0_q *basis, const vu0_q *position) {
    m[0] = basis[0];
    m[1] = basis[1];
    m[2] = basis[2];
    m[3] = *position;
}

/* Draws a fixed mesh of 50 textured quads in the frame of the object, in blue with the opacity of the object and
   transparent along one edge. */
void func_L01_003E25D8(Moby *moby) {
    Quad quad;
    vu0_q matrix[4];
    vu0_q *m;
    Vars *vars;
    s32 i, j, n;

    for (n = 3; n != -1; n--) {
    }
    vars = moby->vars;
    quad.f78 = func_00448F98(0xF, 1);
    quad.f80 = 0xFF9000000260UL;
    quad.f88 = 0x8000000048UL;
    quad.f70 = 0;
    place(matrix, moby->basis, &moby->position);
    ((f32 *)&matrix[3])[3] = 1.0f;
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = (vars->alpha << 24) | 0xFF0000;
    m = matrix;
    for (i = 0; i < 50; i++) {
        vu0_q point, way, turned;

        put_unit(&point, (f32 *)&D_00220D78[i]);
        turned = transform(point, matrix);
        way = turned;
        way = vu0_sub_xyz(way, D_002301C0);
        way = unit_of(way);
        point = vu0_turn(D_00220D74[i], m);
        dot(way, point);
        for (j = 0; j < 4; j++) {
            s32 a = D_003A2B60[i][j].vertex;
            s32 b = D_003A2B60[i][j].uv;
            const f32 *v = (const f32 *)((a << 4) + (s32)D_00220D70);

            put_unit(&quad.corner[j], v);
            quad.uv[j][0] = D_003A2E80[b][0];
            quad.uv[j][1] = D_003A2E80[b][1];
            if (((f32 *)v)[2] == -0.002112f) {
                quad.color[j] = 0xFF0000;
            }
        }
        
        func_0044DB58(&D_00222B10, &quad, matrix, 0);
    }
}
