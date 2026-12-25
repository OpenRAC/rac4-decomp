/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern void div_128_by_64_half(u64, u64, u64, u64 *, u64 *);
/* Divides a 128-bit number by a 64-bit divisor and stores quotient and remainder; when the high
   word is not below the divisor the quotient is all ones and the remainder 0. */
void div_128_by_64(u64 divisor, u64 high, u64 low, u64 *quotient, u64 *remainder) {
    u64 t[4];
    if (divisor > high) {
        div_128_by_64_half(divisor, high, low, &t[0], &t[1]);
        div_128_by_64_half(divisor, t[1], low << 32, &t[2], &t[3]);
        *quotient = (t[0] << 32) + t[2];
        *remainder = t[3];
    } else {
        *quotient = -1;
        *remainder = 0;
    }
}
