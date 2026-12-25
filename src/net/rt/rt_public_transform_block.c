/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void libc_memset(void *, s32, s32);
extern void rt_integer_init();
extern void rt_montgomery_power(void *, void *, void *, void *);

/* Transforms one 64-byte block src with the modulus mod and the small exponent `exponent`, writing
   64 bytes to dst. */
void rt_public_transform_block(u8 *mod, s32 exponent, u8 *src, u8 *dst) {
    u8 exp_number[0x200];
    u8 a[0x40];
    u8 b[0x1C0];
    u8 c[0x40];
    u8 d[0x1C0];
    u8 result[0x200];

    rt_integer_init(exp_number);
    libc_memcpy(a, mod, 0x40);
    libc_memset(b, 0, 0x1C0);
    libc_memcpy(c, src, 0x40);
    libc_memset(d, 0, 0x1C0);
    rt_montgomery_power(result, c, exp_number, a);
    libc_memcpy(dst, result, 0x40);
}
