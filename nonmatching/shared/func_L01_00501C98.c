/*
 * SIZE ours 284 / disc 300. The VU arguments and temporaries spill differently around the indirect call and angle calculations.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_00501C98 nonmatching/shared/func_L01_00501C98.c --diff
 */
#include "vu0.h"

extern vu0_q *func_0047BBD8(void *);
extern void func_L01_00501B38(vu0_q *, void *, s32);
extern f32 func_004539F0(f32, f32);

/* Derive look angles from the current target when the state uses that target. */
vu0_q *func_L01_00501C98(vu0_q *out, u8 *object, s32 mode)
{
    u8 *state = *(u8 **)(object + 0xAC);
    vu0_q *fallback = func_0047BBD8(*(void **)(state + 0x1D8));
    if (object[0x69] == 3 && (u32)(object[0x20] - 8) < 2) {
        u8 *target = *(u8 **)(state + 0x1FC);
        vu0_q position = target != NULL ? *(vu0_q *)(target + 0x10) : *fallback;
        vu0_q source = (*(vu0_q (**)(void *))(*(u8 **)(state + 0x204) + 0x3C))(
            *(void **)(state + 0x1D8));
        vu0_q direction;
        vu0_q length;
        vu0_q squared;
        vu0_q root;
        union {
            vu0_q vector;
            f32 lanes[4];
        } angles;

        __asm__(
            "lqc2 $vf1, %4\n\t"
            "qmtc2 %5, $vf2\n\t"
            "vsub.xyz $vf1, $vf1, $vf2\n\t"
            "qmfc2 %0, $vf1\n\t"
            "vmul.xyzw $vf1, $vf1, $vf1\n\t"
            "vaddy.x $vf1, $vf1, $vf1y\n\t"
            "vsqrt Q, $vf1x\n\t"
            "sqc2 $vf1, %2\n\t"
            "vwaitq\n\t"
            "vaddq.x $vf1, $vf0, Q\n\t"
            "qmfc2 %1, $vf1\n\t"
            "sqc2 $vf1, %3"
            : "=&r"(direction), "=r"(length), "=m"(squared), "=m"(root)
            : "m"(position), "r"(source)
            : "vf1", "vf2");

        angles.lanes[1] = -func_004539F0(vec_x(length), vec_z(direction));
        angles.lanes[2] = func_004539F0(vec_x(direction), vec_y(direction));
        angles.lanes[0] = 0.0f;
        angles.lanes[3] = 0.0f;
        *out = angles.vector;
    } else {
        func_L01_00501B38(out, object, mode);
    }
    return out;
}
