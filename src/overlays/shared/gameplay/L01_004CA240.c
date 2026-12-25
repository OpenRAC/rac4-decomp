#include "common.h"
extern f32 func_L01_004CA158(void *);
/* Returns whether the group's progress has reached 1. */
s32 func_L01_004CA240(void *moby) {
    return func_L01_004CA158(moby) >= 1.0f;
}
