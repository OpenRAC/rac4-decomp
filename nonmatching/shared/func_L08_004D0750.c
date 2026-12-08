/* cflags: -mno-split-addresses -mvu0-use-vf0-vf3 */
/* SIZE ours 584 / disc 900. The chain constructor folds repeated address calculations and child-pointer reloads; the retail frame and VU0 spill schedule differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L08_004D0750 nonmatching/shared/func_L08_004D0750.c --diff
 */
#include "vu0.h"

extern u8 *D_00222694[];
extern void func_0046C978(u8 *, s32, vu0_q *);
extern u8 *func_0046B930(s32, s32);
extern void func_004706F0(u8 *);

s32 func_L08_004D0750(u8 *object, s32 count, f32 rest_length, f32 stiffness, f32 damping)
{
    u8 *p = *(u8 **)(object + 0xAC);
    s32 chain;

    for (chain = 0; chain < 3; chain++) {
        u8 *group = p + chain * 0x1E0;
        s32 i;
        vu0_q position;
        vu0_q scalar;
        vu0_q anchor;

        *(s32 *)(group + 0x1F0) = count;
        *(f32 *)(group + 0x1F8) = stiffness;
        *(f32 *)(group + 0x1FC) = damping;
        for (i = 0; i < *(s32 *)(group + 0x1F0); i++) {
            u8 *link = group + i * 0x50;
            u8 *child;

            if (i == 0) {
                func_0046C978(object, chain + 2, &position);
            } else {
                __asm__("qmtc2 %1, %0" : "=j"(scalar) : "r"(0x3FD9999A));
                __asm__("vsubx.z %0, %0, %1x" : "+j"(position) : "j"(scalar));
            }
            *(vu0_q *)(link + 0x20) = position;
            *(f32 *)(link + 0x58) = rest_length;
            if (i == 0) {
                *(u8 **)(link + 0x50) = link + 0x70;
                *(s32 *)(link + 0x60) += 1;
            } else if (i == *(s32 *)(group + 0x1F0) - 1) {
                *(u8 **)(link + 0x50) = link - 0x30;
                *(s32 *)(link + 0x60) += 1;
            } else {
                *(u8 **)(link + 0x50) = link - 0x30;
                *(u8 **)(link + 0x54) = link + 0x70;
                *(f32 *)(link + 0x5C) = rest_length;
                *(s32 *)(link + 0x60) += 2;
            }

            if (i >= *(s32 *)(group + 0x1F0) - 1) {
                *(u8 **)(link + 0x64) = NULL;
                continue;
            }
            child = func_0046B930(0x205A, 0x10);
            *(u8 **)(link + 0x64) = child;
            if (child == NULL) {
                return 0;
            }
            child[0x30] = object[0x30];
            *(u16 *)(child + 0x32) = *(u16 *)(object + 0x32);
            *(vu0_q *)(child + 0x10) = position;
            *(vu0_q *)(child + 0xF0) = *(vu0_q *)(object + 0xF0);
            *(u64 *)(child + 0x38) = *(u64 *)(object + 0x38);
            **(u8 ***)(child + 0xAC) = i != 0 ? *(u8 **)(link + 0x14) : NULL;
            func_004706F0(child);
        }

        *(u8 **)(group + 0x1C0) = group + 0x20;
        *(vu0_q *)(group + 0x1B0) = *(vu0_q *)(group + 0x20);
        *(u8 **)(group + 0x1E0) = group + 0x160;
        *(s32 *)(group + 0x1F4) += 2;
        anchor = *(vu0_q *)(D_00222694[0] + *(s32 *)p * 0x100 + 0x10);
        *(vu0_q *)(group + 0x1D0) = anchor;
        __asm__("qmtc2 %1, %0" : "=j"(scalar) : "r"(0x3FD9999A));
        __asm__("vsubx.z %0, %0, %1x" : "+j"(anchor) : "j"(scalar));
        __asm__("qmtc2 %1, %0" : "=j"(scalar) : "r"(0x40333333));
        __asm__("vaddx.z %0, %0, %1x" : "+j"(anchor) : "j"(scalar));
        *(vu0_q *)(group + 0x160) = anchor;
        *(vu0_q *)(group + 0x1D0) = anchor;
    }
    return 1;
}
