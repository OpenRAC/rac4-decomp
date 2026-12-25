#include "common.h"
#include "names/levels.h"

typedef struct {
    unsigned long *f0;
    s32 f4;
} Bignum;
extern void bn_fix_top(void *p);

/* from rac3-decomp's func_L39_004FCA98 */
s32 bn_mask_bits(Bignum *bn, s32 bit_count) {
    Bignum *s = bn;
    s32 word_index = bit_count / 64;
    s32 bit_index = bit_count % 64;
    if (word_index >= s->f4) {
        return 0;
    }
    if (bit_index == 0) {
        s->f4 = word_index;
    } else {
        s->f4 = word_index + 1;
        *(s->f0 + word_index) &= ~((unsigned long)-1 << bit_index);
    }
    bn_fix_top(s);
    return 1;
}
