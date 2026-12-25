/* cflags: -fno-opt-stack */
/* PAL near miss. SIZE ours 320 / disc 324.
 * Check: python3 tools/check_func.py --version pal func_0011AB04 nonmatching/pal/core/func_0011AB04.c --diff */
#include "common.h"
#include "vu0.h"
static __inline__ vu0_q psubb_asm(vu0_q a, vu0_q b) { vu0_q r; __asm__("psubb %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); return r; }
static __inline__ vu0_q pand_asm(vu0_q a, vu0_q b) { vu0_q r; __asm__("pand %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); return r; }
static __inline__ vu0_q pnot_asm(vu0_q a) { vu0_q r; __asm__("pnor %0, $0, %1" : "=r"(r) : "r"(a)); return r; }
static __inline__ vu0_q dup_asm(u64 a) { vu0_q r; __asm__("pcpyld %0, %1, %1" : "=r"(r) : "r"(a)); return r; }
static __inline__ u64 fold_asm(vu0_q a) { u64 r, h; __asm__("pcpyud %1, %2, %2\n\tor %0, %2, %1" : "=r"(r), "=&r"(h) : "r"(a)); return r; }
#define ONES 0x0101010101010101UL
#define HIGHS 0x8080808080808080UL
#define NULQ(v) fold_asm(pand_asm(pand_asm(psubb_asm(v, ones), pnot_asm(v)), highs))
#define NULD(v) (((v) - ONES) & ~(v) & HIGHS)
u32 func_0011AB04(const char *str) {
    const char *start = str;

    if (((u32)str & 7) == 0) {
        if (((u32)str & 0xF) == 0) {
            const vu0_q *s = (const vu0_q *)str;
            vu0_q ones = dup_asm(ONES);
            vu0_q highs = dup_asm(HIGHS);
            while (!NULQ(*s)) {
                s++;
            }
            str = (const char *)s;
        } else {
            const u64 *s = (const u64 *)str;
            while (!NULD(*s)) {
                s++;
            }
            str = (const char *)s;
        }
    }
    while (*str) {
        str++;
    }
    return str - start;
}
