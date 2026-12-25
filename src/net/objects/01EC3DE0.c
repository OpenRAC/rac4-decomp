/* cflags: @ee32-040921 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
s32 func_01EA7D98(s32, s32);
s32 func_01EC3460();
s32 func_01EC3498();

/* Under the lock, calls func_01EA7D98 with both arguments. Returns 2 when the first is zero. */
s32 func_01EC3DE0(s32 arg0, s32 arg1) {
    s32 lock_result = func_01EC3460();
    s32 result;

    if (lock_result == 0) {
        result = 2;
        if (arg0 != 0) {
            result = func_01EA7D98(arg0, arg1);
        }
        func_01EC3498();
        return result;
    }
    return lock_result;
}
