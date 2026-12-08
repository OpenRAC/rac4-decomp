#include "common.h"

extern s16 func_00547D58(s32, s32);

/* Calls func_00547D58 and returns its value decremented by one when that value is positive. */
s32 func_00547D98(s32 arg0, s32 arg1) {
    s32 temp_v0 = func_00547D58(arg0, arg1);
    s32 temp_a0 = temp_v0 - 1;
    s32 limit = -1;
    return (limit < temp_a0) ? temp_a0 : temp_v0;
}
