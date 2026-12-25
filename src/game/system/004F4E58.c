/* cflags: -mno-split-addresses */
#include "common.h"

extern s8 D_221F2F_[];
#define D_221F2F (D_221F2F_[0])

/* Clears a 16-byte array. */
void func_004F4E58(void) {
    s32 i;
    s8 *byte;

    i = 0xF;
    byte = &D_221F2F;
    do {
        *byte = 0;
        i -= 1;
        byte -= 1;
    } while (i >= 0);
}
