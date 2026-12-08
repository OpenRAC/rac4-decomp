/* cflags: -mvu0-use-vf0-vf2 */
/* NTSC-U: BYTES 10/180 (8 words differ).
 * Stack slots and the branch delay slot now agree. The state and offset pointers
 * use the opposite saved registers, changing their prologue and later uses.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_004A88F8 nonmatching/shared/func_L01_004A88F8.c --diff
 */
#include "vu0.h"

extern void func_0046C880(void *, s32, vu0_q *);
extern void func_0046C978(void *, s32, vu0_q *);

/* Find the attachment origin and apply an optional local-space offset. */
vu0_q func_L01_004A88F8(u8 *object, const vu0_q *offset)
{
    vu0_q matrix[4];
    vu0_q scratch[2];
    vu0_q row;
    u8 *state = *(u8 **)(object + 0xAC);
    u8 kind;

    func_0046C880(object, 0, matrix);
    kind = state[0x674];
    if (kind == 1 || kind == 8 || kind == 0 || kind == 5)
        scratch[1] = matrix[3];
    else
        func_0046C978(*(void **)(state + 0x6C8), 0, &scratch[1]);

    row = matrix[0];
    if (offset != NULL) {
        __asm__(
            "lqc2 $vf3, %6\n\t"
            "vmulax.xyzw ACC, %2, $vf3x\n\t"
            "lqc2 $vf2, %3\n\t"
            "vmadday.xyzw ACC, $vf2, $vf3y\n\t"
            "lqc2 %2, %4\n\t"
            "vmaddaz.xyzw ACC, %2, $vf3z\n\t"
            "lqc2 $vf2, %5\n\t"
            "vmaddw.xyzw $vf2, $vf2, $vf3w\n\t"
            "lqc2 %2, %0\n\t"
            "vadd.xyz %2, %2, $vf2\n\t"
            "sqc2 $vf2, %1\n\t"
            "sqc2 %2, %0"
            : "+m"(scratch[1]), "=m"(scratch[0]), "+j"(row)
            : "m"(matrix[1]), "m"(matrix[2]), "m"(matrix[3]), "m"(*offset)
            : "vf2", "vf3");
    }
    return scratch[1];
}
