/* cflags: -G0 */
#include "common.h"

extern s32 func_01EE7A88(s32);

/* Passes its third argument to func_01EE7A88. */
s32 func_01F07E40(s32 a0, s32 a1, s32 a2) {
    return func_01EE7A88(a2);
}
