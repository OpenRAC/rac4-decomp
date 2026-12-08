/*
 * SIZE ours 224 / disc 244. The draft has a smaller frame and does not interleave scalar restores with the final VU stores.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_004C8460 nonmatching/shared/func_L01_004C8460.c --diff
 */
#include "vu0.h"

extern void *D_00221FB8;
extern s32 func_00472560(s32);
extern void func_004932F0(vu0_q *, s32, void *, s32, s32, vu0_q, s32, f32, f32, f32);

/* Save two positions, spawn effects at them, and copy the scaled direction. */
void func_L01_004C8460(void *unused, u8 *state, vu0_q first, vu0_q second,
                       vu0_q direction, f32 scale, f32 size)
{
    vu0_q positions[2];
    union {
        f32 scalar;
        u32 bits;
    } scale_bits;
    s32 effect;

    *(vu0_q *)(state + 0x10) = first;
    *(vu0_q *)(state + 0x50) = second;
    positions[0] = first;
    positions[1] = second;
    effect = func_00472560(5);
    func_004932F0(&positions[0], 2, D_00221FB8, 0, effect, 0, 0, size, size, 0.0f);
    effect = func_00472560(5);
    func_004932F0(&positions[1], 2, D_00221FB8, 0, effect, 0, 0, size, size, 0.0f);

    scale_bits.scalar = scale;
    __asm__(
        "lqc2 $vf1, %2\n\t"
        "qmtc2 %3, $vf2\n\t"
        "vmulx.xyz $vf1, $vf1, $vf2x\n\t"
        "sqc2 $vf1, %0\n\t"
        "sqc2 $vf1, %1"
        : "=m"(*(vu0_q *)(state + 0x60)), "=m"(*(vu0_q *)(state + 0x20))
        : "m"(direction), "r"(scale_bits.bits)
        : "vf1", "vf2");
}
