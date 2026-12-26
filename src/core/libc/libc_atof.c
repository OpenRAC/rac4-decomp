/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern f64 libc_strtod(s32, s32);

/* Converts a string to a number by calling the string-to-double routine with no end pointer. */
f64 libc_atof(s32 string) {
    return libc_strtod(string, 0);
}
