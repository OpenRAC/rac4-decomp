#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

f32 camera_arm_blend[2] = {0};

/* from rac3-decomp's func_L01_003F3378 */
f32 *camera_set_arm_blend(int i, f32 v) {
    f32 *p = &camera_arm_blend[i];
    *p = v;
    return p;
}
