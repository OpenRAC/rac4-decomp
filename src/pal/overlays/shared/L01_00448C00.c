/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef int u128 __attribute__((mode(TI)));

extern void func_00472798(u128 *arg0, f32 fparg0, f32 fparg1);
extern void func_L01_0042FA70(u128, u128, f32, f32, f32, s32, s32, s32, s32, s32, s32);

/* Builds a position from f and pos, then passes it and the remaining arguments to func_L01_0042FA70. */
void func_L01_00448C00(u128 pos, s32 arg1, f32 f)
{
    u128 buf;
    u128 sum;

    func_00472798(&buf, f * 0.3f, f);
    __asm__("vadd.xyz %0, %1, %2" : "=j"(sum) : "0"(buf), "j"(pos));
    buf = sum;
    func_L01_0042FA70(buf, 0, -100000.0f, 1.0f, -3.0f, arg1, 2, 2, 1, 0x40, 2);
}
