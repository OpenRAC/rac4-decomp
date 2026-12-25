/* Not matching yet: BYTES 189/280 (62 words differ) (tools/try_func.py func_0011A9EC --diff). Not part of the build. */
/* cflags: -fno-opt-stack */
#include "common.h"

typedef unsigned int Quad __attribute__((mode(TI)));

static __inline__ Quad twice(u64 a) { Quad r; __asm__("pcpyld %0, %1, %1" : "=r"(r) : "r"(a)); return r; }
static __inline__ u64 zero_bytes(Quad x, Quad ones, Quad highs) {
    Quad found, other;
    u64 r;
    __asm__("psubb %0, %1, %2" : "=r"(found) : "r"(x), "r"(ones));
    __asm__("pnor %0, $0, %1" : "=r"(other) : "r"(x));
    __asm__("pand %0, %1, %2" : "=r"(found) : "r"(found), "r"(other));
    __asm__("pand %0, %1, %2" : "=r"(r) : "r"(found), "r"(highs));
    return r;
}
static __inline__ u64 upper(u64 a, Quad b) { u64 r; __asm__("pcpyud %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); return r; }

/* Copies the string src to dst, 16 or 8 bytes at a time where both are aligned, and returns dst. */
char *func_0011A9EC(char *dst0, const char *src) {
    char *dst = dst0;
    u32 both = (u32)src | (u32)dst;

    if ((both & 7) == 0) {
        u64 ones = 0x0101010101010101UL;
        u64 highs = 0x8080808080808080UL;

        if ((both & 0xF) == 0) {
            Quad *to = (Quad *)dst;
            Quad quad_ones = twice(ones);
            Quad word = *(const Quad *)src;
            Quad quad_highs = twice(highs);
            u64 found = zero_bytes(word, quad_ones, quad_highs);

            if ((found | upper(found, word)) == 0) {
                do {
                    *to = word;
                    src += 16;
                    to++;
                    word = *(const Quad *)src;
                    found = zero_bytes(word, quad_ones, quad_highs);
                } while ((found | upper(found, word)) == 0);
            }
            dst = (char *)to;
        } else {
            u64 *to = (u64 *)dst;
            u64 word = *(const u64 *)src;

            if (((word - ones) & ~word & highs) == 0) {
                do {
                    *to++ = word;
                    src += 8;
                    word = *(const u64 *)src;
                } while ((~word & (word - ones) & highs) == 0);
            }
            dst = (char *)to;
        }
    }
    while ((*dst++ = *src++) != 0) {
    }
    return dst0;
}
