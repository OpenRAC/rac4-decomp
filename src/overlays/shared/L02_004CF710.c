#include "common.h"
extern s32 func_L01_00492CF8();
/* Returns 1.0 when a state check on the object passes and 0.0 otherwise. */
f32 func_L02_004CF710(void) {
    if (func_L01_00492CF8()) return 1.0f;
    return 0.0f;
}
