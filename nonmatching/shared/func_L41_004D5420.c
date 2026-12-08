/* SIZE ours 444 / disc 428: the matrix and draw loops group VU0 work differently.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L41_004D5420 nonmatching/shared/func_L41_004D5420.c --diff
 */
#include "vu0.h"

typedef struct {
    vu0_q vectors[9];
} Type1;

extern u8 D_00222590[];
extern void func_0044DB58(void *, Type1 *, void *, s32);

static __inline__ void transform(vu0_q *pair, const vu0_q *basis) {
    __asm__(
        "lqc2 $vf3, %0\n\t"
        "lqc2 $vf1, %2\n\t"
        "lqc2 $vf2, %3\n\t"
        "vmulax.xyzw ACC, $vf1, $vf3x\n\t"
        "lqc2 $vf1, %4\n\t"
        "vmadday.xyzw ACC, $vf2, $vf3y\n\t"
        "vmaddaz.xyzw ACC, $vf1, $vf3z\n\t"
        "lqc2 $vf4, %1\n\t"
        "vmaddw.xyzw $vf1, $vf0, $vf3w\n\t"
        "sqc2 $vf1, %0\n\t"
        "lqc2 $vf2, %2\n\t"
        "lqc2 $vf1, %3\n\t"
        "vmulax.xyzw ACC, $vf2, $vf4x\n\t"
        "vmadday.xyzw ACC, $vf1, $vf4y\n\t"
        "lqc2 $vf2, %4\n\t"
        "vmaddaz.xyzw ACC, $vf2, $vf4z\n\t"
        "vmaddw.xyzw $vf1, $vf0, $vf4w\n\t"
        "sqc2 $vf1, %1"
        : "+m"(pair[0]), "+m"(pair[1])
        : "m"(basis[0]), "m"(basis[1]), "m"(basis[2]));
}

void func_L41_004D5420(Type1 *entries, s32 count, const vu0_q *basis, s32 passes, void *context) {
    vu0_q squared[3];
    s32 index;
    s32 pass;

    for (index = 0; index < count; index++) {
        transform(&entries[index].vectors[2], basis);
    }

    __asm__(
        "lqc2 $vf2, %3\n\t"
        "lqc2 $vf3, %4\n\t"
        "vmulax.xyzw ACC, $vf2, $vf2x\n\t"
        "lqc2 $vf1, %5\n\t"
        "vmadday.xyzw ACC, $vf3, $vf2y\n\t"
        "vmaddz.xyzw $vf4, $vf1, $vf2z\n\t"
        "vmulax.xyzw ACC, $vf2, $vf3x\n\t"
        "sqc2 $vf4, %0\n\t"
        "vmadday.xyzw ACC, $vf3, $vf3y\n\t"
        "vmaddz.xyzw $vf4, $vf1, $vf3z\n\t"
        "vmulax.xyzw ACC, $vf2, $vf1x\n\t"
        "sqc2 $vf4, %1\n\t"
        "vmadday.xyzw ACC, $vf3, $vf1y\n\t"
        "vmaddz.xyzw $vf1, $vf1, $vf1z\n\t"
        "sqc2 $vf1, %2"
        : "=m"(squared[0]), "=m"(squared[1]), "=m"(squared[2])
        : "m"(basis[0]), "m"(basis[1]), "m"(basis[2]));

    for (pass = 0; pass < passes; pass++) {
        s32 pair = (pass & 1) != 0 ? 2 : 0;
        for (index = 0; index < count; index++) {
            transform(&entries[index].vectors[pair], squared);
            func_0044DB58(D_00222590, &entries[index], context, 1);
        }
    }
}
