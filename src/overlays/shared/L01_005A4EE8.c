#include "common.h"

extern void *func_L00_005F2FB8(void);

// Return the scale for the given index from the object's flags, or 0.0 when the index is not active.
f32 func_L01_005A4EE8(s32 arg0) {
    f32 var_f1;
    u8 *temp_v0;

    temp_v0 = func_L00_005F2FB8();
    if ((temp_v0 + arg0)[0x1F4] == 0) {
        return 0.0f;
    }
    var_f1 = 1.0f;
    if (temp_v0[0x204] != 0) {
        var_f1 = 8.0f;
    } else if (temp_v0[0x203] != 0) {
        var_f1 = 7.0f;
    } else if (temp_v0[0x202] != 0) {
        var_f1 = 6.0f;
    } else if (temp_v0[0x201] != 0) {
        var_f1 = 5.0f;
    } else if (temp_v0[0x200] != 0) {
        var_f1 = 4.0f;
    } else if (temp_v0[0x1FF] != 0) {
        var_f1 = 3.0f;
    } else if (temp_v0[0x1FE] != 0) {
        var_f1 = 2.0f;
    }
    if (arg0 == 1) {
        return var_f1;
    }
    if (arg0 == 3) {
        return var_f1 * 3.0f;
    }
    if (arg0 == 2) {
        return var_f1 * 5.0f;
    }
    if (arg0 == 4) {
        return var_f1 * 5.0f;
    }
    if (arg0 == 5) {
        return var_f1 * 10.0f;
    }
    return 0.0f;
}
