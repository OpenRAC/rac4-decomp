/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Packs each four bytes of input into a word at words, low byte first, for size bytes rounded up
   to whole words. */
void rt_md4_decode(s32 *words, u8 *input, u32 size) {
    s32 *d;
    u8 *s;
    u32 i;

    i = 0;
    if (size != 0) {
        s = input;
        d = words;
        do {
            i += 4;
            *d = s[0] | (s[1] << 8) | (s[2] << 16) | (s[3] << 24);
            s += 4;
            d += 1;
        } while (i < size);
    }
}
