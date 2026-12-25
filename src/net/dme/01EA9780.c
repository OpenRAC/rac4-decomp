/* cflags: -G0 */
#include "common.h"

extern s32 D_001681A8;

/* Stores a value in a global beside the heap hooks and returns 0. */
s32 func_01EA9780(s32 value) {
    D_001681A8 = value;
    return 0;
}
