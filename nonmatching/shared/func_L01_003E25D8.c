/* Not matching yet: SIZE ours 732 / disc 748 (tools/try_func.py func_L01_003E25D8 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q corner[4];
    u32 color[4];
    f32 uv[4][2];
    u64 registers[4];
} Quad;

typedef struct { s16 a, b; } Corner;
typedef struct { s32 alpha; } Data;
typedef struct {
    u8 pad0[0xAC];
    Data *data;
} Moby;

typedef struct { vu0_q r[3]; } Mat3;
typedef union { vu0_q q; f32 f[4]; } Vec;

extern Corner D_003A2B60[][4];
extern f32 D_003A2E80[][2];
extern f32 D_003A2E84[][2];
extern vu0_q D_002301C0;
vu0_q *D_00220D70 = 0;
vu0_q *D_00220D74 = 0;
vu0_q *D_00220D78 = 0;
extern s32 D_00222B10;
extern u64 func_00448F98(s32, s32);
extern void func_0044DB58(void *, Quad *, vu0_q *, s32);

static __inline__ vu0_q transform4(vu0_q v, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    vu0_q r;
    __asm__("vmulax.xyzw ACC, %1, %0x" : "+j"(v) : "j"(x));
    __asm__("vmadday.xyzw ACC, %1, %0y" : "+j"(v) : "j"(y));
    __asm__("vmaddaz.xyzw ACC, %1, %0z" : "+j"(v) : "j"(z));
    __asm__("vmaddw.xyzw %0, %1, %2w" : "=j"(r) : "0"(w), "j"(v));
    return r;
}

static __inline__ void normalize(vu0_q *v, vu0_q *saved, vu0_q sum) {
    if (vu0_begin_normalize(sum, &saved[0])) {
        *v = vu0_apply_unit_xyz(v);
    } else {
        vu0_q zero = vu0_clear_xyz(sum);
        *v = zero;
        saved[1] = zero;
    }
}

/* Draw callback: draws a fixed mesh of 50 textured quads in the object's frame, in blue with the object's opacity. */
void func_L01_003E25D8(Moby *moby) {
    Quad quad;
    vu0_q matrix[4];
    Vec position;
    vu0_q saved[2];
    vu0_q to_vertex;
    vu0_q one;
    vu0_q ones;
    s32 left;
    s32 i;
    s32 j;
    Data *data;

    for (left = 3; left != -1; left--) {
    }
    one = vu0_const_x(0x3F800000);
    ones = vu0_ones();
    data = moby->data;
    quad.registers[1] = func_00448F98(0xF, 1);
    { vu0_q *rows = (vu0_q *)((u8 *)moby + 0xC0);
    matrix[0] = rows[0];
    matrix[1] = rows[1];
    matrix[2] = rows[2]; }
    matrix[3] = *(vu0_q *)((u8 *)moby + 0x10);
    ((f32 *)&matrix[3])[3] = 1.0f;
    quad.registers[2] = 0xFF9000000260UL;
    quad.registers[3] = 0x8000000048UL;
    quad.registers[0] = 0;
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = (data->alpha << 24) | 0xFF0000;
    for (i = 0; i < 50; i++) {
        vu0_q point = vu0_scale_xyz(D_00220D78[i], one);
        vu0_q turned = transform4(point, matrix[0], matrix[1], matrix[2], matrix[3]);
        vu0_q offset;
        vu0_q sum;
        vu0_q normal;

        position.q = turned;
        to_vertex = vu0_sub_xyz(turned, D_002301C0);
        sum = vu0_reduce_xyz(vu0_square(to_vertex), ones);
        normalize(&to_vertex, saved, sum);
        normal = vu0_rotate_resident(D_00220D74[i], matrix[0], matrix[1], matrix[2]);
        position.q = vu0_reduce_xyz(vu0_mul(to_vertex, normal), ones);
        for (j = 0; j < 4; j++) {
            s32 a = D_003A2B60[i][j].a;
            s32 b = D_003A2B60[i][j].b;
            vu0_q *v = &D_00220D70[a];
            quad.corner[j] = vu0_scale_xyz(*v, one);
            quad.uv[j][0] = D_003A2E80[b][0];
            quad.uv[j][1] = D_003A2E84[b][0];
            if (((f32 *)v)[2] == -0.002112f) {
                quad.color[j] = 0xFF0000;
            }
        }
        func_0044DB58(&D_00222B10, &quad, matrix, 0);
    }
}
