/* Not matching yet: BYTES 36/104 (14 words differ) (tools/try_func.py func_0046D600 --diff). Not part of the build. */
#include "common.h"

extern s32 D_002480E0[];

static __inline__ void wait(s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
    }
}

/* Walks the 4,096 table words and counts down the byte at bits 16 to 23 of each one that is set. */
void func_0046D600(void) {
    s32 i;
    s32 word;
    s32 count;
    s32 next;

    for (i = 0; i < 0x1000; i = next) {
        next = i + 1;
        word = D_002480E0[i];
        if (word != 0) {
            word = (word >> 16) & 0xFF;
            for (count = 0; count != word; count++) {
            }
        }
    }
}
