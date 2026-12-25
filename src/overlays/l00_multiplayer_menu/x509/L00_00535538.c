/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"

/* C adapted from rac3-decomp func_L39_004F9728 */

typedef struct Type1 {
    u32 f0;
    s32 f4;
    u8 *f8;
} Type1;

/* Reads a big-endian integer of type 2 (0x102 when negative); 0xFFFFFFFF if longer than 8 bytes. */
unsigned long func_L00_00535538(Type1 *arg0) {
    s32 neg = 0;
    unsigned long v = 0;
    u32 i;

    if (arg0 == 0) {
        return 0;
    }
    i = arg0->f4;
    if (i == 0x102) {
        neg = 1;
    } else if (i != 2) {
        return 0;
    }
    if (arg0->f0 > 8) {
        return 0xFFFFFFFFUL;
    }
    if (arg0->f8 == 0) {
        return 0;
    }
    for (i = 0; i < arg0->f0; i++) {
        v <<= 8;
        v |= arg0->f8[i];
    }
    return neg ? -v : v;
}
