/* cflags: -mvu0-use-vf0-vf2 */
/*
 * SIZE ours 88 / disc 176. The looped matrix transform does not reproduce the unrolled VU schedule and scratch matrix stores.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_005E0FE0 nonmatching/shared/func_L00_005E0FE0.c --diff
 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q columns[4];
} Matrix;

typedef struct {
    u8 pad0[0x10];
    vu0_q translation;
    u8 pad20[0x38];
    Matrix *matrices;
    u8 pad5C[0x64];
    vu0_q basis[3];
} Type1;

/* Transform each column of the selected matrix by the object's basis. */
Matrix *func_L00_005E0FE0(Matrix *out, Type1 *object, s32 index) {
    const Matrix *matrix = &object->matrices[index];
    s32 column;
    for (column = 0; column < 4; ++column) {
        __asm__(
            "lqc2 $vf1, %1\n\t"
            "lqc2 $vf8, %2\n\t"
            "vmulax.xyzw ACC, $vf8, $vf1x\n\t"
            "lqc2 $vf7, %3\n\t"
            "vmadday.xyzw ACC, $vf7, $vf1y\n\t"
            "lqc2 $vf6, %4\n\t"
            "vmaddaz.xyzw ACC, $vf6, $vf1z\n\t"
            "lqc2 $vf4, %5\n\t"
            "vmaddw.xyzw $vf1, $vf4, $vf1w\n\t"
            "sqc2 $vf1, %0"
            : "=m"(out->columns[column])
            : "m"(matrix->columns[column]), "m"(object->basis[0]),
              "m"(object->basis[1]), "m"(object->basis[2]), "m"(object->translation)
            : "vf1", "vf4", "vf6", "vf7", "vf8");
    }
    return out;
}
