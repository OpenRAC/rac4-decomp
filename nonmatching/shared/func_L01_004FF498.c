/* cflags: -mvu0-use-vf0-vf2 */
/* NTSC-U: BYTES 53/168 (17 words differ).
 * Reading the saved position before the null check recovers the retail extent
 * and delay slot. The VU registers, state pointer, and store schedule still differ.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_004FF498 nonmatching/shared/func_L01_004FF498.c --diff
 */
#include "vu0.h"

extern u8 *func_0046B930(s32, s32);
extern void func_00473A88(void *, u8, s32);
extern void func_L01_004FF3F0(void *);

/* Spawn the object and initialize its raised position and state. */
s32 func_L01_004FF498(vu0_q position, s32 arg1, s32 arg2)
{
    vu0_q saved;
    vu0_q offset;
    u8 *object;
    s32 *state;

    __asm__("qmtc2 %1, %0" : "=j"(saved) : "r"(position));
    object = func_0046B930(0x2760, 0x10);
    {
        vu0_q base = saved;
        if (object == NULL)
            return 0;
        saved = base;
        *(vu0_q *)(object + 0x10) = saved;
        __asm__("qmtc2 %1, %0" : "=j"(offset) : "r"(0x3F266666)); /* 0.65f */
        state = *(s32 **)(object + 0xAC);
        __asm__("vaddx.z %0, %0, %1x" : "+j"(saved) : "j"(offset));
        *(vu0_q *)(object + 0x10) = saved;
        object[0x30] = 0xFF;
        state[2] = arg1;
        state[1] = arg2;
        state[0] = 0;
        func_00473A88(object, 1, -1);
        func_L01_004FF3F0(object);
        return 1;
    }
}
