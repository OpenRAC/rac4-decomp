/* cflags:  */
#include "common.h"

/* Adapted from the matched PAL L00_00703BB0. Stores a nonnegative value in a slot clamped to 0..31. */
void func_L00_006FFE18(u8 *base, s32 a1, s32 value) {
    s32 *index = &a1;

    if (a1 >= 0x20) {
        a1 = 0x1F;
    }
    if (a1 < 0) {
        a1 = 0;
    }
    if (value < 0) {
        value = 0;
    }
    *(s32 *)(base + *index * 0x44 + 2616) = value;
}
