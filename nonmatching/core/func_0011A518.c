/* Not matching yet: BYTES 62/184 (19 words differ) (tools/try_func.py func_0011A518 --diff). Not part of the build. */
/* cflags: -G0 */
#include "vu0.h"

/* The low halfword of x in all four halfwords of each half. */
static __inline__ u64 pcpyh_asm(u64 x) {
    u64 r;
    __asm__("pcpyh %0, %1" : "=r"(r) : "r"(x));
    return r;
}

/* Fills n bytes with c. */
void *func_0011A518(void *start, s32 c, u32 n) {
    u8 *p = (u8 *)start;

    if (n >= 8 && ((u32)start & 0xF) == 0) {
        u64 *wide = (u64 *)start;
        u64 fill = c & 0xFF;
        u64 both = fill;

        both = (both << 8) | fill;
        fill = pcpyh_asm(both);
        if (n >= 32) {
            vu0_q quad;
            __asm__("pcpyld %0, %1, %1" : "=r"(quad) : "r"(fill));

            do {
                *(vu0_q *)wide = quad;
                n -= 32;
                wide += 2;
                *(vu0_q *)wide = quad;
                wide += 2;
            } while (n >= 32);
        }
        while (n >= 8) {
            *wide++ = fill;
            n -= 8;
        }
        p = (u8 *)wide;
    }
    while (n-- != 0) {
        *p++ = c;
    }
    return start;
}
