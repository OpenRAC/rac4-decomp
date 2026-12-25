#include "common.h"
#include "names/net.h"

/* Copies size bytes (rounded up to whole words) from words to out four bytes at a time, writing
   each word low byte first. */
void rt_md4_encode(u8 *out, u8 *words, u32 size) {
    u32 i;
    u8 *d;
    u8 *s;
    u32 word;
    u16 h;

    i = 0;
    if (size != 0) {
        d = out;
        s = words;
        do {
            i += 4;
            d[0] = s[0];
            word = *(u32 *)s;
            d[1] = (u8)(word >> 8);
            h = *(u16 *)(s + 2);
            d[2] = (u8)h;
            d[3] = s[3];
            s += 4;
            d += 4;
        } while (i < size);
    }
}
