/*
 * SIZE ours 456 / disc 480. The filter branches and VU-to-GPR lane extraction and reload schedule differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_005A1778 nonmatching/shared/func_L01_005A1778.c --diff
 */
#include "vu0.h"

extern s32 func_00510CA8(void *);
extern s32 func_0047BC10(void *);
extern u8 *func_00476690(void *);
extern s32 func_L01_005A14A8(void *, s32);

/* Test whether the candidate can be targeted under the current filters. */
s32 func_L01_005A1778(u8 *object, u8 *state, u8 *candidate)
{
    u8 kind;
    u8 *data;
    s32 filter;
    vu0_q origin;
    vu0_q position;
    vu0_q squared;
    vu0_q scratch;
    f32 limit;

    if (candidate == object || candidate == NULL)
        return 0;
    kind = candidate[0x20];
    if (kind == 0xFE || kind == 0xFD)
        return 0;
    if ((*(u16 *)(candidate + 0x34) & 1) && !func_00510CA8(candidate))
        return 0;
    if (candidate == *(u8 **)(state + 0x10) && *(s16 *)(state + 0x1E) > 0)
        return 1;
    if (!(*(u16 *)(state + 0x1C) & 0x1000) &&
        !(func_0047BC10(candidate) & *(s16 *)(state + 0x1A)))
        return 0;
    if ((*(u16 *)(state + 0x1C) & 0x1000) && (func_0047BC10(candidate) & 7))
        return 0;

    data = func_00476690(candidate);
    if (data == NULL || data[0x47] != 0 || *(f32 *)data <= 0.0f)
        return 0;
    if (*(s16 *)(state + 0x2C) != 0)
        return 1;

    __asm__(
        "lqc2 $vf1, %1\n\t"
        "qmfc2 %0, $vf1"
        : "=r"(origin) : "m"(*(vu0_q *)(object + 0x10)) : "vf1");
    position = *(vu0_q *)(candidate + 0x10);
    if (__builtin_fabsf(vec_z(origin) - vec_z(position)) > *(f32 *)(state + 0x38))
        return 0;
    filter = *(s32 *)(state + 0x30);
    if (filter != -1)
        return func_L01_005A14A8(candidate, filter) != 0;

    limit = *(f32 *)(state + 0x34);
    __asm__(
        "qmtc2 %2, $vf1\n\t"
        "qmtc2 %3, $vf2\n\t"
        "vsub.xyz $vf1, $vf1, $vf2\n\t"
        "vmul.xyzw $vf1, $vf1, $vf1\n\t"
        "vaddy.x $vf1, $vf1, $vf1y\n\t"
        "qmfc2 %0, $vf1\n\t"
        "sqc2 $vf1, %1"
        : "=r"(squared), "=m"(scratch) : "r"(origin), "r"(position) : "vf1", "vf2");
    return !(limit * limit < vec_x(squared));
}
