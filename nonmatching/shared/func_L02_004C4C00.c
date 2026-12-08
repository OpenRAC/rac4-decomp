/*
 * SIZE ours 124 / disc 132. Pointer setup and the body pointer load are scheduled differently around the matrix transform.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L02_004C4C00 nonmatching/shared/func_L02_004C4C00.c --diff
 */
#include "vu0.h"

extern const vu0_q *D_002220B0;

/* Copy the object's orientation and transformed position to its attached player. */
void func_L02_004C4C00(u8 *object)
{
    u8 *state = *(u8 **)(object + 0xAC);
    u8 *owner = *(u8 **)(state + 0x170);
    u8 *player = *(u8 **)(owner + 0x2B8);
    vu0_q *axes;
    u8 *body;

    if (player == NULL)
        return;
    axes = (vu0_q *)(object + 0xC0);
    body = *(u8 **)(player + 0x2EF0);
    __asm__(
        "lqc2 $vf1, %2\n\t"
        "lqc2 $vf2, %3\n\t"
        "lqc2 $vf3, %4\n\t"
        "vmulax.xyzw ACC, $vf1, $vf2x\n\t"
        "lqc2 $vf4, %5\n\t"
        "vmadday.xyzw ACC, $vf3, $vf2y\n\t"
        "lqc2 $vf1, %6\n\t"
        "vmaddaz.xyzw ACC, $vf4, $vf2z\n\t"
        "vmaddw.xyzw $vf1, $vf1, $vf0w\n\t"
        "sqc2 $vf1, %0\n\t"
        "sqc2 $vf1, %1"
        : "=m"(*(vu0_q *)(player + 0xA0)), "=m"(*(vu0_q *)(body + 0x10))
        : "m"(*(vu0_q *)(object + 0xC0)), "m"(*D_002220B0),
          "m"(axes[1]), "m"(axes[2]), "m"(*(vu0_q *)(object + 0x10))
        : "vf1", "vf2", "vf3", "vf4");

    body = *(u8 **)(player + 0x2EF0);
    *(vu0_q *)(player + 0xB0) = *(vu0_q *)(object + 0xF0);
    *(vu0_q *)(body + 0xF0) = *(vu0_q *)(object + 0xF0);
    body = *(u8 **)(player + 0x2EF0);
    *(vu0_q *)(body + 0xC0) = *(vu0_q *)(object + 0xC0);
    *(vu0_q *)(body + 0xD0) = *(vu0_q *)(object + 0xD0);
    *(vu0_q *)(body + 0xE0) = *(vu0_q *)(object + 0xE0);
}
