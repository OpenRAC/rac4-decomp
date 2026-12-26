/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { s32 cap; s32 n; u64 *d; } BigNumber;

extern s32 bigint_bit_length(BigNumber *);
extern s32 bigint_to_bytes(BigNumber *, u32, u32 *, u8 *);

/* Writes the big number a into out as len big-endian bytes, zero-padding the front; 0x10C when max < len or a needs more than len bytes. */
s32 bigint_to_bytes_padded(BigNumber *a, u32 len, u32 max, u32 *outLen, u8 *out)
{
    u32 n;
    s32 i;

    if (max < len) {
        return 0x10C;
    }
    n = (bigint_bit_length(a) + 7) / 8;
    if (len < n) {
        return 0x10C;
    }
    if (n < len) {
        for (i = 0; i < (s32)(len - n); i++) {
            out[i] = 0;
        }
        *outLen = len;
        return bigint_to_bytes(a, max, &n, out + i);
    }
    return bigint_to_bytes(a, max, outLen, out);
}
