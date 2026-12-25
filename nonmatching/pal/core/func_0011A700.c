/* cflags: -fno-opt-stack */
/* PAL near miss. SIZE ours 316 / disc 416.
 * Check: python3 tools/check_func.py --version pal func_0011A700 nonmatching/pal/core/func_0011A700.c --diff */
#include "common.h"
#include "vu0.h"

static __inline__ vu0_q psubb_asm(vu0_q a, vu0_q b) { vu0_q r; __asm__("psubb %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); return r; }
static __inline__ vu0_q pand_asm(vu0_q a, vu0_q b) { vu0_q r; __asm__("pand %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); return r; }
static __inline__ vu0_q pnot_asm(vu0_q a) { vu0_q r; __asm__("pnor %0, $0, %1" : "=r"(r) : "r"(a)); return r; }
static __inline__ vu0_q dup_asm(u64 a) { vu0_q r; __asm__("pcpyld %0, %1, %1" : "=r"(r) : "r"(a)); return r; }
static __inline__ u64 any(vu0_q v) { u64 r, h; __asm__("pcpyud %1, %2, %2\n\tor %0, %1, %2" : "=r"(r), "=&r"(h) : "r"(v)); return r; }
static __inline__ vu0_q pxor_asm(vu0_q a, vu0_q b) { vu0_q r; __asm__("pxor %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); return r; }
#define ONES 0x0101010101010101UL
#define HIGHS 0x8080808080808080UL
#define NULQ(v) any(pand_asm(pand_asm(psubb_asm(v, ones_q), pnot_asm(v)), highs_q))
#define NULD(v) ((((v) - ones) & ~(v)) & highs)

/* strchr: the first place of a character, 16 or 8 bytes at a time; stops at the zero as well. */
char *func_0011A700(const char *str, s32 c) {
    c &= 0xFF;
    if (((u32)str & 7) == 0) {
        u64 ones = ONES;
        u64 highs = HIGHS;
        u64 mask = ((u64)c << 8) + c;

        mask += mask << 16;
        mask += mask << 32;
        if (((u32)str & 0xF) == 0) {
            const vu0_q *q = (const vu0_q *)str;
            vu0_q ones_q = dup_asm(ones);
            vu0_q highs_q = dup_asm(highs);
            vu0_q mask_q = dup_asm(mask);

            while (NULQ(*q) == 0 && NULQ(pxor_asm(*q, mask_q)) == 0) {
                q++;
            }
            str = (const char *)q;
        } else {
            const u64 *d = (const u64 *)str;

            while (NULD(*d) == 0 && NULD(*d ^ mask) == 0) {
                d++;
            }
            str = (const char *)d;
        }
    }
    while (*(u8 *)str != 0 && *(u8 *)str != c) {
        str++;
    }
    return *(u8 *)str == c ? (char *)str : 0;
}
