/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    u64 *f8;
} Number;

s32 func_0040F0C0__pal(Number *number)
{
    s32 top;
    s32 bits;
    u64 word;

    if (number->f8 != NULL) {
        top = number->f4 - 1;
        bits = 1;
        for (word = number->f8[top] >> 1; word != 0; word >>= 1) {
            bits++;
        }
        return top * 64 + bits;
    }
    return 0;
}
