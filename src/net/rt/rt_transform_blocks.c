/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern void rt_transform_block(s32, s32, u8 *, u8 *);
/* Applies modulus a and exponent exp to each whole 64-byte block from src to dst within size bytes.
   Returns the bytes processed. */
u32 rt_transform_blocks(s32 mod, s32 exp, u8 *src, u8 *dst, u32 size) {
    u32 done = 0;
    while (size >= 64) {
        rt_transform_block(mod, exp, src, dst);
        src += 64;
        dst += 64;
        size -= 64;
        done += 64;
    }
    return done;
}
