/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EC0DB8(s32 a, s32 *b);

// Advances state 8 to 9 and starts the step; returns a status code (2 null object, 0xD2F3 null state, 0xD2F4 wrong state, 0xD2F7 failure).
s32 func_01EBF0A0(s32 arg0, s32 *arg1) {
    s32 r;

    if (arg0 == 0) {
        return 2;
    }
    if (arg1 == 0) {
        return 0xD2F3;
    }
    if (*arg1 != 8) {
        return 0xD2F4;
    }
    *arg1 = 9;
    r = func_01EC0DB8(arg0, arg1);
    if (r != 0) {
        *arg1 = 7;
        return 0xD2F7;
    }
    return r;
}
