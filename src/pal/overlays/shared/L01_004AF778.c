/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
#include "vu0.h"

extern void func_L01_004AD9F8(u8 *object);

// Runs func_L01_004AD9F8 on the object, then raises its position's z by 3 in mode 3.
void func_L01_004AF778(u8 *object, s32 mode)
{
    func_L01_004AD9F8(object);
    if (mode == 3) {
        vu0_q lift;
        vu0_q pos;
        __asm__("qmtc2 %1, %0" : "=j"(lift) : "r"(0x40400000)); /* 3.0f */
        __asm__("vaddx.z %0, %1, %2x" : "=j"(pos) : "0"(*(vu0_q *)(object + 0x10)), "j"(lift));
        *(vu0_q *)(object + 0x10) = pos;
    }
}
