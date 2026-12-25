/* cflags: -G0 */
#include "common.h"

extern s32 func_01EE8B88(s32);

/* Passes its third argument to func_01EE8B88; same body as func_01F07F04. */
s32 func_01F07FC8(s32 a0, s32 a1, s32 a2) {
    return func_01EE8B88(a2);
}
