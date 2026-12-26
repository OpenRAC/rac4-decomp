#include "common.h"
#include "names/core.h"
#include "names/level_00.h"

s32 libc_sprintf(s32, void *, s32);
extern s32 D_002218F8[];
#define D_002218F0 (D_002218F8[0])

/* Formats value into the buffer out with the format string D_002218F8. */
void func_L00_0077A5D8(s32 value, s32 out) {
    libc_sprintf(out, &mp_number_format, value);
}
