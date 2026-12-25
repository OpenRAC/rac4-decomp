/* cflags: @ee29 @eeas -G0 */
#include "common.h"
#include "names/pal/levels.h"

#define STEP(w, x, y, z, shift, index) { \
    tmp = (w) << (16 - (shift)); \
    (w) >>= (shift); \
    (w) |= tmp; \
    (w) = (w) - table[index] - ((x) & (y)) - (~(x) & (z)); \
}

#define ROUND(n) { \
    STEP(d, c, b, a, 5, (n) + 3); \
    STEP(c, b, a, d, 3, (n) + 2); \
    STEP(b, a, d, c, 2, (n) + 1); \
    STEP(a, d, c, b, 1, (n)); \
}

#define ADJUST() { \
    d -= table[c & 63]; \
    c -= table[b & 63]; \
    b -= table[a & 63]; \
    a -= table[d & 63]; \
}

/* Transform the low halves of two words in place using sixteen reverse rounds. */
void rc2_decrypt(u64 *words, const u16 *entries)
{
    u16 tmp, a, b, c, d;
    const u16 *table = entries;
    u64 word;

    word = words[0];
    a = (u16)word;
    b = (u16)(word >> 16);
    word = words[1];
    c = (u16)word;
    d = (u16)(word >> 16);

    ROUND(60);
    ROUND(56);
    ROUND(52);
    ROUND(48);
    ROUND(44);
    ADJUST();
    ROUND(40);
    ROUND(36);
    ROUND(32);
    ROUND(28);
    ROUND(24);
    ROUND(20);
    ADJUST();
    ROUND(16);
    ROUND(12);
    ROUND(8);
    ROUND(4);
    ROUND(0);

    words[0] = (u64)a | ((u64)b << 16);
    words[1] = (u64)c | ((u64)d << 16);
}
