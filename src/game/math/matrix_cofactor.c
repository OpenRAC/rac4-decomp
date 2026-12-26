#include "common.h"
#include "names/game.h"
typedef struct Matrix3x4 { f32 f0; f32 f4; f32 f8; f32 fC; f32 f10; f32 f14; f32 f18; f32 f1C; f32 f20; f32 f24; f32 f28; f32 f2C; } Matrix3x4;
/* Writes the cofactors of the 3x3 part of matrix to out, with zero in the fourth column. */
void matrix_cofactor(Matrix3x4 *out, Matrix3x4 *matrix) {
    out->f0 = (f32) ((matrix->f28 * matrix->f14) - (matrix->f18 * matrix->f24));
    out->f4 = (f32) ((matrix->f8 * matrix->f24) - (matrix->f28 * matrix->f4));
    out->f8 = (f32) ((matrix->f18 * matrix->f4) - (matrix->f8 * matrix->f14));
    out->fC = 0.0f;
    out->f10 = (f32) ((matrix->f18 * matrix->f20) - (matrix->f10 * matrix->f28));
    out->f14 = (f32) ((matrix->f28 * matrix->f0) - (matrix->f8 * matrix->f20));
    out->f18 = (f32) ((matrix->f10 * matrix->f8) - (matrix->f18 * matrix->f0));
    out->f1C = 0.0f;
    out->f20 = (f32) ((matrix->f10 * matrix->f24) - (matrix->f20 * matrix->f14));
    out->f24 = (f32) ((matrix->f20 * matrix->f4) - (matrix->f0 * matrix->f24));
    out->f28 = (f32) ((matrix->f0 * matrix->f14) - (matrix->f10 * matrix->f4));
    out->f2C = 0.0f;
}
