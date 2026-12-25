#include "common.h"
s32 func_L00_00696490(s32, s32);
s32 func_L00_00696588(s32);
/* If the first call succeeds for the argument, returns the result of a follow-up call with 0;
   otherwise returns 0. */
s32 func_L01_00653520(s32 key) {
    s32 result = 0;
    if (func_L00_00696490(key, 0) != 0) result = func_L00_00696588(0);
    return result;
}
