/* Not matching yet: SIZE ours 488 / disc 480 (tools/try_func.py func_004FDE18 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math */
#include "common.h"
#include "vu0.h"

extern s32 D_00220400[2];

/* Converts the rotation of a 4x4 matrix to a quaternion, using the largest diagonal term when the trace is not positive. */
void func_004FDE18(vu0_q *out, f32 (*m)[4]) {
    f32 q[4] __attribute__((aligned(16)));
    f32 trace = m[0][0] + m[1][1] + m[2][2];
    f32 root;
    s32 i, j, k;

    if (trace > 0.0f) {
        root = __builtin_sqrtf(trace + 1.0f);
        q[3] = root * 0.5f;
        root = 0.5f / root;
        q[0] = (m[2][1] - m[1][2]) * root;
        q[1] = (m[0][2] - m[2][0]) * root;
        q[2] = (m[1][0] - m[0][1]) * root;
    } else {
        i = 0;
        if (m[0][0] < m[1][1]) i = 1;
        if (m[i][i] < m[2][2]) i = 2;
        j = D_00220400[i];
        k = D_00220400[j];
        root = __builtin_sqrtf(m[i][i] - (m[j][j] + m[k][k]) + 1.0f);
        q[i] = root * 0.5f;
        if (root != 0.0f) root = 0.5f / root;
        q[3] = (m[k][j] - m[j][k]) * root;
        q[j] = (m[j][i] + m[i][j]) * root;
        q[k] = (m[k][i] + m[i][k]) * root;
    }
    *out = *(vu0_q *)q;
}
