/* cflags: -fno-opt-stack */
/* PAL near miss. SIZE ours 416 / disc 456.
 * Check: python3 tools/check_func.py --version pal func_0011AFC8 nonmatching/pal/core/func_0011AFC8.c --diff */
#include "common.h"
#include "vu0.h"

static __inline__ vu0_q psubb_asm(vu0_q a, vu0_q b) { vu0_q r; __asm__("psubb %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); return r; }
static __inline__ vu0_q pand_asm(vu0_q a, vu0_q b) { vu0_q r; __asm__("pand %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); return r; }
static __inline__ vu0_q pnot_asm(vu0_q a) { vu0_q r; __asm__("pnor %0, $0, %1" : "=r"(r) : "r"(a)); return r; }
static __inline__ vu0_q dup_asm(u64 a) { vu0_q r; __asm__("pcpyld %0, %1, %1" : "=r"(r) : "r"(a)); return r; }
static __inline__ u64 any(vu0_q v) { u64 r, h; __asm__("pcpyud %1, %2, %2\n\tor %0, %1, %2" : "=r"(r), "=&r"(h) : "r"(v)); return r; }
#define ONES 0x0101010101010101UL
#define HIGHS 0x8080808080808080UL
#define NULQ(v) any(pand_asm(pand_asm(psubb_asm(v, ones_q), pnot_asm(v)), highs_q))
#define NULD(v) ((((v) - ones) & ~(v)) & highs)

/* strncpy: 16 or 8 bytes at a time while there is no zero, then bytes, then zeros up to count. */
char *func_0011AFC8(char *dst, const char *src, u32 count) {
    char *to = dst;
    u32 both = (u32)src | (u32)to;
    u32 step = 8;

    if ((both & 7) == 0) {
        if ((both & 0xF) == 0) {
            step = 16;
        }
        if ((both & 0xF) == 0) {
            if (count >= step) {
                u64 ones = ONES;
                u64 highs = HIGHS;
                vu0_q ones_q = dup_asm(ones);
                vu0_q highs_q = dup_asm(highs);

                while (count >= 16 && NULQ(*(vu0_q *)src) == 0) {
                    *(vu0_q *)to = *(vu0_q *)src;
                    count -= 16;
                    src += 16;
                    to += 16;
                }
            }
        } else if (count >= step) {
            u64 ones = ONES;
            u64 highs = HIGHS;

            while (count >= 8 && NULD(*(u64 *)src) == 0) {
                *(u64 *)to = *(u64 *)src;
                count -= 8;
                src += 8;
                to += 8;
            }
        }
    }
    while (count != 0) {
        count--;
        if ((*to++ = *src++) == 0) {
            break;
        }
    }
    while (count-- != 0) {
        *to++ = 0;
    }
    return dst;
}
