/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
#include "vu0.h"

extern void func_0047AF98(s32, vu0_q);

void func_0047AF68(s32 arg0, vu0_q arg1) {
    vu0_q vec0;
    vu0_q vec1;
    vu0_q vec2;

    vec0 = vu0_from_quad(arg1);
    vec1 = vu0_scalar((s32)0xBF800000);
    vec2 = vu0_scale_xyz(vec0, vec1);
    func_0047AF98(arg0, vec2);
}
