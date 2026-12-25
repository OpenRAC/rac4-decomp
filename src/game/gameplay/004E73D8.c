#include "common.h"

/* Returns 1 if the flag byte at D_21DAE8 + index is set or the callee reports success, else 0. */
extern s32 func_0045CB50();
extern u8 D_21DAE8[];

s32 func_004E73D8(s32 index) {
    s32 result;
    u8 *flag;

    flag = D_21DAE8 + index;
    result = 0;
    if ((*flag != 0) || (func_0045CB50(flag) != 0)) {
        result = 1;
    }
    return result;
}
