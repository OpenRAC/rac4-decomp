/* cflags: -fno-opt-stack */
/* PAL near miss. SIZE ours 420 / disc 436.
 * Check: python3 tools/check_func.py --version pal func_0011AC48 nonmatching/pal/core/func_0011AC48.c --diff */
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

/* strncat: as strcat, but at most count bytes, and always closed with a zero. */
char *func_0011AC48(char *dst, const char *src, u32 count) {
    char *end = dst;

    if (((u32)end & 7) == 0) {
        if (((u32)end & 0xF) == 0) {
            u64 ones = ONES;
            u64 highs = HIGHS;
            vu0_q *q = (vu0_q *)end;
            vu0_q ones_q = dup_asm(ones);
            vu0_q highs_q = dup_asm(highs);

            if (NULQ(*q) == 0) {
                do {
                    q++;
                } while (NULQ(*q) == 0);
            }
            end = (char *)q;
        } else {
            u64 ones = ONES;
            u64 highs = HIGHS;
            u64 *d = (u64 *)end;

            if (NULD(*d) == 0) {
                do {
                    d++;
                } while (NULD(*d) == 0);
            }
            end = (char *)d;
        }
    }
    while (*end) {
        end++;
    }
    while (count-- != 0 && (*end++ = *src++)) {
        if (count == 0) {
            *end = 0;
        }
    }
    return dst;
}
