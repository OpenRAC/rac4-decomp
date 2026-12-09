/*
 * SIZE ours 172 / disc 164. Scale setup and VU result transfers differ in scheduling around calls.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_0047D5C8 nonmatching/shared/func_L01_0047D5C8.c --diff
 */
#include "vu0.h"

extern const vu0_q *D_00221A30;
extern void func_L01_0047BF18(void *);
extern void func_L01_0047D2E0(void *);
extern void func_L01_0047C6B8(void *);
extern void func_L01_0047CD30(void *, vu0_q);
extern void func_L01_0047CD20(void *);

/* Refresh the object position relative to the reference direction. */
void func_L01_0047D5C8(u8 *object)
{
    const vu0_q scale = 0x3E4CCCCD; /* 0.2f in the x lane. */
    u8 *state = *(u8 **)(object + 0xAC);
    vu0_q target;

    func_L01_0047BF18(object);
    func_L01_0047D2E0(object);
    func_L01_0047C6B8(object);

    __asm__(
        "lqc2 $vf3, %1\n\t"
        "lqc2 $vf1, %2\n\t"
        "vmulx.xyz $vf1, $vf1, $vf3x\n\t"
        "lqc2 $vf2, %3\n\t"
        "vadd.xyz $vf2, $vf2, $vf1\n\t"
        "qmfc2 %0, $vf2"
        : "=r"(target)
        : "m"(scale), "m"(*D_00221A30), "m"(*(vu0_q *)(object + 0x10))
        : "vf1", "vf2", "vf3");
    func_L01_0047CD30(object, target);
    func_L01_0047CD20(object);

    if (state[0x30] != 0) {
        __asm__(
            "lqc2 $vf3, %1\n\t"
            "lqc2 $vf1, %2\n\t"
            "lqc2 $vf2, %3\n\t"
            "vmulx.xyz $vf1, $vf1, $vf3x\n\t"
            "vsub.xyz $vf2, $vf2, $vf1\n\t"
            "qmfc2 %0, $vf2"
            : "=r"(target)
            : "m"(scale), "m"(*D_00221A30), "m"(*(vu0_q *)state)
            : "vf1", "vf2", "vf3");
        func_L01_0047CD30(object, target);
    }
}
