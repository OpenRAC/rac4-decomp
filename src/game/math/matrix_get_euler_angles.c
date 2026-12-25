/* cflags: -ffast-math @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern f32 math_atan2(f32, f32);

static __inline__ f32 length_xy(vu0_q *v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_square(*v));
    vu0_q root;
    root = vu0_sqrt(sum, saved);
    return vu0_read_x(root);
}

static __inline__ void sin_cos(f32 angle, f32 *sine, f32 *cosine) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    *sine = pair[0];
    *cosine = pair[1];
}

/* Extracts three rotation angles from a matrix: the second and third from the direction of its
   first row, then the first from its second row with those two turns undone. */
void matrix_get_euler_angles(f32 *matrix, f32 *angles) {
    f32 *forward = matrix;
    f32 sin_a, cos_a, x, y, z, first;
    angles[1] = math_atan2(length_xy((vu0_q *)matrix), -forward[2]);
    angles[2] = math_atan2(forward[0], forward[1]);
    if (__builtin_fabsf(angles[2]) > 1e-5f) {
        sin_cos(-angles[2], &sin_a, &cos_a);
        x = cos_a * matrix[4] - sin_a * matrix[5];
        y = sin_a * matrix[4] + cos_a * matrix[5];
    } else {
        x = matrix[4];
        y = matrix[5];
    }
    if (__builtin_fabsf(angles[1]) > 1e-5f) {
        sin_cos(-angles[1], &sin_a, &cos_a);
        z = -sin_a * x + cos_a * matrix[6];
        x = cos_a * x + sin_a * matrix[6];
    } else {
        z = matrix[6];
    }
    first = math_atan2(__builtin_sqrtf(x * x + y * y), z);
    angles[0] = first;
    if (y < 0.0f) {
        if (first < 0.0f) angles[0] = -3.14159274f - first;
        else angles[0] = 3.14159274f - first;
    }
}
