/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s64 *f8;
} Number;

s32 func_00412D68__pal(Number *number, s32 *out)
{
    s64 word = number->f8[number->f4 - 1];
    s32 zeros = 0;

    if (word != 0) {
        if (word >= 0) {
            do {
                word <<= 1;
                zeros++;
            } while ((word & 0x8000000000000000LL) == 0);
        }
        *out = zeros;
        return 0;
    }
    *out = 64;
    return 0;
}
