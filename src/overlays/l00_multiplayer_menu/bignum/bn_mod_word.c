/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/levels.h"

extern u64 func_00130480(u64, u64);

/* Returns the remainder of a bignum divided by a word, working through 32-bit halves from the
   top. */
u64 bn_mod_word(s32 *bn, u64 divisor) {
    u64 remainder;
    s32 i;
    u64 *words;
    u64 w;
    u64 m;

    remainder = 0;
    for (i = bn[1] - 1; i >= 0;) {
        words = (u64 *)bn[0];
loop:
        w = words[i];
        m = 0xFFFFFFFF;
        i--;
        remainder = func_00130480((remainder << 32) | (w >> 32), divisor);
        remainder = func_00130480((remainder << 32) | (w & m), divisor);
        if (i >= 0) {
            goto loop;
        }
        break;
    }
    return remainder;
}
