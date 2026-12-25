/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void func_00520DC8(void *, u8 *, s32);

/* Pads a message into a block: 0, 2, nonzero random bytes, 0, then the data. Returns 0, 1 if the
   block is too small or 2 without a random source. */
s32 rsa_pad_type_two(void *random, u8 *block, s32 block_len, u8 *data, s32 data_len) {
    u8 *p;
    s32 i;
    s32 n;
    s32 k;

    if (random == 0) {
        return 2;
    }
    if (block_len < data_len + 11) {
        return 1;
    }
    p = block + block_len - data_len;
    for (i = data_len - 1; i >= 0; i--) {
        p[i] = data[i];
    }
    k = data_len + 3;
    p = block;
    *p++ = 0;
    *p++ = 2;
    n = block_len - k;
    func_00520DC8(random, p, n);
    for (i = 0; i < n; i++) {
        if (p[i] == 0) {
            func_00520DC8(random, p + i, 1);
            i--;
        }
    }
    p[n] = 0;
    return 0;
}
