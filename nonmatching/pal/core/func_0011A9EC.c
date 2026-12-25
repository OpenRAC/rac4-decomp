/* cflags: -fno-opt-stack */
/* PAL near miss. SIZE ours 256 / disc 280.
 * Check: python3 tools/check_func.py --version pal func_0011A9EC nonmatching/pal/core/func_0011A9EC.c --diff */
#include "common.h"
#include "vu0.h"
static __inline__ vu0_q psubb_asm(vu0_q a, vu0_q b) { vu0_q r; __asm__("psubb %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); return r; }
static __inline__ vu0_q pand_asm(vu0_q a, vu0_q b) { vu0_q r; __asm__("pand %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); return r; }
static __inline__ vu0_q pnot_asm(vu0_q a) { vu0_q r; __asm__("pnor %0, $0, %1" : "=r"(r) : "r"(a)); return r; }
static __inline__ vu0_q dup_asm(u64 a) { vu0_q r; __asm__("pcpyld %0, %1, %1" : "=r"(r) : "r"(a)); return r; }
static __inline__ u64 upper_asm(vu0_q a) { u64 h; __asm__("pcpyud %0, %1, %1" : "=r"(h) : "r"(a)); return h; }
#define ONES 0x0101010101010101UL
#define HIGHS 0x8080808080808080UL
#define NULD(v) (((v) - ones) & ~(v) & highs)
char *func_0011A9EC(char *dst0, const char *src) {
    char *dst = dst0;
    u32 both = (u32)src | (u32)dst;

    if ((both & 7) == 0) {
        u64 ones = ONES;
        u64 highs = HIGHS;
        if ((both & 0xF) == 0) {
            vu0_q ones_q = dup_asm(ones);
            vu0_q highs_q = dup_asm(highs);
            vu0_q *d = (vu0_q *)dst;
            const vu0_q *s = (const vu0_q *)src;
            vu0_q v = *s;
            u64 hit;
            vu0_q t;
            t = pand_asm(pand_asm(psubb_asm(v, ones_q), pnot_asm(v)), highs_q);
            hit = (u64)t | upper_asm(t);
            if (hit == 0) {
                do {
                    *d++ = v;
                    s++;
                    v = *s;
            t = pand_asm(pand_asm(psubb_asm(v, ones_q), pnot_asm(v)), highs_q);
            hit = (u64)t | upper_asm(t);
                } while (hit == 0);
            }
            dst = (char *)d;
            src = (const char *)s;
        } else {
            u64 *d = (u64 *)dst;
            const u64 *s = (const u64 *)src;
            u64 v = *s;
            if (!NULD(v)) {
                do {
                    *d++ = v;
                    s++;
                    v = *s;
                } while (!NULD(v));
            }
            dst = (char *)d;
            src = (const char *)s;
        }
    }
    while ((*dst++ = *src++)) {
    }
    return dst0;
}
