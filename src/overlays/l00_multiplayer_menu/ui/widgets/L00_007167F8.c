/* cflags: @ee29 -O2 -G0 */
#include "common.h"

/* Returns the source text pointer, or the built-in buffer when none is set. */
s32 func_L00_007167F8(void *box) {
    s32 value = *(s32 *)((u8 *)box + 0xB78);
    if (value == 0) {
        return (s32)((u8 *)box + 0xB7C);
    }
    return value;
}
