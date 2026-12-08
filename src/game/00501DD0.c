#include "common.h"

s32 D_00220B04 = 0;

extern void func_00501D70(f32, f32, f32, f32);

/* Increments the counter D_00220B04 and then calls func_00501D70. */
void func_00501DD0(f32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    D_00220B04 = D_00220B04 + 1;
    func_00501D70(arg0, arg1, arg2, arg3);
}
