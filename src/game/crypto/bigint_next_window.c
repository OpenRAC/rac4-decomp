/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { s32 cap; s32 n; u64 *d; } BigNumber;

/* Reads the next window of a number's bits from bit pos downwards: skips leading zero bits, takes up to
   width bits, drops trailing zero bits, and returns the bits consumed and the window value. */
s32 bigint_next_window(BigNumber *a, s32 pos, s32 width, s32 *len, s32 *val)
{
    u64 x;
    s32 idx;
    s32 bit;
    s32 count;
    s32 n;

    count = 0;
    idx = pos / 64;
    bit = pos % 64;
    x = a->d[idx];
    x <<= 63 - bit;
    idx--;
    while (!(x & 0x8000000000000000)) {
        bit--;
        count++;
        if (--pos < 0) {
            *len = count;
            *val = x >> 63;
            return 0;
        }
        if (bit < 0) {
            x = a->d[idx];
            idx--;
            bit = 63;
        } else {
            x <<= 1;
        }
    }
    n = bit + 1;
    if (n < width) {
        if (idx >= 0) {
            x |= a->d[idx] >> n;
        } else {
            width = n;
        }
    }
    x >>= 64 - width;
    while (!(x & 1)) {
        x >>= 1;
        width--;
    }
    *len = count + width;
    *val = x;
    return 0;
}
