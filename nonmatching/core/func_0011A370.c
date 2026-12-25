/* Not matching yet: SIZE ours 168 / disc 172 (tools/try_func.py func_0011A370 --diff). Not part of the build. */
/* cflags: -G0 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

/* Copies memory: sixteen bytes at a time where both sides allow it, then eight, then single bytes. */
void *func_0011A370(void *to, const void *from, s32 count) {
    s8 *dst = to;
    const s8 *src = from;
    s32 left = count;

    if ((u32)left >= 0x20 && (((s32)src | (s32)dst) & 0xF) == 0) {
        s32 *wide_dst = (s32 *)dst;
        const s32 *wide_src = (const s32 *)src;

        while ((u32)left >= 0x20) {
            *((u128 *)wide_dst)++ = *((u128 *)wide_src)++;
            *((u128 *)wide_dst)++ = *((u128 *)wide_src)++;
            left -= 0x20;
        }
        while ((u32)left >= 8) {
            *((s64 *)wide_dst)++ = *((s64 *)wide_src)++;
            left -= 8;
        }
        dst = (s8 *)wide_dst;
        src = (const s8 *)wide_src;
    }
    for (left--; left != -1; left--) {
        *dst++ = *src++;
    }
    return to;
}
