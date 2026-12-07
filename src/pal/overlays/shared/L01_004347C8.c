/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *func_L01_00434678(u128 *pos, u128 *dir, s32 arg2, s32 arg3, s32 arg4, u128 *arg5);

// Calls func_L01_00434678 with the point 50 units along dir from pos (x, y and z; w is pos's).
// The VU0 macro instructions are asm with "j" (VU0 register) operands; the compiler loads and
// stores the operands itself (lqc2, sqc2), as retail's scheduling around them shows.
u8 *func_L01_004347C8(u128 *pos, u128 *dir, s32 arg2, s32 arg3, s32 arg4)
{
    u128 target;
    u128 step;
    u128 scale;
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(0x42480000)); /* 50.0f */
    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(step) : "0"(*dir), "j"(scale));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(target) : "0"(*pos), "j"(step));
    return func_L01_00434678(pos, dir, arg2, arg3, arg4, &target);
}
