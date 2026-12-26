#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

f32 camera_arm_blend_full[2] = {0};

/* PAL: from rac3-decomp's func_L01_003F3378 */
f32 *camera_set_arm_blend(int i, f32 v) {
    f32 *p = &camera_arm_blend_full[i];
    *p = v;
    return p;
}
