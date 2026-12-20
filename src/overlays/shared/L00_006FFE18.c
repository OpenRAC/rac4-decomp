/* cflags:  */
#include "common.h"

/* Adapted from the matched PAL L00_00703BB0. Stores a nonnegative value in a slot clamped to 0..31. */
void func_L00_006FFE18(u8 *a0, s32 a1, s32 a2) {
    s32 *index = &a1;

    if (a1 >= 0x20) {
        a1 = 0x1F;
    }
    if (a1 < 0) {
        a1 = 0;
    }
    if (a2 < 0) {
        a2 = 0;
    }
    *(s32 *)(a0 + *index * 0x44 + 2616) = a2;
}
