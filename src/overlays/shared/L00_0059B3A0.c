#include "common.h"
#include "names/level_00.h"

f32 camera_arm_blend[2] = {0};

/* from rac3-decomp's func_L01_003F3378 */
f32 *func_L00_0059B3A0(int i, f32 v) {
    f32 *p = &camera_arm_blend[i];
    *p = v;
    return p;
}
