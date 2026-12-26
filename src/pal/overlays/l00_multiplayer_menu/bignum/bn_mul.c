/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004FCFD0. */
#include "pal/l00_big_integer.h"
#include "names/pal/levels.h"

typedef struct {
    s32 allocated;
    u8 pad04[0x14];
    PalBigInteger temporary[0];
} PalIntegerWorkspace;

extern s32 BN_set_word_pal(PalBigInteger *, u64);
extern PalBigInteger *bn_expand_pal(PalBigInteger *, s32);
extern void bn_mul_normal_pal(u64 *, const u64 *, s32, const u64 *, s32);
extern void bn_fix_top_pal(PalBigInteger *);
extern PalBigInteger *bn_copy(PalBigInteger *, const PalBigInteger *);

s32 bn_mul(PalBigInteger *output, const PalBigInteger *left, const PalBigInteger *right, PalIntegerWorkspace *workspace)
{
    s32 length;
    s32 leftLength;
    s32 rightLength;
    PalBigInteger *product;
    s32 negative;

    leftLength = left->count;
    rightLength = right->count;
    if (leftLength == 0 || rightLength == 0) {
        BN_set_word_pal(output, 0);
        return 1;
    }

    length = leftLength + rightLength;
    negative = left->negative ^ right->negative;
    if (output == left || output == right) {
        product = &workspace->temporary[workspace->allocated];
    } else {
        product = output;
    }

    if ((length <= product->capacity ? product : bn_expand_pal(product, length)) == NULL) {
        return 0;
    }
    product->count = length;
    bn_mul_normal_pal(product->words, left->words, leftLength, right->words, rightLength);
    output->negative = negative;
    bn_fix_top_pal(product);
    if (output != product) {
        bn_copy(output, product);
    }
    return 1;
}
