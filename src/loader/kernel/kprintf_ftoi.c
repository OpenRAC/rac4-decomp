/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"
#include "names/loader.h"

/* The bits of a double as an integer, rounded; 9999 when it is too large. */
int loader_kprintf_ftoi(long raw) {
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
