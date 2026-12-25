/* cflags: @ee29 @eeas -O2 -G0 */
/* Ported from func_001206A0 in OpenRAC rac3-decomp (src/boot_elf/core/120668.c at 88d1ecc5f9, GPL-3): the rac3-decomp contributors' C, renamed to rac4's symbols. */
/* Scales a double's mantissa by its exponent (rac3 func_001206A0 port). */
#include "common.h"
#include "names/core.h"

/* Converts a double, passed as its raw bits, to an int by shifting its mantissa; rounds up only
   when the two bits below the point are both set. Returns 0 for very small values and 9999 for
   large ones. */
int kprintf_ftoi(long raw) {
    unsigned long bits = raw;
    long exponent = (long)((bits << 1) >> 53);
    exponent -= 1075;
    if (exponent < -53) return 0;
    if (exponent >= 13) return 9999;
    bits = (bits << 12) >> 12;
    bits |= 1UL << 52;
    if (exponent < 0) {
        exponent = -exponent;
        bits >>= (int)(exponent - 2);
        if ((bits & 3) == 3) bits = (bits >> 2) + 1;
        else bits >>= 2;
    } else {
        bits <<= (int)exponent;
    }
    return (int)bits;
}
