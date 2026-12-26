/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"

/* PAL donor: src/pal/game/crypto/bigint_sub_in_place.c at 79ad47ca. */

typedef struct {
    s32 capacity;
    s32 len;
    u64 *digits;
} BigNumber;

/* Subtracts the number b from a in place, 64-bit digit by digit with borrow; returns 0x109 when b has more
 * digits than a or the result is negative, else drops a's leading zero digits and returns 0. */
s32 bigint_sub_in_place(BigNumber *b, BigNumber *a) {
    u64 *ad = a->digits;
    u64 *bd = b->digits;
    s32 blen = b->len;
    s32 alen = a->len;
    s32 borrow = 0;
    s32 i;
    s32 j;
    u64 x;

    if (alen < blen) {
        return 0x109;
    }
    for (i = 0; i < blen; i++) {
        x = ad[i];
        ad[i] = x - bd[i];
        borrow = x < ad[i];
        if (borrow) {
            for (j = i + 1; j < alen; j++) {
                x = ad[j];
                ad[j] = x - 1;
                borrow = x < ad[j];
                if (!borrow) {
                    break;
                }
            }
        }
    }
    if (borrow) {
        return 0x109;
    }
    while (a->digits[a->len - 1] == 0 && a->len >= 2) {
        a->len--;
    }
    return 0;
}
