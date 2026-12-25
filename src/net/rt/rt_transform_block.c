/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void libc_memset(void *, s32, s32);
extern void rt_montgomery_power(void *, void *, void *, void *);

/* Raises the 64-byte block src to the power exp modulo mod and writes the low 64 bytes to
   dst. */
void rt_transform_block(u8 *mod, u8 *exp, u8 *src, u8 *dst) {
    u8 sp000[0x40];
    u8 sp040[0x1C0];
    u8 sp200[0x40];
    u8 sp240[0x1C0];
    u8 sp400[0x40];
    u8 sp440[0x1C0];
    u8 result[0x200];

    libc_memcpy(sp000, exp, 0x40);
    libc_memset(sp040, 0, 0x1C0);
    libc_memcpy(sp200, mod, 0x40);
    libc_memset(sp240, 0, 0x1C0);
    libc_memcpy(sp400, src, 0x40);
    libc_memset(sp440, 0, 0x1C0);
    rt_montgomery_power(result, sp400, sp000, sp200);
    libc_memcpy(dst, result, 0x40);
}
