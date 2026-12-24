/* PAL version of func_00522D00: frame counts for 50 Hz. */
#include "common.h"

s32 func_00522E18(s32, s32, s32 *, s32 *);
void func_00473868(u8 *, s32, f32, s32);

void func_00523EF8(u8 *arg0, s32 arg1, s32 arg2, f32 arg3) {
    u8 *s0;
    u8 *s1;
    s32 sp0;
    s32 sp4;

    if (*(s32 *)(arg0 + 0x2404) == 2) {
        s0 = *(u8 **)(arg0 + 0x23E0);
        s1 = *(u8 **)(arg0 + 0x23E4);
        if (s0 != NULL && s1 != NULL) {
            if (func_00522E18((s32)arg0, arg1, &sp0, &sp4) != 0 && arg1 != 0) {
                if (s0[0x54] != sp0) {
                    s32 i21 = (s32)arg3;
                    f32 f20 = (f32)arg2;
                    func_00473868(s0, sp0, f20, i21);
                    func_00473868(s1, sp4, f20, i21);
                }
                return;
            }
            {
                s64 idle = 1;

                if (s0[0x54] != 1) func_00473868(s0, idle, 0.0f, 6);
                if (s1[0x54] != idle) func_00473868(s1, idle, 0.0f, 6);
            }
        }
    }
}
