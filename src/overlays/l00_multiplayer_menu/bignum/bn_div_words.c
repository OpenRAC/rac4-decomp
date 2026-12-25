/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Divide the 128-bit value high:low by a 64-bit divisor, returning the 64-bit quotient; -1 on a zero divisor, 0 on overflow. */
#include "common.h"
#include "names/levels.h"

extern s32 func_L00_00546E70(u64);

/* Divides the 128-bit value high:low by a 64-bit divisor and returns the quotient; returns all
   ones for a zero divisor and 0 when the quotient would overflow. */
u64 bn_div_words(u64 high, u64 low, u64 divisor)
{
    u64 highDigit;
    u64 lowDigit;
    u64 quotient;
    u64 result = 0;
    u64 highProduct;
    u64 lowProduct;
    u64 digitMask;
    u64 remainder;
    s32 shift;
    s32 digits = 2;

    if (divisor == 0) {
        return (u64)-1;
    }
    shift = func_L00_00546E70(divisor);
    if (shift != 64 && (1UL << shift) < high) {
        return 0;
    }
    shift = 64 - shift;
    if (high >= divisor) {
        high -= divisor;
    }
    if (shift != 0) {
        divisor <<= shift;
        high = (high << shift) | (low >> (64 - shift));
        low <<= shift;
    }
    highDigit = divisor >> 32;
    lowDigit = divisor & 0xFFFFFFFFUL;
    for (;;) {
        if ((high >> 32) == highDigit) {
            quotient = 0xFFFFFFFFUL;
        } else {
            quotient = high / highDigit;
        }
        for (;;) {
            highProduct = quotient * highDigit;
            remainder = high - highProduct;
            if ((remainder & 0xFFFFFFFF00000000UL) != 0 ||
                lowDigit * quotient <= ((remainder << 32) + ((low >> 32) & 0xFFFFFFFFUL))) {
                break;
            }
            quotient--;
        }
        lowProduct = quotient * lowDigit;
        remainder = lowProduct >> 32;
        lowProduct <<= 32;
        highProduct += remainder;
        if (low < lowProduct) {
            highProduct++;
        }
        digitMask = 0xFFFFFFFFUL;
        low -= lowProduct;
        if (high < highProduct) {
            high += divisor;
            quotient--;
        }
        high -= highProduct;
        if (--digits == 0) {
            break;
        }
        result = (quotient & digitMask) << 32;
        high = (high << 32) | (low >> 32);
        low = (low & digitMask) << 32;
    }
    return result | quotient;
}
