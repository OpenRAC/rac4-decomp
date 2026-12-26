/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 f0;
    s32 length;
    u64 *words;
} BigNumber;

/* Subtracts a u64 from a bignum in place, propagating the borrow; 0x109 on underflow. */
s32 bigint_sub_word(u64 value, BigNumber *num) {
    u64 *d = num->words;
    s32 last;
    s32 i;

    if (d[0] >= value) {
        d[0] -= value;
        return 0;
    }
    d[0] -= value;
    last = num->length - 1;
    for (i = 1; i <= last; i++) {
        if (--d[i] != (u64)-1) {
            break;
        }
    }
    if (i < last) {
        return 0;
    }
    if (i > last) {
        return 0x109;
    }
    if (d[i] == 0) {
        num->length--;
    }
    return 0;
}
