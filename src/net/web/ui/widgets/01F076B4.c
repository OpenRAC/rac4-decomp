/* cflags: -G0 */
#include "common.h"

/* Sets the word at +0x10C to 1. */
void func_01F076B4(u8 *a0) {
    *(s32*)(a0 + 0x10C) = 1;
}
