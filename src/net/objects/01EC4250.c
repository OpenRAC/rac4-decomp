/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

s32 func_01EA7DC8();
s32 func_01EC3460();
s32 func_01EC3498();

/* Returns the result of func_01EA7DC8, called under the lock. */
s32 func_01EC4250(void) {
    s32 temp_v0;
    s32 result;

    temp_v0 = func_01EC3460();
    result = temp_v0;
    if (temp_v0 == 0) {
        result = func_01EA7DC8();
        func_01EC3498();
    }
    return result;
}
