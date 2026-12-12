#include "common.h"

extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern u8 *D_003660F8[];

// In state 1, if a slot targets this object with a count of 3 or more, switch the object to state 5.
s32 func_L01_0044A0F0(u8 *obj) {
    s32 i;
    u8 *p;

    if (obj[0x20] != 1) {
        return 1;
    }
    for (i = 0, p = D_003660F8[0]; i < 10; p = D_003660F8[++i]) {
        if (p != 0 && *(u8 **)(p + 0x2EC) == obj && *(s32 *)(p + 0x2F0) >= 3) {
            func_L01_00591BD8(obj, 5, -1);
            return 1;
        }
    }
    return 0;
}
