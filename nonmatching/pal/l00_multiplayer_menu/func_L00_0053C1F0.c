/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 472 / disc 476. The two quotient digits and correction paths are recovered. The compiler schedules the loop count and product temporaries differently. The catalogue includes 16 bytes beyond the epilogue.
 * Compare with tools/check_func.py --version pal func_L00_0053C1F0; use the retail span (476 bytes) if the catalogue joins entries.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_0053C1F0
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0053C1F0.c --diff. */
/* The current stock PAL catalogue comparison reports SIZE ours 472 / disc 492. */
#include "common.h"

extern s32 func_L00_00547370(u64);
extern u64 func_0012FEB0(u64, u64);
extern u64 func_0012FE48(u64, u64);

/* Estimate, correct and combine two base-2^32 quotient digits. */
u64 func_L00_0053C1F0(u64 high, u64 low, u64 divisor)
{
    s32 digits = 2;
    u64 upper = 0;
    u64 quotient;
    u64 divisorHigh;
    u64 divisorLow;
    s32 bits;
    const u64 mask = 0xFFFFFFFFULL;

    if (divisor == 0) {
        return (u64)-1;
    }
    bits = func_L00_00547370(divisor);
    if (bits != 64 && (1ULL << bits) < high) {
        return 0;
    }
    bits = 64 - bits;
    if (high >= divisor) {
        high -= divisor;
    }
    if (bits != 0) {
        high = (high << bits) | (low >> (64 - bits));
        divisor <<= bits;
        low <<= bits;
    }
    divisorHigh = divisor >> 32;
    divisorLow = divisor & mask;

    do {
        u64 productHigh;
        u64 productLow;
        u64 remainder;
        u64 carry;

        if ((high >> 32) == divisorHigh) {
            quotient = mask;
        } else {
            quotient = func_0012FEB0(high, divisorHigh);
        }
        for (;;) {
            productHigh = func_0012FE48(quotient, divisorHigh);
            remainder = high - productHigh;
            if ((remainder & ~mask) != 0 ||
                ((remainder << 32) + ((low >> 32) & mask)) >= func_0012FE48(divisorLow, quotient)) {
                break;
            }
            --quotient;
        }
        productLow = func_0012FE48(quotient, divisorLow);
        carry = low < (productLow << 32);
        productHigh += (productLow >> 32) + carry;
        low -= productLow << 32;
        if (high < productHigh) {
            high += divisor;
            --quotient;
        }
        high -= productHigh;
        if (--digits == 0) {
            break;
        }
        high = (high << 32) | (low >> 32);
        upper = (quotient & mask) << 32;
        low = (low & mask) << 32;
    } while (digits != 0);
    return upper | quotient;
}
