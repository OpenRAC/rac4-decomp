#include "common.h"

/* Writes the value through the pointer held in the low word of the second argument, unless it is
   null; probably a sound command callback storing its result. */
void func_004E2440(s32 result, s64 user_data) {
    s32 *dest;

    dest = (s32 *) (s32) user_data;
    if (dest != 0) {
        *dest = result;
    }
}
