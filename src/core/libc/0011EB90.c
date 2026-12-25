#include "common.h"
#include "names/core.h"

extern s64 libc_strtol(s32 arg0, s64 arg1, s32 arg2);

/* Calls the logger with a 64-bit zero id and 10, truncating the result. */
s32 func_0011EB90(s32 a0) {
    return (s32)libc_strtol(a0, 0, 0xA);
}
