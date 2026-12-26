/* cflags: @divpad -G16 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

s32 quaternion_next_axis[3] = {1, 2, 0};

/* Converts the rotation of a 4x4 matrix to a quaternion, using the largest diagonal term when the trace is not positive. */
void matrix_to_quaternion(vu0_q *out, f32 (*m)[4]) {
    f32 q[4] __attribute__((aligned(16)));
    f32 trace = m[0][0] + m[1][1] + m[2][2];
    f32 root, scale, other_root, other_scale;
    s32 i, j, k;

    if (trace > 0.0f) {
        root = sqrt_asm(trace + 1.0f);
        q[3] = root * 0.5f;
        scale = 0.5f / root;
        q[0] = (m[2][1] - m[1][2]) * scale;
        q[1] = (m[0][2] - m[2][0]) * scale;
        q[2] = (m[1][0] - m[0][1]) * scale;
    } else {
        i = 0;
        if (m[1][1] > m[0][0]) {
            i = 1;
        }
        if (m[2][2] > m[i][i]) {
            i = 2;
        }
        j = quaternion_next_axis[i];
        k = quaternion_next_axis[j];
        other_root = sqrt_asm(m[i][i] - (m[j][j] + m[k][k]) + 1.0f);
        q[i] = other_root * 0.5f;
        other_scale = 0.5f / other_root;
        q[3] = (m[k][j] - m[j][k]) * other_scale;
        q[j] = (m[i][j] + m[j][i]) * other_scale;
        q[k] = (m[i][k] + m[k][i]) * other_scale;
    }
    *out = *(vu0_q *)q;
}
