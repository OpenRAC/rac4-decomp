/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"

extern void func_01F0C090(char *arg0, s32 arg1);
extern char D_0019E470[];

// Returns 1 when both +0xC words are clear, logging once if either +4 word is set.
s32 func_01F09B50(u8 *arg0) {
    u8 *b = arg0 + 0x8BA8;
    s32 result = 0;
    arg0 += 0x8B90;
    if (!*(s32 *)(arg0 + 12)) {
        if (!*(s32 *)(b + 12)) {
            if (*(s32 *)(arg0 + 4) || *(s32 *)(b + 4))
                func_01F0C090(D_0019E470, 920);
            result = 1;
        }
    }
    return result;
}
