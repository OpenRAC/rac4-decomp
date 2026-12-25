/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    unsigned long *f0;
    s32 f4;
} Bignum;

extern s32 bn_num_bits(Bignum *);

/* Returns a bignum's value as one 64-bit word, or all ones if it needs more than 8 bytes. */
unsigned long bn_get_word(Bignum *bn) {
    unsigned long value = 0;
    s32 bits;
    s32 i;

    bits = bn_num_bits(bn);
    if ((bits + 7) / 8 >= 9) {
        return -1;
    }
    i = bn->f4 - 1;
    while (i >= 0) {
        value = bn->f0[i];
        i--;
    }
    return value;
}
