#include "common.h"
#include "names/levels.h"

typedef struct {
    unsigned long *d;
    s32 top;
} Bignum;
extern void bn_fix_top(void *p);

/* from rac3-decomp's func_L39_004FCA98 */
s32 bn_mask_bits(Bignum *bn, s32 bit_count) {
    Bignum *s = bn;
    s32 word_index = bit_count / 64;
    s32 bit_index = bit_count % 64;
    if (word_index >= s->top) {
        return 0;
    }
    if (bit_index == 0) {
        s->top = word_index;
    } else {
        s->top = word_index + 1;
        *(s->d + word_index) &= ~((unsigned long)-1 << bit_index);
    }
    bn_fix_top(s);
    return 1;
}
