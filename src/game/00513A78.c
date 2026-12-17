/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
#include "vu0.h"

extern void func_00513750(s32, vu0_q, f32, f32, f32);

void func_00513A78(s32 arg0, f32 f0, f32 f1, f32 f2) {
    func_00513750(arg0, vu0_set_z(vu0_zero(), vu0_scalar(0x3F19999A)), f0, f1, f2);
}
