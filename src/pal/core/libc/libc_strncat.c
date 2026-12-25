#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"

#define ONES 0x0101010101010101UL
#define TOPS 0x8080808080808080UL

/* FAKEMATCH: last resort, asm steps. The steps of the 16-byte test: this compiler's C has no 128-bit logic (the subtraction and one of the two `and` are
 * its builtins). The complement and the step that folds the upper half are volatile, because the disc has them where
 * they stand: the first complement in front of the pcpyld of tops, the step of the pointer behind the pcpyud. */
#define QUAD_STEP(op, result, a, b) __asm__(op " %0, %1, %2" : "=r"(result) : "r"(a), "r"(b))
#define QUAD_NOT(result, a) __asm__ __volatile__("pnor %0, $0, %1" : "=r"(result) : "r"(a))
#define QUAD_HIGH(result, a, b) __asm__ __volatile__("pcpyud %0, %1, %2" : "=r"(result) : "r"(a), "r"(b))

/* Appends at most n characters of src to the string dest, ends it with a zero byte and returns dest. */
/* Append at most n characters of s2 to the string s1 and end it with a zero byte; returns s1. The end of s1 is looked
 * for 16 or 8 bytes at a time when s1 is aligned: (x - ONES) & ~x & TOPS is not zero when a byte of x is zero.
 * tops holds a quadword that only the asm reads: as a 64-bit variable it gets its register behind ones. */
char *libc_strncat(char *dest, const char *src, u32 n) {
    char *start = dest;

    if (((u32)dest & 7) == 0) {
        u64 *p;
        u64 found;

        found = (u32)dest & 15;
        if (found == 0) {
            /* FAKEMATCH: a pin. The variable lives in one block, so local-alloc gives it the first free register,
             * $v0; the disc has it in $a3, behind the variables of global-alloc. */
            register u64 one __asm__("$7");
            u64 top;
            vu0_q ones;
            u64 tops;
            u64 high;
            vu0_q x;
            vu0_q sub;
            vu0_q not;

            one = ONES;
            x = *(vu0_q *)dest;
            QUAD_STEP("pcpyld", ones, one, one);
            top = TOPS;
            sub = __builtin_psubb(x, ones);
            QUAD_NOT(not, x);
            QUAD_STEP("pcpyld", tops, top, top);
            sub = __builtin_pand(sub, not);
            QUAD_STEP("pand", found, sub, tops);
            QUAD_HIGH(high, found, top);
            found |= high;
            p = (u64 *)dest;
            if (found == 0) {
                u64 last;
                u64 last_high;
                vu0_q x;
                vu0_q sub;
                vu0_q not;

                /* FAKEMATCH: a register fence. cse knows that p is still s1 and writes `addiu $a3, $t0, 0x10`; the
                 * disc steps p itself. top is read here as well: local-alloc doubles the life of a variable that
                 * holds a constant, and without this use tops and ones go before it to $a0. */
                __asm__("" : "+r"(p) : "r"(top));
                p += 2;
                /* A label, because the uses in a do-while count twice and give the registers in another order. The
                 * empty do-while round it leaves the note that aligns a loop: the disc has its nop here. */
                do {
                next:;
                } while (0);
                x = *(vu0_q *)p;
                QUAD_NOT(not, x);
                sub = __builtin_psubb(x, ones);
                sub = __builtin_pand(sub, not);
                QUAD_STEP("pand", last, sub, tops);
                QUAD_HIGH(last_high, last, top);
                last |= last_high;
                p += 2;
                if (last == 0) {
                    goto next;
                }
                p -= 2;
            }
        } else {
            u64 one;
            u64 not;

            p = (u64 *)dest;
            one = ONES;
            not = ~*p;
            if (((*p - one) & not & TOPS) == 0) {
                do {
                    p++;
                } while (((*p - one) & ~*p & TOPS) == 0);
            }
        }
        dest = (char *)p;
    }
    while (*dest != 0) {
        dest++;
    }
    while (n-- != 0 && (*dest++ = *src++) != 0) {
        if (n == 0) {
            *dest = 0;
        }
    }
    return start;
}
