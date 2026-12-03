/* Not matching yet: BYTES 179/252 (tools/try_func.py func_0011A41C --diff). Not part of the build. */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

void *func_0011A41C(u8 *dst, u8 *src, s32 n) {
    u8 *d = dst;

    if (src < d && d < src + n) {
        u8 *se = src + n;
        d += n;
        while (n--) {
            *--d = *--se;
        }
        return dst;
    }

    if ((u32)n >= 0x20U && (((u32)src | (u32)d) & 0xF) == 0) {
        u8 *dd = d;
        while ((u32)n >= 0x20U) {
            *(u128 *)dd = *(u128 *)src;
            n -= 0x20;
            src += 0x10;
            dd += 0x10;
            *(u128 *)dd = *(u128 *)src;
            src += 0x10;
            dd += 0x10;
        }
        while ((u32)n >= 8U) {
            *(u64 *)dd = *(u64 *)src;
            n -= 8;
            src += 8;
            dd += 8;
        }
        d = dd;
    }

    while (n--) {
        *d++ = *src++;
    }
    return dst;
}
