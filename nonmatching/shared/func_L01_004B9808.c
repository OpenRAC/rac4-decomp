/*
 * SIZE ours 420 / disc 456. The axis transforms are generated as loops instead of the two interleaved VU batches.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_004B9808 nonmatching/shared/func_L01_004B9808.c --diff
 */
#include "vu0.h"

extern u8 D_00222B10[];
extern u8 D_00222B28[];
typedef void (*AxisCallback)(f32 *, f32 *, s32, s32);
typedef u32 (*ColorCallback)(s32, u32);

extern void func_L01_004B99D0(f32 *, f32 *, s32, s32);
extern u32 func_L01_004B9AB0(s32, u32);
extern u32 func_L01_004B9B48(s32, u32);
extern void func_0044D538(void *, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_004FE1B8(vu0_q *, f32);
extern void func_L01_00555320(void *, vu0_q *, AxisCallback, ColorCallback, s32, s32, f32);

static __inline__ void orient_axis(vu0_q *out, const vu0_q *axis, const vu0_q *axes)
{
    __asm__(
        "lqc2 $vf1, %1\n\t"
        "lqc2 $vf2, %2\n\t"
        "lqc2 $vf3, %3\n\t"
        "vmulax.xyz ACC, $vf2, $vf1x\n\t"
        "lqc2 $vf4, %4\n\t"
        "vmadday.xyz ACC, $vf3, $vf1y\n\t"
        "vmaddz.xyz $vf1, $vf4, $vf1z\n\t"
        "vsub.w $vf1, $vf1, $vf1\n\t"
        "sqc2 $vf1, %0"
        : "=m"(*out)
        : "m"(*axis), "m"(axes[0]), "m"(axes[1]), "m"(axes[2])
        : "vf1", "vf2", "vf3", "vf4");
}

static __inline__ void scale_axis(vu0_q *axis, u32 bits)
{
    __asm__(
        "lqc2 $vf1, %0\n\t"
        "qmtc2 %1, $vf2\n\t"
        "vmulx.xyz $vf1, $vf1, $vf2x\n\t"
        "sqc2 $vf1, %0"
        : "+m"(*axis) : "r"(bits) : "vf1", "vf2");
}

/* Submit two differently oriented transforms at the object's position. */
void func_L01_004B9808(u8 *object)
{
    u8 *state = *(u8 **)(object + 0xAC);
    const vu0_q *axes = (const vu0_q *)(object + 0xC0);
    vu0_q rotation[3];
    vu0_q first[4];
    vu0_q second[4];
    s32 i;

    func_0044D538(D_00222B10, 22);
    func_0044D2B8(D_00222B10, 1, 1, 1);
    func_004FE1B8(rotation, *(f32 *)(state + 0x10));
    for (i = 0; i < 3; i++)
        orient_axis(&first[i], &rotation[i], axes);
    first[3] = *(vu0_q *)(object + 0x10);
    func_L01_00555320(D_00222B28, first, func_L01_004B99D0, func_L01_004B9AB0, 4, 16, 0.0f);

    func_004FE1B8(rotation, *(f32 *)(state + 0x14));
    for (i = 0; i < 3; i++)
        orient_axis(&second[i], &rotation[i], axes);
    scale_axis(&second[0], 0x40000000); /* 2.0f */
    scale_axis(&second[1], 0x3F666666); /* 0.9f */
    scale_axis(&second[2], 0x3F666666);
    second[3] = *(vu0_q *)(object + 0x10);
    func_L01_00555320(D_00222B28, second, func_L01_004B99D0, func_L01_004B9B48, 4, 16, 0.0f);
}
