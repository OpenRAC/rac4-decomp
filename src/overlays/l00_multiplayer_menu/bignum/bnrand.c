/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);
extern void func_004FAD28(void *);
extern s32 func_00520DC8(s32, void *, s32);
extern void *crypto_malloc();
extern void *bn_bin2bn(unsigned char *s, int len, void *ret);

/* Makes a random number of `bits` bits: fills bytes from the random source, forces the top bit or two
   and optionally the low bit, and converts them to a bignum. Returns 1 on success. */
s32 bnrand(s32 result, s32 method, s32 bits, s32 two_top_bits, s32 odd) {
    s32 byte_count = (bits + 7) / 8;
    s32 top_bit = (bits - 1) % 8;
    s32 alloc_size = byte_count + 1;
    s32 mask = 0xFF << top_bit;
    s32 ret = 0;
    u8 *bytes = crypto_malloc(alloc_size);

    if (bytes != 0) {
        func_00520DC8(method, bytes, alloc_size);
        if (two_top_bits != 0) {
            if (top_bit == 0) {
                bytes[0] = 1;
                if (byte_count >= 2) {
                    bytes[1] |= 0x80;
                }
            } else {
                bytes[0] = (bytes[0] | (3 << (top_bit - 1))) & ~(mask << 1);
            }
        } else {
            bytes[0] = (bytes[0] | (1 << top_bit)) & ~(mask << 1);
        }
        if (odd != 0) {
            bytes[byte_count - 1] |= 1;
        }
        ret = bn_bin2bn(bytes, byte_count, (void *)result) != 0;
        libc_memset(bytes, 0, byte_count);
        func_004FAD28(bytes);
    }
    return ret;
}
