#include "common.h"
#include "names/pal/levels.h"

/* Inverts the 3x3 part of a matrix with rows four floats apart, using cofactors divided by the
   determinant. */
/* Three padded rows of native float cofactors, followed by reciprocal scaling.
 * The duplicated src[1] products are present in the retail implementation. */
void matrix3_invert(f32 *out, f32 *m) {
    f32 temp_f1;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 inverse_det;
    s32 row;
    temp_f6 = (m[5] * m[10]) - (m[6] * m[9]);
    out[0] = temp_f6;
    temp_f1 = m[1];
    out[1] = (f32) ((temp_f1 * m[9]) - (temp_f1 * m[10]));
    out[2] = (f32) ((m[1] * m[6]) - (m[2] * m[5]));
    temp_f5 = (m[6] * m[8]) - (m[4] * m[10]);
    out[4] = temp_f5;
    out[5] = (f32) ((m[0] * m[10]) - (m[2] * m[8]));
    out[6] = (f32) ((m[2] * m[4]) - (m[0] * m[6]));
    temp_f4 = (m[4] * m[9]) - (m[5] * m[8]);
    out[8] = temp_f4;
    out[9] = (f32) ((m[1] * m[8]) - (m[0] * m[9]));
    out[10] = (f32) ((m[0] * m[5]) - (m[1] * m[4]));
    inverse_det = 1.0f / ((m[0] * temp_f6) + (m[1] * temp_f5) + (m[2] * temp_f4));
    /* Three rows at the observed four-float stride. */
    for (row = 0; row < 3; row++) {
        out[row * 4] *= inverse_det;
        out[row * 4 + 1] *= inverse_det;
        out[row * 4 + 2] *= inverse_det;
    }
}
